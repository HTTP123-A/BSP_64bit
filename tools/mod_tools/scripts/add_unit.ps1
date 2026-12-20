param([int]$Id, [string]$EnumName, [string]$AfterUnitlibVC = '810', [string]$TrainingFile = '', [int]$TrainAnchor = 810, [switch]$DryRun)
. "$PSScriptRoot\common.ps1"
$log = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'
$manifest = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\added_files.txt'
function Log($m) { if (-not $DryRun) { Add-Content $log -Encoding utf8 $m }; Write-Output $m }
function ReadT($p) { [IO.File]::ReadAllText($p, $enc) }
function WriteT($p, $t) { if (-not $DryRun) { [IO.File]::WriteAllText($p, $t, $enc) } }

$vcPath = "$KK\scripts\datatables\autoload\vehicleclasses.lua"
$kVC = Load-Table $vcPath 'VehicleClass'
$wVC = Load-Table "$WOM\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
if ($kVC[$Id]) { throw "ID $Id already in KK VehicleClass ($($kVC[$Id].Comment))" }
$enumsPath = "$KK\universe\library\global.enums"
$enums = ReadT $enumsPath
if ($enums -match "(?m)^\s*$EnumName\s*=") { throw "Enum name $EnumName already used" }
if ($enums -match "(?m)=\s*$Id\s*$") { throw "Enum value $Id already used" }
$w = $wVC[$Id]; if (-not $w) { throw "WoM has no VC $Id" }
$kDevChk = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kBulChk = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$refs0 = Get-Refs $w.Body
$miss = @($refs0.Guns | ? { -not $kDevChk[$_] }) + @($refs0.Bullets | ? { -not $kBulChk[$_] } | % { "B$_" })
if ($miss.Count) { throw "VC $Id references devices/bullets missing in KK: $($miss -join ',')" }
$ulBg = ''

# ---- 1. vehicle class body -> KK format
$nl = "`r`n"
$lines = $w.Raw -split "`r?`n"
$out = New-Object System.Collections.Generic.List[string]
for ($i = 0; $i -lt $lines.Count; $i++) {
    $l = $lines[$i]
    if ($i -gt 0 -and $l.StartsWith("`t")) { $l = $l.Substring(1) }   # WoM is nested one level deeper
    if ($l -match '^\s*\["UnlockID"\]') { continue }
    $out.Add($l)
    if ($l -match '^(\s*)\["HP"\]\s*=\s*([\d\.]+)') { $out.Add("$($matches[1])[""HP_Realistic""] = $($matches[2]),") }
}
$entry = "$nl$nl-- [WoM port $(Get-Date -f yyyy-MM-dd)]$nl" + "VehicleClass[$Id] = -- $($w.Comment)$nl" + ($out -join $nl) + $nl
$vcText = ReadT $vcPath
WriteT $vcPath ($vcText.TrimEnd() + $entry)
Log "  + vehicleclasses.lua: VehicleClass[$Id] ($($w.Comment)) appended"

# ---- 2. enums (VehicleClasses + PlaneClasses for planes)
$blocks = @('VehicleClasses'); if ($w.Fields['Type'] -match 'Fighter|Bomber|Kamikaze|Recon|Transport|Plane') { $blocks += 'PlaneClasses' }
foreach ($b in $blocks) {
    $rx = [regex]"(enum $b\s*\{\r?\n)"
    if (-not $rx.IsMatch($enums)) { throw "enum $b not found" }
    $enums = $rx.Replace($enums, "`$1`t$EnumName`t`t`t`t=$Id$nl", 1)
    Log "  + global.enums: $b.$EnumName = $Id"
}
WriteT $enumsPath $enums

# ---- 3. unitlib entry after the given anchor VC
$ulPath = "$KK\scripts\datatables\unitlib.lua"
$ul = ReadT $ulPath
$wul = ReadT "$WOM\scripts\datatables\unitlib.lua"
$m = [regex]::Match($wul, "\[""VehicleClass""\]\s*=\s*$Id\s*,")
if ($m.Success) {
    # WoM entry: from preceding '{' to its matching '}'
    $s = $wul.LastIndexOf('{', $m.Index); $d = 0; $e = $s
    for ($j = $s; $j -lt $wul.Length; $j++) { if ($wul[$j] -eq '{') { $d++ } elseif ($wul[$j] -eq '}') { $d--; if ($d -eq 0) { $e = $j; break } } }
    $ulBg = ([regex]::Match($wul.Substring($s, $e - $s), '\["GUITextureBackGround"\]\s*=\s*"([^"]+)"')).Groups[1].Value
    $body = $wul.Substring($s + 1, $e - $s - 1) -replace '(?m)^[ \t]*--[^\r\n]*\r?\n', ''
    $newEntry = "$nl`t`t{ -- $($w.Comment) (WoM port)$nl" + $body.Trim("`r","`n").TrimEnd() + "$nl`t`t},"
    $a = [regex]::Match($ul, "\[""VehicleClass""\]\s*=\s*$AfterUnitlibVC\s*,")
    if (-not $a.Success) { throw "unitlib anchor $AfterUnitlibVC not found" }
    $s2 = $ul.LastIndexOf('{', $a.Index); $d = 0; $e2 = $s2
    for ($j = $s2; $j -lt $ul.Length; $j++) { if ($ul[$j] -eq '{') { $d++ } elseif ($ul[$j] -eq '}') { $d--; if ($d -eq 0) { $e2 = $j; break } } }
    $ins = $e2 + 1; if ($ul[$ins] -eq ',') { $ins++ }
    $ul = $ul.Insert($ins, $newEntry)
    WriteT $ulPath $ul
    Log "  + unitlib.lua: entry for $Id inserted after VC $AfterUnitlibVC"
} else { Log "  ! unitlib: WoM has no entry for $Id" }

# ---- 4. training grounds
if ($TrainingFile) {
    $tp = "$KK\scripts\missions\traininggrounds\$TrainingFile"
    $tt = ReadT $tp
    $tt = [regex]::Replace($tt, "(\r?\n)([ \t]*PrepareClass\($TrainAnchor\)[^\r\n]*)", "`$1`$2$nl`tPrepareClass($Id)`t`t-- $($w.Comment) (WoM port)", 1)
    $tt = [regex]::Replace($tt, "(\r?\n)([ \t]*AddAirBasePlanes\(Mission\.AF,\s*$TrainAnchor,[^\r\n]*)", "`$1`$2$nl`t`tAddAirBasePlanes(Mission.AF, $Id, 20)`t`t-- $($w.Comment) (WoM port)", 1)
    WriteT $tp $tt
    Log "  + $TrainingFile`: PrepareClass($Id) + AddAirBasePlanes($Id)"
}

# ---- 5. assets: mesh(es) + textures + icons, never overwrite
$r = Get-Refs $w.Body
$files = New-Object System.Collections.Generic.List[string]
foreach ($mesh in $r.Meshes) {
    $mp = Join-Path $WOM ($mesh -replace '/', '\')
    $dir = Split-Path $mp; $base = [IO.Path]::GetFileNameWithoutExtension($mp)
    Get-ChildItem $dir -File | ? { $_.BaseName -ieq $base -or $_.BaseName -ieq "${base}_enemy" } | % { $files.Add($_.FullName) }
    foreach ($mf in @($files)) {
        $str = $enc.GetString([IO.File]::ReadAllBytes($mf))
        foreach ($t in ([regex]::Matches($str, '[\w\-]+\.(?:dds|tga)', 'IgnoreCase') | % { $_.Value } | sort -Unique)) {
            $tw = "$WOM\models\textures\$t"
            if ((Test-Path $tw) -and -not (Get-ChildItem "$KK\models\textures" -Recurse -Filter $t -EA 0 | select -First 1)) { if (-not $files.Contains($tw)) { $files.Add($tw) } }
        }
    }
}
$icon = [IO.Path]::GetFileNameWithoutExtension(($w.Fields['SMIcon'] -replace '_sm$', ''))
$icon = ([IO.Path]::GetFileName($w.Fields['SMIcon']) -replace '_sm\.\w+$', '')
$iconPaths = @("interface\textures\gui\units\${icon}_sm.dds", "interface\textures\fe\units\${icon}_ul.dds")
if ($ulBg) { $iconPaths += "interface\textures\fe\units\" + ($ulBg -replace '\.tga$', '.dds') }
foreach ($p in ($iconPaths | sort -Unique)) { if (Test-Path "$WOM\$p") { $files.Add("$WOM\$p") } else { Log "  ! icon missing in WoM: $p" } }
foreach ($f in $files) {
    $rel = $f.Substring($WOM.Length); $dst = "$KK$rel"
    if (Test-Path $dst) { Log "  = exists, skipped: $rel"; continue }
    if (-not $DryRun) { New-Item -ItemType Directory -Force (Split-Path $dst) | Out-Null; Copy-Item $f $dst; Add-Content $manifest -Encoding utf8 $rel }
    Log ("  + copy {0} ({1:N0} KB)" -f $rel, ((Get-Item $f).Length / 1KB))
}
