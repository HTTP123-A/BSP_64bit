. "$PSScriptRoot\common.ps1"
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kVC  = Load-Table "$KK\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
# which ship classes use each device (and their race)
$users = @{}
foreach ($v in $kVC.Values) { if ($v.Fields['Type'] -match 'Fighter|Bomber|Recon|Kamikaze|LandFort|Transport') { continue }
    foreach ($g in (Get-Refs $v.Body).Guns) { $users[[int]$g] += @("$($v.Fields['Race'])") } }
function Caliber($s) {
    if ($s -match '(\d+(?:\.\d+)?)\s*mm') { return [double]$matches[1] }
    if ($s -match '(\d+(?:\.\d+)?)\s*cm\b') { return [double]$matches[1] * 10 }
    if ($s -match "(\d+(?:\.\d+)?)\s*(?:''|`"|inch|in\b)") { return [math]::Round([double]$matches[1] * 25.4) }
    return 0 }
$rows = foreach ($d in $kDev.Values) {
    $f = $d.Fields; if (-not $f['HorzRotSpeed']) { continue }
    $mesh = ([regex]::Match($d.Body, '"models/devices/([^/"]+)/', 'IgnoreCase')).Groups[1].Value.ToLower()
    $nat = switch -regex ($mesh) { '^us' { 'US' } '^japan' { 'JP' } '^kms' { 'DE' } '^(rn|uk)' { 'UK' } '^ussr' { 'SU' } '^italy' { 'IT' } '^france' { 'FR' } default { '?' } }
    if ($nat -eq '?') { $r = @($users[[int]$d.Id] | group | sort Count -Desc)[0].Name; $nat = switch ($r) { '1' { 'JP*' } '2' { 'US*' } '3' { 'UK*' } '4' { 'DE*' } default { '?' } } }
    $name = "$($d.Comment) $($f['Name'])"; $cal = Caliber $name
    if (-not $cal) { $bul = ([regex]::Match($d.Body, '\["Bullet"\]\s*=\s*(\d+)')).Groups[1].Value; if ($bul) { $cal = Caliber ($kBul[[int]$bul].Comment) } }
    $reload = ([regex]::Matches($d.Body, '\["ReloadTime"\]\s*=\s*([\d\.]+)') | % { [double]$_.Groups[1].Value } | select -First 1)
    $barrels = ([regex]::Matches($d.Body, '\["Bullet"\]\s*=\s*\{') ).Count
    [pscustomobject]@{ Id = [int]$d.Id; Name = $name.Trim(); Func = $f['Function']; Type = $f['Type']; Nat = $nat; Cal = $cal; H = [double]$f['HorzRotSpeed']; V = [double]$f['VertRotSpeed']; Reload = $reload; Ships = @($users[[int]$d.Id]).Count; Mesh = $mesh }
}
$rows | Export-Csv "$sp\gun_survey.csv" -NoType -Encoding utf8
$rows
