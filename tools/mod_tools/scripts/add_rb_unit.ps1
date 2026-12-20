param([int]$Src, [int]$New, [string]$EnumName, [string]$UlAnchor, [string]$UlNameMatch = '', [string]$UlNameOverride = '',
      [string]$TrainFile = '', [string]$TrainKind = '', [int]$TrainAnchor = 0, [string]$TrainLabel = '', [switch]$DryRun)
. "$PSScriptRoot\rb_common.ps1"
$vcPath = "$KK\scripts\datatables\autoload\vehicleclasses.lua"
if (-not $global:rVCcache) { $global:rVCcache = Load-Table "$RBP\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass' }
$rVC = $global:rVCcache
$kVC = Load-Table $vcPath 'VehicleClass'
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$kEff = Load-Table "$KK\scripts\datatables\autoload\effects.lua" 'Effects'
$v = $rVC[$Src]; if (-not $v) { throw "RB has no VC $Src" }
if ($kVC[$New]) { throw "KK already has VC $New ($($kVC[$New].Comment))" }
$enumsPath = "$KK\universe\library\global.enums"; $enums = ReadT $enumsPath
if ($enums -match "(?mi)^\s*$EnumName\s*=") { throw "enum name $EnumName taken" }
if ($enums -match "(?m)=\s*$New\s*$") { throw "enum value $New taken" }

# ---- body with device remap
$body = $v.Raw
$body = [regex]::Replace($body, '(\["Gun"\]\s*=\s*\{)([^}]*)(\})', { param($m) $m.Groups[1].Value + [regex]::Replace($m.Groups[2].Value, '(=\s*)(\d+)', { param($n) $id = [int]$n.Groups[2].Value; if ($DevRemap.ContainsKey($id)) { $n.Groups[1].Value + $DevRemap[$id] } else { $n.Value } }) + $m.Groups[3].Value })
$body = [regex]::Replace($body, '(\["(?:Platform|Device|DeviceClass)"\]\s*=\s*)(\d+)', { param($n) $id = [int]$n.Groups[2].Value; if ($DevRemap.ContainsKey($id)) { $n.Groups[1].Value + $DevRemap[$id] } else { $n.Value } })
$refs = Get-Refs ([LuaVC]::StripComments($body))
$miss = @($refs.Guns | ? { -not $kDev[$_] }) + @($refs.Bullets | ? { -not $kBul[$_] } | % { "B$_" }) + @($refs.Efx | ? { -not $kEff[$_] } | % { "E$_" })
if ($miss.Count) { throw "VC $Src -> $New unresolved refs: $($miss -join ',')" }
$remapped = @($DevRemap.Keys | ? { $v.Body -match "=\s*$_\s*," -and $refs.Guns -contains $DevRemap[$_] })
WriteT $vcPath ((ReadT $vcPath).TrimEnd() + "$nl$nl-- [RB port $(Get-Date -f yyyy-MM-dd)] RB id $Src$nl" + "VehicleClass[$New] = -- $($v.Comment)$nl" + $body + $nl)
Log "  + vehicleclasses.lua: VehicleClass[$New] = RB $Src ($($v.Comment))$(if ($remapped) { ' devices remapped: ' + (($remapped | % { "$_->$($DevRemap[$_])" }) -join ',') })"

# ---- enums
$blocks = @('VehicleClasses'); if ($v.Fields['Type'] -match 'Fighter|Bomber|Kamikaze|Recon|Transport') { $blocks += 'PlaneClasses' } else { $blocks += 'ShipClasses' }
foreach ($b in $blocks) { $enums = ([regex]"(enum $b\s*\{\r?\n)").Replace($enums, "`$1`t$EnumName`t`t`t`t=$New$nl", 1); Log "  + global.enums: $b.$EnumName = $New" }
WriteT $enumsPath $enums

# ---- shipnames
if ($blocks -contains 'ShipClasses') {
    $rsn = ReadT "$RBP\shipnames.lua"; $m = [regex]::Match($rsn, "(?m)^[ \t]*\[$Src\]\s*=\s*\{[^}]*\},?")
    $snPath = "$KK\shipnames.lua"; $ksn = ReadT $snPath
    if ($ksn -match "(?m)^\s*\[$New\]\s*=") { throw "shipnames already has [$New]" }
    if ($m.Success) {
        $entry = ($m.Value.Trim() -replace "^\[$Src\]", "[$New]").TrimEnd(',') + ','
        $entry = $entry -replace '^\[(\d+)\]\s*=\s*\{\s*(--[^\r\n]*)?', "[`$1] = { -- $($v.Comment) (RB)"
        $s = $ksn.IndexOf('shipGuiNameTable'); $o = $ksn.IndexOf('{', $s); $d = 0; $e = $o
        for ($j = $o; $j -lt $ksn.Length; $j++) { if ($ksn[$j] -eq '{') { $d++ } elseif ($ksn[$j] -eq '}') { $d--; if ($d -eq 0) { $e = $j; break } } }
        $ksn = $ksn.Insert($e, "`t$entry$nl")
        WriteT $snPath $ksn; Log "  + shipnames.lua: [$New] from RB [$Src]"
    } else { Log "  ! shipnames: RB has no [$Src] entry (generic names will be used)" }
}

# ---- unitlib
$ulPath = "$KK\scripts\datatables\unitlib.lua"; $ul = ReadT $ulPath; $rul = ReadT "$RBP\scripts\datatables\unitlib.lua"
$cands = foreach ($mm in [regex]::Matches($rul, "\[""VehicleClass""\]\s*=\s*$Src\s*,")) {
    $s = $rul.LastIndexOf('{', $mm.Index); $d = 0; $e = $s
    for ($j = $s; $j -lt $rul.Length; $j++) { if ($rul[$j] -eq '{') { $d++ } elseif ($rul[$j] -eq '}') { $d--; if ($d -eq 0) { $e = $j; break } } }
    $rul.Substring($s, $e - $s + 1)
}
$ent = @($cands | ? { -not $UlNameMatch -or $_ -match $UlNameMatch }) | select -First 1
$ulBg = ''
if ($ent) {
    $ulBg = ([regex]::Match($ent, '\["GUITextureBackGround"\]\s*=\s*"([^"]+)"')).Groups[1].Value
    $ent = [regex]::Replace($ent, "(\[""VehicleClass""\]\s*=\s*)$Src", "`${1}$New")
    if ($UlNameOverride) { $ent = [regex]::Replace($ent, '(\["Name"\]\s*=\s*")[^"]*(")', "`${1}$UlNameOverride`$2") }
    $ent = [regex]::Replace($ent, '^\{[^\r\n]*', "{ -- $($v.Comment) (RB port)")
    $a = [regex]::Match($ul, "\[""VehicleClass""\]\s*=\s*$UlAnchor\s*,"); if (-not $a.Success) { throw "unitlib anchor $UlAnchor missing" }
    $s2 = $ul.LastIndexOf('{', $a.Index); $d = 0; $e2 = $s2
    for ($j = $s2; $j -lt $ul.Length; $j++) { if ($ul[$j] -eq '{') { $d++ } elseif ($ul[$j] -eq '}') { $d--; if ($d -eq 0) { $e2 = $j; break } } }
    $ins = $e2 + 1; if ($ul[$ins] -eq ',') { $ins++ }
    WriteT $ulPath $ul.Insert($ins, "$nl`t`t$ent,")
    Log "  + unitlib.lua: entry for $New after VC $UlAnchor"
} else { Log "  ! unitlib: no RB entry for $Src" }

# ---- training
if ($TrainFile) {
    $tp = "$KK\scripts\missions\traininggrounds\$TrainFile"; $tt = ReadT $tp; $before = $tt
    $tt = [regex]::Replace($tt, "(\r?\n)([ \t]*PrepareClass\($TrainAnchor\)[^\r\n]*)", "`$1`$2$nl`tPrepareClass($New)`t`t-- $($v.Comment) (RB port)", 1)
    if ($TrainKind -eq 'ship') { $tt = [regex]::Replace($tt, "(\r?\n)([ \t]*AddShipyardStock\(Mission\.SY,\s*$TrainAnchor,[^\r\n]*)", "`$1`$2$nl`tAddShipyardStock(Mission.SY, $New, 20, ""$TrainLabel"")`t-- RB port", 1) }
    else { $tt = [regex]::Replace($tt, "(\r?\n)([ \t]*AddAirBasePlanes\(Mission\.AF,\s*$TrainAnchor,[^\r\n]*)", "`$1`$2$nl`t`tAddAirBasePlanes(Mission.AF, $New, 20)`t`t-- $($v.Comment) (RB port)", 1) }
    if (([regex]::Matches($tt, "\b$New\b")).Count -lt 2) { throw "training anchor $TrainAnchor not found in $TrainFile" }
    WriteT $tp $tt; Log "  + $TrainFile`: PrepareClass($New) + $(if ($TrainKind -eq 'ship') { 'AddShipyardStock' } else { 'AddAirBasePlanes' })($New)"
}

# ---- assets
$rbTex = $global:rbTexCache; if (-not $rbTex) { $rbTex = Get-TexIndex $RBP; $global:rbTexCache = $rbTex }
$kkTex = Get-TexIndex $KK
$doneMesh = @{}
foreach ($mesh in ($refs.Meshes | sort { $_.ToLower() } -Unique)) {
    $mp = Join-Path $RBP ($mesh -replace '/', '\'); $dir = Split-Path $mp; $base = [IO.Path]::GetFileNameWithoutExtension($mp)
    if (Test-Path $dir) { Get-ChildItem $dir -File | ? { ($_.BaseName -ieq $base -or $_.BaseName -ieq "${base}_enemy") -and -not $doneMesh[$_.FullName.ToLower()] } | % { $doneMesh[$_.FullName.ToLower()] = 1; Copy-MeshWithTextures ($_.FullName.Substring($RBP.Length + 1)) $rbTex $kkTex } }
    elseif (-not (Test-Path (Join-Path $KK ($mesh -replace '/', '\')))) { throw "mesh $mesh missing" }
}
$strs = @([regex]::Matches($body, '"([^"]+\.(?:tga|dds))"') | % { $_.Groups[1].Value })
if ($ulBg) { $strs += $ulBg }
foreach ($s in $strs) {
    $n = ([IO.Path]::GetFileNameWithoutExtension($s) + '.dds').ToLower()
    if ($kkTex[$n]) { continue }
    if ($rbTex[$n]) { [void](Copy-RB $rbTex[$n]); $kkTex[$n] = $rbTex[$n] } else { $script:texMissing += "$n (icon/flag)" }
}
if ($script:texConflicts) { Log "  ! same-name textures differ (kept KK): $(($script:texConflicts | sort -Unique) -join ', ')" }
if ($script:texMissing) { Log "  ! not found loose in RB (probably packed in game data): $(($script:texMissing | sort -Unique) -join ', ')" }
