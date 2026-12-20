. "$PSScriptRoot\common.ps1"
$RB = 'C:\BSP\Battlestation Pacifics\MOD\Kantai Kessen V 1.26.14 Bate Realistic Build\Battlestations Pacific'
$global:RB = $RB
$rVC  = Load-Table "$RB\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$kVC  = Load-Table "$KK\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$rDev = Load-Table "$RB\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$rBul = Load-Table "$RB\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$rEff = Load-Table "$RB\scripts\datatables\autoload\effects.lua" 'Effects'
$kEff = Load-Table "$KK\scripts\datatables\autoload\effects.lua" 'Effects'
function MeshOf($e) { ([regex]::Match($e.Body, '"([^"]+\.mmod)"', 'IgnoreCase')).Groups[1].Value }

$units = @()
foreach ($id in ($rVC.Keys | sort)) {
    $r = $rVC[$id]; $k = $kVC[$id]
    if (-not $k) { $st = 'NEW' }
    elseif ((MeshOf $r) -ine (MeshOf $k) -and $r.Comment -ne $k.Comment) { $st = 'SWAP' }
    else { continue }
    $units += [pscustomobject]@{ Id = $id; St = $st; Comment = $r.Comment; Type = $r.Fields['Type']; Race = $r.Fields['Race']; KK = $(if ($k) { $k.Comment } else { '' }); Mesh = (MeshOf $r) }
}
$units | ft -AutoSize | Out-String -Width 250
