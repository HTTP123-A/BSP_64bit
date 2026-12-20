# Control surfaces on rebuilt plane skins (PlaneCtrl.cs). Dot-source after ld.ps1 with PlaneCtrl.cs.
# A surface = hinge line A -> B (world, right side for paired surfaces), 'up' = thickness direction,
# T = half thickness kept, C = chord limit behind the hinge, EndA/EndB = stop the surface at A/B (else it runs on to the edge).
function V3($x, $y, $z) { , ([double[]]@($x, $y, $z)) }
function VSub($a, $b) { V3 ($a[0] - $b[0]) ($a[1] - $b[1]) ($a[2] - $b[2]) }
function VDot($a, $b) { $a[0] * $b[0] + $a[1] * $b[1] + $a[2] * $b[2] }
function VCross($a, $b) { V3 ($a[1] * $b[2] - $a[2] * $b[1]) ($a[2] * $b[0] - $a[0] * $b[2]) ($a[0] * $b[1] - $a[1] * $b[0]) }
function VNorm($a) { $l = [Math]::Sqrt((VDot $a $a)); V3 ($a[0] / $l) ($a[1] / $l) ($a[2] / $l) }
function Mirror-Plane($p) { , ([single[]]@(-$p[0], $p[1], $p[2], $p[3])) }
function Get-MidY($f, $x, $z, $sub = 0) { foreach ($r in 0.3, 0.5, 0.8, 1.2) { try { return [double][PlaneCtrl]::MidY($f, $sub, $x, $z, $r, -50, 50) } catch {} }; throw "no skin near $x,$z" }
# box around an end point: +-0.4 along everything, but only the part behind the hinge
function Get-EndBox($P, $m, $n, $T, $C) { $lo = @(1e9, 1e9, 1e9); $hi = @(-1e9, -1e9, -1e9); foreach ($e2 in (-$T - 0.1), ($T + 0.1)) { foreach ($e3 in (-$C - 0.1), 0.05) { foreach ($e1 in -0.4, 0.4) { for ($k = 0; $k -lt 3; $k++) { $sp = if ($k -eq 0) { 1 } else { 0 }; $v = $P[$k] + $m[$k] * $e2 + $n[$k] * $e3; $lo[$k] = [Math]::Min($lo[$k], $v - 0.4); $hi[$k] = [Math]::Max($hi[$k], $v + 0.4) } } } }; , ([double[]]($lo + $hi)) }
function New-PlaneRule($bone, $planes) { $r = New-Object PlaneCtrl+Rule; $r.Bone = $bone; $r.Box = $null; $flat = New-Object 'Collections.Generic.List[single]'; foreach ($p in $planes) { foreach ($v in $p) { $flat.Add([single]$v) } }; $r.Planes = $flat.ToArray(); $r }
# one surface on one side. $sx = 1 right/as given, -1 mirrored in x. Returns rule; adds cuts to $script:cuts
function Add-Surface($f, $bone, $A, $B, $up, $T, $C, [bool]$EndA, [bool]$EndB, $sx, $Extra) {
    $A = V3 ($A[0] * $sx) $A[1] $A[2]; $B = V3 ($B[0] * $sx) $B[1] $B[2]
    $dir = VNorm (VSub $B $A); $n = VNorm (VCross $dir $up); if ($n[2] -lt 0) { $n = V3 (-$n[0]) (-$n[1]) (-$n[2]) }; $d = - (VDot $n $A)
    $m = VNorm (VCross $dir $n); $mA = VDot $m $A; $eps = 0.005
    $item = [PlaneCtrl]::ItemOf($f, $bone); $mid = V3 (($A[0] + $B[0]) / 2) (($A[1] + $B[1]) / 2) (($A[2] + $B[2]) / 2)
    [PlaneCtrl]::SetPivot($f, $item, $mid[0], $mid[1], $mid[2], [single[]]@($dir[0], $dir[1], $dir[2])) | Write-Host
    $pl = @(, @($n[0], $n[1], $n[2], ($d - $eps)))                       # behind the hinge
    $pl += , @(-$n[0], -$n[1], -$n[2], (-$d - $C))                       # chord limit
    $pl += , @($m[0], $m[1], $m[2], (-$mA - $T)); $pl += , @(-$m[0], -$m[1], -$m[2], ($mA - $T))   # thickness
    if ($EndA) { $pl += , @(-$dir[0], -$dir[1], -$dir[2], ((VDot $dir $A) - $eps)) }
    if ($EndB) { $pl += , @($dir[0], $dir[1], $dir[2], (- (VDot $dir $B) - $eps)) }
    # box of triangle centres for the cuts: the surface's own oriented region (span A..B +- 0.15, thickness +- T+0.1, chord -C-0.1 .. +0.3), as an axis box
    $lo = @(1e9, 1e9, 1e9); $hi = @(-1e9, -1e9, -1e9); $mg = $C + 0.3
    foreach ($e1 in -0.15, 1.15) { foreach ($e2 in (-$T - 0.1), ($T + 0.1)) { foreach ($e3 in (-$C - 0.1), 0.3) { $L = [Math]::Sqrt((VDot (VSub $B $A) (VSub $B $A)))
        for ($k = 0; $k -lt 3; $k++) { $v = $A[$k] + $dir[$k] * $e1 * $L + $m[$k] * $e2 + $n[$k] * $e3; if ($v -lt $lo[$k]) { $lo[$k] = $v }; if ($v -gt $hi[$k]) { $hi[$k] = $v } } } } }
    if (-not $EndB) { $L = [Math]::Sqrt((VDot (VSub $B $A) (VSub $B $A))); for ($k = 0; $k -lt 3; $k++) { $v = $A[$k] + $dir[$k] * 2 * $L; if ($v -lt $lo[$k]) { $lo[$k] = $v }; if ($v -gt $hi[$k]) { $hi[$k] = $v } } }
    $script:cuts += , @{ P = [single[]]@($n[0], $n[1], $n[2], $d); Box = [single[]]($lo + $hi) }
    if ($EndA) { $script:cuts += , @{ P = [single[]]@($dir[0], $dir[1], $dir[2], (- (VDot $dir $A))); Box = [single[]](Get-EndBox $A $m $n $T $C) } }
    if ($EndB) { $script:cuts += , @{ P = [single[]]@($dir[0], $dir[1], $dir[2], (- (VDot $dir $B))); Box = [single[]](Get-EndBox $B $m $n $T $C) } }
    $rules = @(New-PlaneRule $bone $pl)
    foreach ($e in $Extra) {   # extra region (given for the right side): planes <= 0, plus the thickness planes; cuts @{P; Box}
        $ep = @(); foreach ($q in $e.Planes) { $ep += , $(if ($sx -lt 0) { Mirror-Plane $q } else { $q }) }; $ep += , @($m[0], $m[1], $m[2], (-$mA - $T)); $ep += , @(-$m[0], -$m[1], -$m[2], ($mA - $T)); $rules += New-PlaneRule $bone $ep
        foreach ($c in $e.Cuts) { $bx = [single[]]$c.Box; if ($sx -lt 0) { $bx = [single[]]@(-$c.Box[3], $c.Box[1], $c.Box[2], -$c.Box[0], $c.Box[4], $c.Box[5]) }; $script:cuts += , @{ P = $(if ($sx -lt 0) { Mirror-Plane $c.P } else { [single[]]$c.P }); Box = $bx } } }
    "  bone $bone item ${item}: A $(($A|%{$_.ToString('F2')}) -join ',') B $(($B|%{$_.ToString('F2')}) -join ',') dir $(($dir|%{$_.ToString('F2')}) -join ',') n $(($n|%{$_.ToString('F2')}) -join ',')" | Write-Host
    $rules
}
# $Cfg: Ail = @{ A=@(x,z); B=@(x,z); T; C; Extra }, Elev = @{ A=@(x,z); B=@(x,z); Y (optional); T; C; EndB; Extra }, Rud = @{ A=@(y,z) bottom; B=@(y,z) top; T; C; EndB; Extra }
function Invoke-Ctrl($In, $Cfg, $Tag, $Out = '', $Sub = 0) {
    $o = 'C:\BSP\Battlestation Pacifics\MOD\ctrl_build'; $f = [Chunk]::Load($In); $script:cuts = @(); $rs = 0; $mm = [PlaneCtrl]::Skin($f, [ref]$rs); $sc0 = @($mm.Kids | ? Name -eq 'Subset')[$Sub]; [PlaneCtrl]::OnlyStream = ([Compact]::Parse($sc0)).Stream; "  skin stream $([PlaneCtrl]::OnlyStream)" | Write-Host; $rules = New-Object 'Collections.Generic.List[PlaneCtrl+Rule]'
    if ($Cfg.Ail) { $a = $Cfg.Ail; $ya = if ($a.YA -ne $null) { $a.YA } else { Get-MidY $f ($a.A[0] + 0.1 * ($a.B[0] - $a.A[0])) ($a.A[1] + 0.1 * ($a.B[1] - $a.A[1])) $Sub }; $yb = if ($a.YB -ne $null) { $a.YB } else { Get-MidY $f ($a.B[0] - 0.1 * ($a.B[0] - $a.A[0])) ($a.B[1] - 0.1 * ($a.B[1] - $a.A[1])) $Sub }
        foreach ($sd in 1, -1) { $bone = [PlaneCtrl]::Find($f, 'aileron', $sd); foreach ($r in (Add-Surface $f $bone (V3 $a.A[0] $ya $a.A[1]) (V3 $a.B[0] $yb $a.B[1]) (V3 0 1 0) $a.T $a.C $true $true $sd $a.Extra)) { $rules.Add($r) } } }
    if ($Cfg.Elev) { $e = $Cfg.Elev; $y = if ($e.Y -ne $null) { $e.Y } elseif ($e.YA -eq $null) { Get-MidY $f (($e.A[0] + $e.B[0]) / 2) (($e.A[1] + $e.B[1]) / 2 - 0.05) $Sub } else { 0 }; $ya = if ($e.YA -ne $null) { $e.YA } else { $y }; $yb = if ($e.YB -ne $null) { $e.YB } else { $y }; $endB = [bool]$e.EndB
        foreach ($sd in 1, -1) { $bone = [PlaneCtrl]::Find($f, 'elevator', $sd); foreach ($r in (Add-Surface $f $bone (V3 $e.A[0] $ya $e.A[1]) (V3 $e.B[0] $yb $e.B[1]) (V3 0 1 0) $e.T $e.C $true $endB $sd $e.Extra)) { $rules.Add($r) } } }
    if ($Cfg.Rud) { $r0 = $Cfg.Rud; $bone = [PlaneCtrl]::Find($f, 'rudder', 0); foreach ($r in (Add-Surface $f $bone (V3 0 $r0.A[0] $r0.A[1]) (V3 0 $r0.B[0] $r0.B[1]) (V3 1 0 0) $r0.T $r0.C $true ([bool]$r0.EndB) 1 $r0.Extra)) { $rules.Add($r) } }
    foreach ($c in $script:cuts) { [PlaneCtrl]::Cut($f, -1, $c.P, $c.Box) | Write-Host }
    [PlaneCtrl]::Apply($f, 'mem', $rules) | Write-Host
    $tmp = "$o\${Tag}_ctrl.mmod"; [PlaneCtrl]::Save($f, $tmp); $g = [Chunk]::Load($tmp); $b = [PlaneCtrl]::BBox($tmp, $Sub); $hs = [Math]::Max($b[3], -$b[0]) + 0.2
    [PlaneCtrl]::Render($g, $Sub, $null, 'top', [single[]]@(-$hs, (-$b[5] - 0.2), $hs, (-$b[2] + 0.2)), "$o\${Tag}_c_top.png", 800, 0)
    [PlaneCtrl]::Render($g, $Sub, $null, 'top', [single[]]@(-$hs, (-$b[5] - 0.2), $hs, (-$b[2] + 0.2)), "$o\${Tag}_c_top30.png", 800, 30)
    [PlaneCtrl]::Render($g, $Sub, $null, 'back', [single[]]@(-$hs, ($b[1] - 0.2), $hs, ($b[4] + 0.2)), "$o\${Tag}_c_back30.png", 1000, 30)
    $len = $b[5] - $b[2]; [PlaneCtrl]::Render($g, $Sub, $null, 'side', [single[]]@((-$b[2] - 0.3 * $len), ($b[1] - 0.1), (-$b[2] + 0.1), ($b[4] + 0.1)), "$o\${Tag}_c_side30.png", 800, 30)
    if ($Out) { Copy-Item $tmp $Out -Force; "written $Out" | Write-Host }
}
