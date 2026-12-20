# pictures with a grid for measuring hinge lines. top: u = x, v = -z ; side: u = -z, v = y
param([string]$In, [string]$Tag, [int]$Sub = 0)
$s = $PSScriptRoot; $ExtraCs = @("$s\PlaneCtrl.cs"); . "$s\plane_ld.ps1"; $o = 'C:\BSP\Battlestation Pacifics\MOD\ctrl_build'
$b = [PlaneCtrl]::BBox($In, $Sub); "bbox " + (($b | % { $_.ToString('F2') }) -join ', ')
$hs = [Math]::Max($b[3], -$b[0]); $len = $b[5] - $b[2]; $tail = $b[2]
[PlaneCtrl]::Grid = 0; [PlaneCtrl]::Render($In, $Sub, $null, 'top', [single[]]@((-$hs - 0.2), (-$b[5] - 0.2), ($hs + 0.2), (-$b[2] + 0.2)), "$o\${Tag}_v_top.png", 800, 0)
$gw = if ($hs -gt 10) { 0.2 } else { 0.1 }; [PlaneCtrl]::Grid = $gw
[PlaneCtrl]::Render($In, $Sub, $null, 'top', [single[]]@(($hs * 0.25), (-0.12 * $len), ($hs + 0.1), (0.12 * $len)), "$o\${Tag}_v_wing.png", 1400, 0)
$tw = [Math]::Min($hs, 0.22 * $len + 0.5); [PlaneCtrl]::Render($In, $Sub, $null, 'top', [single[]]@(-0.2, (-$tail - 0.2 * $len), ($tw + 0.1), (-$tail + 0.1)), "$o\${Tag}_v_tailtop.png", 1200, 0)
[PlaneCtrl]::Render($In, $Sub, $null, 'side', [single[]]@((-$tail - 0.22 * $len), ($b[4] - 0.25 * $len), (-$tail + 0.1), ($b[4] + 0.1)), "$o\${Tag}_v_tailside.png", 1000, 0)
[PlaneCtrl]::Grid = 0
