param([int[]]$Ids)
. "$PSScriptRoot\common.ps1"
$RB = 'C:\BSP\Battlestation Pacifics\MOD\Kantai Kessen V 1.26.14 Bate Realistic Build\Battlestations Pacific'
$rVC  = Load-Table "$RB\scripts\datatables\autoload\vehicleclasses.lua" 'VehicleClass'
$rDev = Load-Table "$RB\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$kDev = Load-Table "$KK\scripts\datatables\classtables\arcade\deviceclasses.lua" 'ArcadeTable'
$rBul = Load-Table "$RB\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
$kBul = Load-Table "$KK\scripts\datatables\classtables\arcade\bulletclasses.lua" 'ArcadeTable'
function Get-DepClass($r, $k) { if (-not $r) { 'MISSING-RB' } elseif (-not $k) { 'rbonly' } elseif ((Norm $r.Body) -eq (Norm $k.Body)) { 'same' } elseif ($r.Comment -eq $k.Comment) { 'stats' } else { 'CLASH' } }
$devAll = @{}; $bulAll = @{}; $assets = @{}
foreach ($id in $Ids) {
    $v = $rVC[$id]; $refs = Get-Refs $v.Body
    $g = foreach ($d in ($refs.Guns | sort)) { $c = Get-DepClass $rDev[$d] $kDev[$d]; $devAll[$d] = $c; "$d=$c" }
    $b = foreach ($x in ($refs.Bullets | sort)) { $c = Get-DepClass $rBul[$x] $kBul[$x]; $bulAll[$x] = $c; "B$x=$c" }
    "{0} {1,-26} {2}" -f $id, $v.Comment, ((@($g) + @($b) | ? { $_ -notmatch '=same$' }) -join ' ')
}
"--- devices needing port (rbonly/CLASH) and their bullets:"
foreach ($d in ($devAll.Keys | ? { $devAll[$_] -in 'rbonly','CLASH' } | sort)) {
    $body = $rDev[$d].Body
    $bs = [regex]::Matches($body, '\["Bullet"\]\s*=\s*(\d+)') | % { $x = [int]$_.Groups[1].Value; $c = Get-DepClass $rBul[$x] $kBul[$x]; $bulAll[$x] = $c; "B$x=$c" }
    $ms = [regex]::Matches($body, '"([^"]+\.mmod)"', 'IgnoreCase') | % { $m = $_.Groups[1].Value; $m + $(if (Test-Path (Join-Path $KK $m)) { '(KK)' } elseif (Test-Path (Join-Path $RB $m)) { '(RB)' } else { '(NONE)' }) }
    "{0} {1} '{2}' KK='{3}' {4} {5}" -f $d, $devAll[$d], $rDev[$d].Comment, $kDev[$d].Comment, ($bs -join ','), ($ms -join ',')
}
"--- bullets rbonly/CLASH:"
foreach ($x in ($bulAll.Keys | ? { $bulAll[$_] -in 'rbonly','CLASH' } | sort)) { "B{0} {1} '{2}' KK='{3}'" -f $x, $bulAll[$x], $rBul[$x].Comment, $kBul[$x].Comment }
"--- 'stats' devices (same name, RB rebalanced; will use KK version): " + (($devAll.Keys | ? { $devAll[$_] -eq 'stats' } | sort) -join ',')
