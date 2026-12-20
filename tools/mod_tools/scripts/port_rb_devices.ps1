param([switch]$DryRun)
. "$PSScriptRoot\rb_common.ps1"
$devPath = "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua"
$bulPath = "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua"
$rDev = Load-Table "$RBP\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kDev = Load-Table $devPath 'ArcadeTable'
$rBul = Load-Table "$RBP\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$kBul = Load-Table $bulPath 'ArcadeTable'
$kEff = Load-Table "$KK\scripts\datatables\autoload\effects.lua" 'Effects'

$rbOnly  = 533,534,535,559,560,561,566,567,568,569,570,574,575,576,577,578,579,580,589,882
$bullets = 172,173,174,201,268
$stamp = "$nl$nl-- [RB port $(Get-Date -f yyyy-MM-dd)] Kantai Kessen 1.26.14 Realistic Build"
$dt = $stamp; $meshes = @()

function MeshList($body) { [regex]::Matches($body, '"([^"]+\.mmod)"', 'IgnoreCase') | % { $_.Groups[1].Value } }
function Check-Body($id, $body) {
    foreach ($m in [regex]::Matches($body, '\["\w*Efx\w*"\]\s*=\s*(\d+)')) { if (-not $kEff[[int]$m.Groups[1].Value]) { throw "device $id needs effect $($m.Groups[1].Value) missing in KK" } }
    foreach ($m in [regex]::Matches($body, '\["Bullet"\]\s*=\s*(\d+)')) { $b = [int]$m.Groups[1].Value; if (-not $kBul[$b] -and $bullets -notcontains $b) { throw "device $id needs bullet $b missing" } }
}

foreach ($d in $rbOnly) {
    if ($kDev[$d]) { throw "device $d already exists in KK ($($kDev[$d].Comment))" }
    Check-Body $d $rDev[$d].Body
    $dt += "$nl" + "ArcadeTable[$d] = -- $($rDev[$d].Comment)$nl" + $rDev[$d].Raw + $nl
    $meshes += MeshList $rDev[$d].Body
}
foreach ($src in ($DevRemap.Keys | sort)) {
    $new = $DevRemap[$src]
    if ($kDev[$new]) { throw "target device $new already exists in KK" }
    if ($src -eq 515) {
        $body = $rDev[515].Raw; $how = 'RB body (KK 515 is a different gun)'
    } else {
        $kM = @(MeshList $kDev[$src].Raw | % { $_.ToLower() } | sort -Unique); $rM = @(MeshList $rDev[$src].Raw | sort { $_.ToLower() } -Unique)
        if ($kM.Count -eq 1 -and $rM.Count -ge 1) {
            $body = [regex]::Replace($kDev[$src].Raw, [regex]::Escape($kM[0]), $rM[0].Replace('$', '$$'), 'IgnoreCase'); $how = "KK stats + RB model $($rM[0])"
        } else { $body = $rDev[$src].Raw; $how = 'RB body (mesh count mismatch)' }
    }
    Check-Body $new $body
    $dt += "$nl" + "ArcadeTable[$new] = -- $($rDev[$src].Comment) [RB model, was $src]$nl" + $body + $nl
    $meshes += MeshList $body
    Log "  device $src -> $new : $how"
}
$bt = $stamp
foreach ($b in $bullets) {
    if ($kBul[$b]) { throw "bullet $b already exists in KK" }
    foreach ($m in [regex]::Matches($rBul[$b].Body, '\["\w*Efx\w*"\]\s*=\s*(\d+)')) { if (-not $kEff[[int]$m.Groups[1].Value]) { throw "bullet $b effect missing" } }
    foreach ($m in MeshList $rBul[$b].Body) { if (-not (Test-Path "$KK\models\$m")) { if (Test-Path "$RBP\models\$m") { $meshes += "models/$m" } else { throw "bullet $b mesh $m missing" } } }
    $bt += "$nl" + "ArcadeTable[$b] = -- $($rBul[$b].Comment)$nl" + $rBul[$b].Raw + $nl
}
WriteT $devPath ((ReadT $devPath).TrimEnd() + $dt)
WriteT $bulPath ((ReadT $bulPath).TrimEnd() + $bt)
Log "  + arcade\deviceclasses.lua: $($rbOnly.Count) RB devices (same IDs) + $($DevRemap.Count) remapped (600-611)"
Log "  + arcade\bulletclasses.lua: bullets $($bullets -join ',')"

$rbTex = Get-TexIndex $RBP; $kkTex = Get-TexIndex $KK
foreach ($m in ($meshes | sort { $_.ToLower() } -Unique)) { Copy-MeshWithTextures $m $rbTex $kkTex }
if ($script:texConflicts) { Log "  ! same-name textures differ RB vs KK (kept KK): $(($script:texConflicts | sort -Unique) -join ', ')" }
if ($script:texMissing) { Log "  ! textures not found loose in RB (probably packed): $(($script:texMissing | sort -Unique) -join ', ')" }
