param([string]$Script, [int]$NewVC = 0, [string]$EnumName, [string]$UlAnchor, [hashtable]$MeshRename = @{}, [hashtable]$FlatAssets = $null, [string]$NameOverride = '', [string]$Tag = 'GD5 ship pack', [switch]$DryRun, [switch]$TextOnly)
# Ports one ship-pack script (one VehicleClass + its devices) into KK.
. "$PSScriptRoot\common.ps1"
$ST = 'C:\BSP\Battlestation Pacifics\MOD\_staging_packs'
$log = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'
$manifest = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\added_files.txt'
$nl = "`r`n"
function Log($m) { if (-not $DryRun -and -not $TextOnly) { Add-Content $log -Encoding utf8 $m }; Write-Host $m }
function ReadT($p) { [IO.File]::ReadAllText($p, $enc) }
function WriteT($p, $t) { if (-not $DryRun) { [IO.File]::WriteAllText($p, $t, $enc) } }
function Get-BodyHash($body) { [BitConverter]::ToString((New-Object Security.Cryptography.MD5CryptoServiceProvider).ComputeHash([Text.Encoding]::UTF8.GetBytes((Norm $body)))).Replace('-', '').Substring(0, 12) }
function MatchEnd($s, $o) { $d = 0; for ($j = $o; $j -lt $s.Length; $j++) { if ($s[$j] -eq '{') { $d++ } elseif ($s[$j] -eq '}') { $d--; if ($d -eq 0) { return $j } } }; -1 }

$map = @{}; Import-Csv 'C:\BSP\Battlestation Pacifics\_backup_KK_original\gd5_device_map.csv' | % { $map[$_.Key] = $_ }
$sf = Get-Item $Script; $pack = $sf.FullName.Substring($ST.Length + 1).Split('\')[0]
$t = ReadT $sf.FullName; $c = [LuaVC]::StripComments($t)
$vcs = [LuaVC]::Parse($t, 'VehicleClass'); if ($vcs.Count -ne 1) { throw "expected 1 VehicleClass in $($sf.Name), got $($vcs.Count)" }
$v = $vcs[0]; if ($NewVC -eq 0) { $NewVC = $v.Id }

$vcPath = "$KK\scripts\datatables\autoload\vehicleclasses.lua"; $devPath = "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua"
$kVC = Load-Table $vcPath 'VehicleClass'; $kDev = Load-Table $devPath 'ArcadeTable'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'; $kEff = Load-Table "$KK\scripts\datatables\autoload\effects.lua" 'Effects'
if ($kVC[$NewVC]) { throw "KK already has VC $NewVC ($($kVC[$NewVC].Comment))" }
$enumsPath = "$KK\universe\library\global.enums"; $enums = ReadT $enumsPath
if (-not $TextOnly -and $enums -match "(?mi)^\s*$EnumName\s*=") { throw "enum name $EnumName taken" }
if (-not $TextOnly -and $enums -match "(?m)=\s*$NewVC\s*$") { throw "enum value $NewVC taken" }

# ---- device id map for this script: own devices, then same-pack devices
$remap = @{}; $toAdd = @()
foreach ($d in [LuaVC]::Parse($t, 'ArcadeTable')) {
    $body = $c.Substring($d.BodyStart, $d.BodyEnd - $d.BodyStart + 1); $m = $map["$($d.Id)|$(Get-BodyHash $body)"]
    if (-not $m) { throw "device $($d.Id) of $($sf.Name) not in device map" }
    $remap[[int]$d.Id] = [int]$m.Target
    if ($m.Action -ne 'use-KK') { $toAdd += [pscustomobject]@{ Orig = $d.Id; Target = [int]$m.Target; Raw = $t.Substring($d.BodyStart, $d.BodyEnd - $d.BodyStart + 1); Name = $d.Fields['Name'] } }
}
$packVariants = @{}; $map.Values | % { $packVariants[[int]$_.Orig] += @($_) }
$packScripts = Get-ChildItem "$ST\$pack" -Recurse -File -Include *.lua,*.txt | ? { $_.Length -gt 3000 }
$sameBundle = @{}
foreach ($ps in $packScripts) { $pt = ReadT $ps.FullName; $pc = [LuaVC]::StripComments($pt)
    foreach ($d in [LuaVC]::Parse($pt, 'ArcadeTable')) { $k = "$($d.Id)|$(Get-BodyHash $pc.Substring($d.BodyStart, $d.BodyEnd - $d.BodyStart + 1))"; if ($map[$k]) { $sameBundle[[int]$d.Id] += @([int]$map[$k].Target) } } }

$vbody = $t.Substring($v.BodyStart, $v.BodyEnd - $v.BodyStart + 1)
$refs = Get-Refs ([LuaVC]::StripComments($vbody))
foreach ($g in $refs.Guns) { if (-not $remap.ContainsKey([int]$g)) { $cands = @($sameBundle[[int]$g] | sort -Unique); if ($cands.Count -eq 1) { $remap[[int]$g] = $cands[0] } elseif ($cands.Count -gt 1) { throw "ambiguous same-bundle device $g for $($sf.Name): $($cands -join ',')" } } }
$ev = { param($n) $id = [int]$n.Groups[2].Value; if ($remap.ContainsKey($id)) { $n.Groups[1].Value + $remap[$id] } else { $n.Value } }
$vbody = [regex]::Replace($vbody, '(\["Gun"\]\s*=\s*\{)([^}]*)(\})', { param($m) $m.Groups[1].Value + [regex]::Replace($m.Groups[2].Value, '(=\s*)(\d+)', $ev) + $m.Groups[3].Value })
$vbody = [regex]::Replace($vbody, '(\["(?:Platform|Device|DeviceClass)"\]\s*=\s*)(\d+)', $ev)
foreach ($k in $MeshRename.Keys) { $vbody = [regex]::Replace($vbody, [regex]::Escape($k), $MeshRename[$k].Replace('$', '$$'), 'IgnoreCase') }

# ---- devices to add (with mesh renames), verify bullets/effects
$devText = ''
foreach ($a in $toAdd) {
    if ($kDev[$a.Target]) { if ((Norm $kDev[$a.Target].Raw) -eq (Norm $a.Raw)) { continue } else { throw "device target $($a.Target) exists in KK with different body" } }
    $raw = $a.Raw; foreach ($k in $MeshRename.Keys) { $raw = [regex]::Replace($raw, [regex]::Escape($k), $MeshRename[$k].Replace('$', '$$'), 'IgnoreCase') }
    foreach ($m in [regex]::Matches($raw, '\["Bullet"\]\s*=\s*(\d+)')) { if (-not $kBul[[int]$m.Groups[1].Value]) { throw "device $($a.Orig) bullet $($m.Groups[1].Value) missing in KK" } }
    foreach ($m in [regex]::Matches($raw, '\["\w*Efx\w*"\]\s*=\s*(\d+)')) { if (-not $kEff[[int]$m.Groups[1].Value]) { throw "device $($a.Orig) effect $($m.Groups[1].Value) missing" } }
    $devText += "$nl" + "ArcadeTable[$($a.Target)] = -- $($a.Name) [$pack, was $($a.Orig)]$nl" + $raw + $nl
    $kDev[$a.Target] = [pscustomobject]@{ Raw = $raw }
}
$finalRefs = Get-Refs ([LuaVC]::StripComments($vbody))
$miss = @($finalRefs.Guns | ? { -not $kDev[$_] }) + @($finalRefs.Bullets | ? { -not $kBul[$_] } | % { "B$_" }) + @($finalRefs.Efx | ? { -not $kEff[$_] } | % { "E$_" })
if ($miss.Count) { throw "$($sf.Name): unresolved refs $($miss -join ',')" }
if ($devText -and -not $TextOnly) { WriteT $devPath ((ReadT $devPath).TrimEnd() + "$nl$nl-- [$Tag $(Get-Date -f yyyy-MM-dd)] $($sf.BaseName)" + $devText) }
Log "  + deviceclasses: $(@($toAdd).Count) device(s) for $($sf.BaseName): $((($toAdd | % { "$($_.Orig)->$($_.Target)" }) -join ','))"

$comment = ($v.HeaderComment -replace '^Put this.*$', '').Trim(); if (-not $comment) { $comment = $v.Fields['Comment'] }; if ($NameOverride) { $comment = $NameOverride }
WriteT $vcPath ((ReadT $vcPath).TrimEnd() + "$nl$nl-- [$Tag $(Get-Date -f yyyy-MM-dd)] $pack / $($sf.BaseName), original id $($v.Id)$nl" + "VehicleClass[$NewVC] = -- $comment$nl" + $vbody + $nl)
$used = ($remap.Keys | ? { $finalRefs.Guns -contains $remap[$_] -and $remap[$_] -ne $_ } | sort | % { "$_->$($remap[$_])" }) -join ','
Log "  + vehicleclasses: VehicleClass[$NewVC] = $comment (pack id $($v.Id)); gun remaps: $used"

# ---- enums
$isPlane = $v.Fields['Type'] -match 'Fighter|Bomber|Kamikaze|Recon|Transport'
foreach ($b in @('VehicleClasses', $(if ($isPlane) { 'PlaneClasses' } else { 'ShipClasses' }))) { $enums = ([regex]"(enum $b\s*\{\r?\n)").Replace($enums, "`$1`t$EnumName`t`t`t`t=$NewVC$nl", 1) }
if (-not $TextOnly) { WriteT $enumsPath $enums }; Log "  + global.enums: $EnumName = $NewVC"

# ---- shipnames: first [n] = {...} after the shipnames marker, re-keyed
$si = $t.IndexOf('shipnames'); if ($si -lt 0) { $si = $t.IndexOf('--Put this in \Battlestations Pacific\shipnames') }
if (-not $TextOnly -and -not $isPlane -and $si -ge 0) {
    $m = [regex]::Match($t.Substring($si), '\[\d+\]\s*=\s*\{')
    if ($m.Success) {
        $o = $si + $m.Index; $e = MatchEnd $t ($t.IndexOf('{', $o)); $entry = $t.Substring($o, $e - $o + 1)
        $entry = [regex]::Replace($entry, '^\[\d+\]\s*=\s*\{[^\r\n]*', "[$NewVC] = { -- $comment (ship pack)")
        $snPath = "$KK\shipnames.lua"; $ksn = ReadT $snPath
        if ($ksn -match "(?m)^\s*\[$NewVC\]\s*=") { throw "shipnames already has [$NewVC]" }
        $s0 = $ksn.IndexOf('shipGuiNameTable'); $close = MatchEnd $ksn ($ksn.IndexOf('{', $s0))
        WriteT $snPath $ksn.Insert($close, "`t$entry,$nl"); Log "  + shipnames: [$NewVC]"
    }
}

# ---- unitlib: first {...} containing VehicleClass after the unitlib marker
$ui = $t.LastIndexOf('unitlib'); $ulBg = ''
if ($ui -lt 0) { $mm = [regex]::Matches($t, '\{[ \t]*--[^\r\n]*\r?\n\s*\["Name"\]\s*=\s*"[^"]*",\s*\r?\n\s*\["VehicleClass"\]'); if ($mm.Count) { $ui = $mm[$mm.Count - 1].Index } }
if ($ui -ge 0) {
    $m = [regex]::Match($t.Substring($ui), '\{'); $o = $ui + $m.Index; $e = MatchEnd $t $o; $ent = $t.Substring($o, $e - $o + 1)
    if ($ent -match '\["VehicleClass"\]') {
        $ulBg = ([regex]::Match($ent, '\["GUITextureBackGround"\]\s*=\s*"([^"]+)"')).Groups[1].Value
        $ent = [regex]::Replace($ent, '(\["VehicleClass"\]\s*=\s*)\d+', "`${1}$NewVC")
        $ent = [regex]::Replace($ent, '^\{[^\r\n]*', "{ -- $comment (ship pack)")
        $ulPath = "$KK\scripts\datatables\unitlib.lua"; $ul = ReadT $ulPath
        $a = [regex]::Match($ul, "\[""VehicleClass""\]\s*=\s*$UlAnchor\s*,"); if (-not $a.Success) { throw "unitlib anchor $UlAnchor missing" }
        $s2 = $ul.LastIndexOf('{', $a.Index); $e2 = MatchEnd $ul $s2; $ins = $e2 + 1; if ($ul[$ins] -eq ',') { $ins++ }
        WriteT $ulPath $ul.Insert($ins, "$nl`t`t$ent,"); Log "  + unitlib: entry for $NewVC after $UlAnchor"
    }
}

if ($TextOnly) { return }
# ---- assets
$kkIdx = @{}; Get-ChildItem "$KK\models\textures", "$KK\interface\textures" -Recurse -File | % { $kkIdx[$_.Name.ToLower()] = 1 }
function CopyTo($src, $rel) {
    $dst = Join-Path $KK $rel
    if (Test-Path $dst) { return }
    if (-not $DryRun) { New-Item -ItemType Directory -Force (Split-Path $dst) | Out-Null; Copy-Item $src $dst; Add-Content $manifest -Encoding utf8 ('\' + $rel) }
    Log ("  + copy \{0} ({1:N0} KB)" -f $rel, ((Get-Item $src).Length / 1KB))
}
if ($FlatAssets) { foreach ($k in $FlatAssets.Keys) { CopyTo $FlatAssets[$k] $k } }
else {
    $root = $sf.DirectoryName
    foreach ($f in Get-ChildItem $root -Recurse -File | ? { $_.Extension -match '(?i)\.(mmod|dds|tga)$' }) {
        $rel = $f.FullName.Substring($root.Length + 1)
        if ($rel -match '(?i)\\bonus\\') { continue }   # optional alt skins would shadow the main textures
        $relU = $rel -replace '\\', '/'
        foreach ($k in $MeshRename.Keys) { if ($relU -ieq $k) { $rel = $MeshRename[$k] -replace '/', '\' } }
        if ($rel -match '(?i)^(models\\textures|interface\\textures)\\' -and $kkIdx[$f.Name.ToLower()]) { continue }
        CopyTo $f.FullName $rel
    }
}
foreach ($m in $finalRefs.Meshes) { if (-not $DryRun -and -not (Test-Path (Join-Path $KK $m))) { throw "mesh $m still missing after copy" } }
