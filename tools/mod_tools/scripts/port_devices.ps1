param([int[]]$PlaneIds, [switch]$DryRun)
. "$PSScriptRoot\common.ps1"
$log = 'C:\BSP\Battlestation Pacifics\MOD\install_log.txt'
$manifest = 'C:\BSP\Battlestation Pacifics\_backup_KK_original\added_files.txt'
function Log($m) { if (-not $DryRun) { Add-Content $log -Encoding utf8 $m }; Write-Output $m }
$nl = "`r`n"
$devPath = "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua"
$bulPath = "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua"
$wVC  = Load-Table "$WOM\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$wDev = Load-Table "$WOM\scripts\datatables\autoload\deviceclasses.lua" 'DeviceClass'
$wBul = Load-Table "$WOM\scripts\datatables\autoload\bulletclasses.lua" 'Bullets'
$kDev = Load-Table $devPath 'ArcadeTable'
$kBul = Load-Table $bulPath 'ArcadeTable'
$kEff = Load-Table "$KK\scripts\datatables\autoload\effects.lua" 'Effects'

function Convert-Body($raw) {
    $ls = $raw -split "`r?`n"
    (0..($ls.Count - 1) | % { $l = $ls[$_]; if ($_ -gt 0 -and $l.StartsWith("`t")) { $l.Substring(1) } else { $l } }) -join $nl
}

# devices needed = referenced by the planes and missing in KK
$needDev = New-Object System.Collections.Generic.SortedSet[int]
foreach ($p in $PlaneIds) { foreach ($g in (Get-Refs $wVC[$p].Body).Guns) { if (-not $kDev[$g]) { [void]$needDev.Add($g) } } }
$needBul = New-Object System.Collections.Generic.SortedSet[int]
$meshes = New-Object System.Collections.Generic.List[string]
foreach ($d in $needDev) {
    if (-not $wDev[$d]) { throw "Device $d missing in WoM too" }
    $b = $wDev[$d].Body
    foreach ($m in [regex]::Matches($b, '\["Bullet"\]\s*=\s*(\d+)')) { $x = [int]$m.Groups[1].Value; if (-not $kBul[$x]) { [void]$needBul.Add($x) } }
    foreach ($m in [regex]::Matches($b, '\["\w*Efx\w*"\]\s*=\s*(\d+)')) { if (-not $kEff[[int]$m.Groups[1].Value]) { throw "Device $d needs effect $($m.Groups[1].Value) missing in KK" } }
    foreach ($m in [regex]::Matches($b, '"([^"]+\.mmod)"', 'IgnoreCase')) { $meshes.Add($m.Groups[1].Value) }
}
foreach ($x in $needBul) {
    if (-not $wBul[$x]) { throw "Bullet $x missing in WoM" }
    foreach ($m in [regex]::Matches($wBul[$x].Body, '\["\w*Efx\w*"\]\s*=\s*(\d+)')) { if (-not $kEff[[int]$m.Groups[1].Value]) { throw "Bullet $x needs effect $($m.Groups[1].Value) missing in KK" } }
    foreach ($m in [regex]::Matches($wBul[$x].Body, '"([^"]+\.mmod)"', 'IgnoreCase')) { $mm = $m.Groups[1].Value; if (-not (Test-Path "$KK\models\$mm")) { throw "Bullet $x mesh $mm missing in KK" } }
}
Log "  devices to add: $($needDev -join ',')"
Log "  bullets to add: $($needBul -join ',')"

# append to arcade tables
$stamp = "$nl$nl-- [WoM port $(Get-Date -f yyyy-MM-dd)]"
$dt = $stamp; foreach ($d in $needDev) { $dt += "$nl" + "ArcadeTable[$d] = -- $($wDev[$d].Comment)$nl" + (Convert-Body $wDev[$d].Raw) + $nl }
$bt = $stamp; foreach ($x in $needBul) { $bt += "$nl" + "ArcadeTable[$x] = -- $($wBul[$x].Comment)$nl" + (Convert-Body $wBul[$x].Raw) + $nl }
if (-not $DryRun) {
    [IO.File]::WriteAllText($devPath, ([IO.File]::ReadAllText($devPath, $enc)).TrimEnd() + $dt, $enc)
    if ($needBul.Count) { [IO.File]::WriteAllText($bulPath, ([IO.File]::ReadAllText($bulPath, $enc)).TrimEnd() + $bt, $enc) }
}
Log "  + arcade\deviceclasses.lua: $($needDev.Count) entries appended"
Log "  + arcade\bulletclasses.lua: $($needBul.Count) entries appended"

# device meshes (+ textures) not in KK
foreach ($mm in ($meshes | sort -Unique)) {
    $rel = $mm -replace '/', '\'
    if (Test-Path "$KK\$rel") { continue }
    $src = "$WOM\$rel"; if (-not (Test-Path $src)) { throw "Device mesh $mm missing in WoM" }
    $files = @($src)
    $str = $enc.GetString([IO.File]::ReadAllBytes($src))
    foreach ($t in ([regex]::Matches($str, '[\w\-]+\.(?:dds|tga)', 'IgnoreCase') | % { $_.Value } | sort -Unique)) {
        if ((Test-Path "$WOM\models\textures\$t") -and -not (Get-ChildItem "$KK\models\textures" -Recurse -Filter $t -EA 0 | select -First 1)) { $files += "$WOM\models\textures\$t" }
    }
    foreach ($f in $files) {
        $r = $f.Substring($WOM.Length); if (Test-Path "$KK$r") { continue }
        if (-not $DryRun) { New-Item -ItemType Directory -Force (Split-Path "$KK$r") | Out-Null; Copy-Item $f "$KK$r"; Add-Content $manifest -Encoding utf8 $r }
        Log ("  + copy {0} ({1:N0} KB)" -f $r, ((Get-Item $f).Length / 1KB))
    }
}
