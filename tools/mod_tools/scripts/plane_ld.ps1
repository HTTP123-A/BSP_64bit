# Loader for PlaneCtrl/Damage/Convex/CtrlAudit tools. Usage: $ExtraCs = @("$PSScriptRoot\PlaneCtrl.cs", "$PSScriptRoot\Damage.cs"); . .\plane_ld.ps1
# tools + scratch Render.cs in one assembly
Add-Type -AssemblyName System.Drawing
$toolDir = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\_ultra_tools\tools_mmod'
$scr = $PSScriptRoot
$srcAll = Get-Content "$toolDir\Geo.cs" -Raw
foreach ($f in 'Mmod.cs', 'Glb.cs', 'Smooth.cs', 'Build.cs', 'Burke.cs', 'Guns.cs', 'Missile.cs', 'Tex.cs', 'Steel.cs', 'Typhoon.cs', 'Compact.cs', 'Lod.cs', 'Prev.cs', 'Plane.cs', 'PlaneTex.cs', 'EmilyTex.cs', 'LcvpTex.cs', 'ShipNew.cs', 'ShipTex.cs', 'SubNew.cs', 'PlaneNew.cs', 'WaterClip.cs', 'Look.cs', 'ModernTex.cs', 'SubDoors.cs', 'Kongo.cs', 'Convex.cs') { $srcAll += "`n" + ((Get-Content "$toolDir\$f" -Raw) -replace '(?m)^using [^;(]+;\s*$', '') }
foreach ($f in $ExtraCs) { $srcAll += "`n" + ((Get-Content $f -Raw) -replace 'using [A-Za-z0-9.]+;\s*', '') }
if ($srcAll -notmatch 'using System\.Drawing\.Drawing2D;') { $srcAll = "using System.Drawing.Drawing2D;`n" + $srcAll }
Add-Type -TypeDefinition $srcAll -Language CSharp -ReferencedAssemblies System.Drawing, System.Web.Extensions, System.Core
$L1 = [Text.Encoding]::GetEncoding(28591)
function Get-Lod0($m) { $subs = @($m.Kids | ? { $_.Name -eq 'Subset' }); $b0 = $null; $n = 0
    for ($s = 0; $s -lt $subs.Count; $s++) { $g = [Plane]::Dump($m, $s); $b = $g.BBox(); if ($s -eq 0) { $b0 = $b } elseif ([Math]::Abs($b[0] - $b0[0]) + [Math]::Abs($b[2] - $b0[2]) + [Math]::Abs($b[5] - $b0[5]) + [Math]::Abs($b[4] - $b0[4]) -lt 0.6) { break }; $n++ }
    $n }
function Get-MoveItems($c) { $RS = $c.Kid('Resource').Kids; $it = $c.Kid('Hierarchy').Kids; $out = @()
    for ($k = 0; $k -lt $it.Count; $k++) { $x = $it[$k]; $nt = $null; $mi = -1; foreach ($r in $x.Kids | ? { $_.Name -eq 'Resource' }) { $ri = [BitConverter]::ToInt32($r.Raw, 0); $rc = $RS[$ri]; if ($rc.Name -eq 'Note') { $nt = $L1.GetString($rc.Raw, 4, $rc.Raw.Length - 4) } elseif ($rc.Name -eq 'Mesh') { $mi = $ri } }
        if ($nt -match '^(csavar_\d|rudder(_\d)?)$') { $f = New-Object float[] 16; [Buffer]::BlockCopy($x.Kid('Matrix').Raw, 0, $f, 0, 64); $out += [pscustomobject]@{ Item = $k; Note = $nt; Mesh = $mi; X = $f[12]; Y = $f[13]; Z = $f[14] } } }
    $out }
