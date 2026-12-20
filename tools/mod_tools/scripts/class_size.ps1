# Read-only: VehicleClass camera values next to the real size of the class model (root BoundingBox).
param([int[]]$Ids)
. 'C:\BSP\Battlestation Pacifics\MOD\tools_mmod\load.ps1'
$g = 'C:\BSP\BSP_Source\out\game'
$enc = [Text.Encoding]::GetEncoding(28591)
$t = [IO.File]::ReadAllText("$g\scripts\datatables\autoload\vehicleclasses.lua", $enc)
foreach ($id in $Ids) {
    $m = [regex]::Match($t, "(?s)\r?\nVehicleClass\[\s*$id\s*\]\s*=(.*?)(?=\r?\nVehicleClass\[|\z)").Groups[1].Value
    if (-not $m) { "$id not found"; continue }
    $f = { param($k) [regex]::Match($m, "\[`"$k`"\]\s*=\s*`"?([^,`"\r\n]+)").Groups[1].Value }
    $mesh = [regex]::Match($m, '(?s)\["Mesh"\]\s*=\s*(?:Platform\(\s*)?"([^"]+)"').Groups[1].Value
    $p = Join-Path $g ($mesh -replace '/', '\')
    $size = 'mesh missing'
    if (Test-Path $p) { $bb = [Chunk]::Load($p).Kid('BoundingBox').Raw; $v = 0..5 | % { [BitConverter]::ToSingle($bb, 4 * $_) }; $size = 'L={0:F0} W={1:F0} H={2:F0}' -f ($v[5] - $v[2]), ($v[3] - $v[0]), ($v[4] - $v[1]) }
    '{0,4} {1,-30} {2,-26} Length={3,-5} cam F/S/V/Min={4}/{5}/{6}/{7}  model {8}  {9}' -f $id, (& $f 'Comment'), (& $f 'Name'), (& $f 'Length'), (& $f 'CameraDistanceFront'), (& $f 'CameraDistanceSide'), (& $f 'CameraDistanceVertical'), (& $f 'CameraMinHeight'), $size, $mesh
}
