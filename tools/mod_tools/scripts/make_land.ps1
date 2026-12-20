# 2026-12-03 LAND: new ground vehicles from the models the user downloaded (D:\GAMES\BSP\Ultra_Mod_sources\Land_Model), stock hierarchy / hit mesh /
# damage points kept; only the visible meshes, their LODs and the textures change.
#   jap_tank  <- Type 97 Chi-Ha (snrnsrk5, CC BY 4.0)            3,969 tris; atlas 1024: hull crop + track strip (track repeats 5x)
#   jap_jeep  <- Kurogane Type 95 (cutlassdigital, CC BY 4.0)   12,060 -> ~5k tris; atlas 1024: body + flat colour cells; stock driver dropped (closed cab)
#   us_tank   <- M4 Sherman low poly (idk63230, CC BY 4.0)       11,127 -> ~6k tris; no textures in the source: painted atlas 512 (olive drab + grime)
# Each mesh gets 3 LODs (LODPhases written here); us_tank's separate "lod 4" item gets the smallest LOD.
# Needs the tool assembly (ld.ps1 / load.ps1 with Typhoon.cs for Qem). Usage: make_land.ps1 [-Install]
param([switch]$Install)
$ErrorActionPreference = 'Stop'
$Game = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'; $Src = 'D:\GAMES\BSP\Ultra_Mod_sources\Land_Model'; $Out = 'C:\BSP\Battlestation Pacifics\MOD\land_build'
[void](New-Item -ItemType Directory -Force $Out); [Build]::Ls = $null
$L1 = [Text.Encoding]::GetEncoding(28591)

function Get-Flat($g) { $o = New-Object Geo; for ($t = 0; $t -lt $g.Tris; $t++) { for ($k = 0; $k -lt 3; $k++) { $v = $g.I[3 * $t + $k]; for ($d = 0; $d -lt 3; $d++) { $o.P.Add($g.P[3 * $v + $d]); $o.N.Add($g.N[3 * $v + $d]) }; $o.T.Add($g.T[2 * $v]); $o.T.Add($g.T[2 * $v + 1]); $o.I.Add($o.Verts - 1) } }; $o }
# uv (u0..u1, v0..v1) -> pixel rect (x, y, w, h) of a W x H atlas
function Set-UvRect($g, $u0, $u1, $v0, $v1, $x, $y, $rw, $rh, $AW, $AH) { for ($i = 0; $i -lt $g.Verts; $i++) { $g.T[2 * $i] = [single](($x + ($g.T[2 * $i] - $u0) / ($u1 - $u0) * $rw) / $AW); $g.T[2 * $i + 1] = [single](($y + ($g.T[2 * $i + 1] - $v0) / ($v1 - $v0) * $rh) / $AH) } }
function Set-UvPoint($g, $px, $py, $AW, $AH) { for ($i = 0; $i -lt $g.Verts; $i++) { $g.T[2 * $i] = [single]($px / $AW); $g.T[2 * $i + 1] = [single]($py / $AH) } }
# game axes: nose +Z, up +Y; rot180 turns a model whose nose is -Z; scale s; sits on y = 0, centred in x / z
function Set-Pose($g, [double]$s, [bool]$rot180) { $b = $g.BBox(); $cx = ($b[0] + $b[3]) / 2; $cz = ($b[2] + $b[5]) / 2; $y0 = $b[1]
    # glTF is right-handed, the game left-handed (nose +Z, left -X): mirror X and flip the winding (rot180 = also turn about Y)
    $sx = if ($rot180) { 1 } else { -1 }; $sz = if ($rot180) { -1 } else { 1 }
    for ($i = 0; $i -lt $g.Verts; $i++) { $g.P[3 * $i] = [single]($sx * ($g.P[3 * $i] - $cx) * $s); $g.P[3 * $i + 1] = [single](($g.P[3 * $i + 1] - $y0) * $s); $g.P[3 * $i + 2] = [single]($sz * ($g.P[3 * $i + 2] - $cz) * $s); $g.N[3 * $i] = [single]($sx * $g.N[3 * $i]); $g.N[3 * $i + 2] = [single]($sz * $g.N[3 * $i + 2]) }
    for ($t = 0; $t -lt $g.I.Count; $t += 3) { $a = $g.I[$t + 1]; $g.I[$t + 1] = $g.I[$t + 2]; $g.I[$t + 2] = $a } }
function Get-Lod($g, [int]$n) { if ($g.Tris -le $n) { return $g }; [Qem]::Reduce($g, $n, [double]::MaxValue) }
# replace mesh resource `res` with the given LOD geometries (one subset each), texture `tex`, phases = end of each LOD
function Set-LodMesh($c, [int]$res, $lods, [string]$tex, [single[]]$ends) {
    $m = $c.Kid('Resource').Kids[$res]; $tplRaw = (@($m.Kids | ? { $_.Name -eq 'Subset' })[0]).Raw
    $li = -1; for ($k = 0; $k -lt $m.Kids.Count; $k++) { if ($m.Kids[$k].Name -eq 'LODPhases') { $li = $k } }; if ($li -lt 0) { throw "mesh $res has no LODPhases" }
    for ($k = $m.Kids.Count - 1; $k -ge 0; $k--) { if ($m.Kids[$k].Name -eq 'LODPhases' -or $m.Kids[$k].Name -eq 'CompressedVertexFormatData') { $m.Kids.RemoveAt($k) } }
    @($m.Kids | ? { $_.Name -eq 'Subset' })[0].Raw = $tplRaw
    $big = New-Object Geo; $subs = New-Object 'Collections.Generic.List[Collections.Generic.List[int]]'; $tx = New-Object 'Collections.Generic.List[string[]]'
    foreach ($g in $lods) { $st = $big.I.Count; $big.Append($g); $subs.Add($big.I.GetRange($st, $big.I.Count - $st)); $tx.Add([string[]]@($tex)) }
    [Build]::SetMeshMulti($m, $big, $subs, $tx)
    # ship.mvfm (64 B) -> airplane.mvfm (56 B, no 2nd UV set) so Compact packs it -> pssn4nubn4ussn2 like the stock vehicles (textured.mshd)
    $vk = $m.Kid('VertexStream'); $vr = $vk.Raw; $nv = [BitConverter]::ToInt32($vr, 0); $ol = [BitConverter]::ToInt32($vr, 4); if (($vr.Length - 8 - $ol) -ne 64 * $nv) { throw 'expected ship.mvfm 64 B' }; $nm = $L1.GetBytes('airplane.mvfm'); $nr = New-Object byte[] (8 + $nm.Length + 56 * $nv); [Array]::Copy($vr, 0, $nr, 0, 4); [Array]::Copy([BitConverter]::GetBytes($nm.Length), 0, $nr, 4, 4); [Array]::Copy($nm, 0, $nr, 8, $nm.Length); for ($i = 0; $i -lt $nv; $i++) { $s0 = 8 + $ol + 64 * $i; $d0 = 8 + $nm.Length + 56 * $i; [Array]::Copy($vr, $s0, $nr, $d0, 32); [Array]::Copy($vr, $s0 + 40, $nr, $d0 + 32, 24) }; $vk.Raw = $nr
    $ms = New-Object IO.MemoryStream; $w = New-Object IO.BinaryWriter $ms; $w.Write([uint32]$lods.Count); $prev = [single]0
    for ($k = 0; $k -lt $lods.Count; $k++) { $w.Write([single]$prev); $w.Write([single]$ends[$k]); $w.Write([uint32]$k); $w.Write([uint32]$k); $prev = $ends[$k] }; $w.Flush()
    $lp = New-Object Chunk; $lp.Name = 'LODPhases'; $lp.Raw = $ms.ToArray(); $at = [Math]::Min($li, $m.Kids.Count); $m.Kids.Insert($at, $lp)
    $cs = New-Object Compact+Stats; if (-not [Compact]::Mesh($m, $cs, $true)) { throw "pack: $($cs.Why)" }
    $vs = $m.Kid('VertexStream').Raw; $nl = [BitConverter]::ToInt32($vs, 4); "  mesh $res -> $(($lods | % { $_.Tris }) -join ' / ') tris, format $($L1.GetString($vs, 8, $nl))" }
function Save-Png($bmp, $path) { $bmp.Save($path, [Drawing.Imaging.ImageFormat]::Png) }
function Get-GlbImages($glb, $dir) { [void][Glb]::Images($glb, $dir); $dir }
function Get-Info($g) { $b = $g.BBox(); '{0} tris, {1:F2} x {2:F2} x {3:F2} m' -f $g.Tris, ($b[3] - $b[0]), ($b[4] - $b[1]), ($b[5] - $b[2]) }

$built = @()
# ---------------- Chi-Ha -> jap_tank
$o = "$Out\chiha"; [void](New-Item -ItemType Directory -Force $o); $glb = "$Src\Type 97 Chi-Ha\type_97_chi-ha.glb"; [void](Get-GlbImages $glb "$o\img")
$W = 1024; $H = 1024; $hullH = 819
$atl = New-Object Drawing.Bitmap $W, $H; $q = [Drawing.Graphics]::FromImage($atl); $q.InterpolationMode = 'HighQualityBicubic'; $q.PixelOffsetMode = 'HighQuality'
$im = [Drawing.Image]::FromFile("$o\img\img0.png"); $q.DrawImage($im, (New-Object Drawing.Rectangle 0, 0, $W, $hullH), 0, 2048, 2560, 2048, 'Pixel'); $im.Dispose()
$tr = [Drawing.Image]::FromFile("$o\img\img2.png"); $tw = $W / 5.0; for ($r = 0; $r -lt 5; $r++) { $x0 = [int][Math]::Round($r * $tw); $x1 = [int][Math]::Round(($r + 1) * $tw); $q.DrawImage($tr, (New-Object Drawing.Rectangle $x0, $hullH, ($x1 - $x0), ($H - $hullH)), 0, 0, 1024, 141, [Drawing.GraphicsUnit]::Pixel) }; $tr.Dispose(); $q.Dispose()
Save-Png $atl "$o\jap_tank_ultra.png"; $atl.Dispose(); [Build]::Dds("$o\jap_tank_ultra.png", "$o\jap_tank_ultra.dds", 1024, $false)
$body = New-Object Geo
foreach ($p in [Glb]::Load($glb)) { $g = $p.G; if ($p.Material -eq 1) { Set-UvRect $g 0 5 0 0.551 0 $hullH $W ($H - $hullH) $W $H } else { Set-UvRect $g 0 0.625 0.5 1.0 0 0 $W $hullH $W $H }; $body.Append($g) }
Set-Pose $body 1.0 $true; "Chi-Ha $(Get-Info $body)"
$c = [Chunk]::Load("$Game\models\vehicles\jap_tank.mmod")
Set-LodMesh $c 0 @($body, (Get-Lod $body 1100), (Get-Lod $body 300)) 'jap_tank_ultra.tga' ([single[]]@(0.9, 0.96, 0.995))
[IO.File]::WriteAllBytes("$o\jap_tank.mmod", $c.ToBytes()); $built += , @("$o\jap_tank.mmod", 'models\vehicles\jap_tank.mmod'); $built += , @("$o\jap_tank_ultra.dds", 'models\textures\jap_tank_ultra.dds')

# ---------------- Kurogane -> jap_jeep
$o = "$Out\kurogane"; [void](New-Item -ItemType Directory -Force $o); $glb = "$Src\Kurogane Type 95\kurogane_type_95.glb"; [void](Get-GlbImages $glb "$o\img")
$W = 1024; $H = 1024; $mainH = 960
$atl = New-Object Drawing.Bitmap $W, $H; $q = [Drawing.Graphics]::FromImage($atl); $q.InterpolationMode = 'HighQualityBicubic'; $q.PixelOffsetMode = 'HighQuality'; $q.Clear([Drawing.Color]::FromArgb(40, 40, 40))
$im = [Drawing.Image]::FromFile("$o\img\img0.png"); $q.DrawImage($im, (New-Object Drawing.Rectangle 0, 0, $W, $mainH), 0, 0, $im.Width, $im.Height, 'Pixel'); $im.Dispose()
$cols = @{ 1 = @(150, 170, 190); 2 = @(205, 190, 120); 3 = @(22, 22, 22); 4 = @(75, 75, 72) }   # glass, lamp, tyre, wheel (sRGB of the glTF factors, glass greyed)
foreach ($k in $cols.Keys) { $cc = $cols[$k]; $br = New-Object Drawing.SolidBrush ([Drawing.Color]::FromArgb($cc[0], $cc[1], $cc[2])); $q.FillRectangle($br, 64 * $k, $mainH, 64, $H - $mainH); $br.Dispose() }; $q.Dispose()
Save-Png $atl "$o\jap_jeep_ultra.png"; $atl.Dispose(); [Build]::Dds("$o\jap_jeep_ultra.png", "$o\jap_jeep_ultra.dds", 1024, $false)
$parts = @(); $cell = @{ 1 = 1; 2 = 2; 3 = 3; 5 = 3; 7 = 3; 9 = 3; 4 = 4; 6 = 4; 8 = 4; 10 = 4 }
foreach ($p in [Glb]::Load($glb)) { $g = $p.G; if ($p.Material -eq 0) { Set-UvRect $g 0 1 0 1 0 0 $W $mainH $W $H; $g = Get-Lod $g 3600 } else { Set-UvPoint $g (64 * $cell[[int]$p.Material] + 32) ($mainH + 32) $W $H; $g = Get-Lod $g 160 }; $parts += , $g }
$body = New-Object Geo; foreach ($g in $parts) { $body.Append($g) }; Set-Pose $body 1.95 $false; "Kurogane $(Get-Info $body)"
$c = [Chunk]::Load("$Game\models\vehicles\jap_jeep.mmod")
Set-LodMesh $c 0 @($body, (Get-Lod $body 1000), (Get-Lod $body 260)) 'jap_jeep_ultra.tga' ([single[]]@(0.9, 0.97, 0.997))
[IO.File]::WriteAllBytes("$o\jap_jeep.mmod", $c.ToBytes()); $built += , @("$o\jap_jeep.mmod", 'models\vehicles\jap_jeep.mmod'); $built += , @("$o\jap_jeep_ultra.dds", 'models\textures\jap_jeep_ultra.dds')

# ---------------- Sherman -> us_tank (painted atlas: 4 cells of 256 px, planar projection per triangle inside its cell)
$o = "$Out\sherman"; [void](New-Item -ItemType Directory -Force $o); $glb = "$Src\M4 sherman\m4_sherman_tank_low_poly.glb"
$W = 512; $H = 512; $rnd = New-Object Random 7
$base = @(@(84, 88, 48), @(66, 68, 40), @(44, 44, 42), @(38, 36, 32))   # olive drab, dark olive, gun metal, tracks / running gear
$atl = New-Object Drawing.Bitmap $W, $H
$noise = New-Object 'double[,]' 64, 64; for ($y = 0; $y -lt 64; $y++) { for ($x = 0; $x -lt 64; $x++) { $noise[$x, $y] = $rnd.NextDouble() } }
for ($y = 0; $y -lt $H; $y++) { for ($x = 0; $x -lt $W; $x++) { $ci = [int]([Math]::Floor($x / 256) + 2 * [Math]::Floor($y / 256)); $b0 = $base[$ci]
        $fx = ($x % 256) / 8.0; $fy = ($y % 256) / 8.0; $ix = [int][Math]::Floor($fx); $iy = [int][Math]::Floor($fy); $ax = $fx - $ix; $ay = $fy - $iy
        $n1 = $noise[($ix % 64), ($iy % 64)] * (1 - $ax) + $noise[(($ix + 1) % 64), ($iy % 64)] * $ax; $n2 = $noise[($ix % 64), (($iy + 1) % 64)] * (1 - $ax) + $noise[(($ix + 1) % 64), (($iy + 1) % 64)] * $ax
        $n = $n1 * (1 - $ay) + $n2 * $ay; $fine = $rnd.NextDouble(); $grime = [Math]::Max(0, (($y % 256) / 256.0) - 0.55) * 0.5   # darker toward the bottom of each cell (lower hull)
        $f = 0.86 + 0.22 * $n + 0.06 * $fine - $grime
        $atl.SetPixel($x, $y, [Drawing.Color]::FromArgb([int][Math]::Min(255, $b0[0] * $f), [int][Math]::Min(255, $b0[1] * $f), [int][Math]::Min(255, $b0[2] * $f))) } }
Save-Png $atl "$o\us_tank_ultra.png"; $atl.Dispose(); [Build]::Dds("$o\us_tank_ultra.png", "$o\us_tank_ultra.dds", 512, $false)
$matCell = @{ 0 = 0; 1 = 1; 2 = 2; 3 = 2; 4 = 3 }
$parts = @(); $all = New-Object Geo; foreach ($p in [Glb]::Load($glb)) { $parts += , @($p.G, $matCell[[int]$p.Material]); $all.Append($p.G) }
$bb0 = $all.BBox(); $cx0 = ($bb0[0] + $bb0[3]) / 2; $cz0 = ($bb0[2] + $bb0[5]) / 2; $y00 = $bb0[1]
function Get-ShermanLod([double]$ratio) {
    $o = New-Object Geo
    foreach ($pp in $parts) { $g = $pp[0]; $n = [int][Math]::Max(8, $g.Tris * $ratio); if ($g.Tris -gt $n) { try { $g = [Qem]::Reduce($g, $n, [double]::MaxValue) } catch { } }
        $g = Get-Flat $g; for ($i = 0; $i -lt $g.Verts; $i++) { $g.P[3 * $i] = [single](-($g.P[3 * $i] - $cx0)); $g.N[3 * $i] = [single](-$g.N[3 * $i]); $g.P[3 * $i + 1] = [single]($g.P[3 * $i + 1] - $y00); $g.P[3 * $i + 2] = [single]($g.P[3 * $i + 2] - $cz0) }
        $ci = $pp[1]; $cx = 256 * ($ci % 2); $cy = 256 * [Math]::Floor($ci / 2); $span = 6.4; $bx0 = -3.2; $by0 = -0.1
        for ($t = 0; $t -lt $g.Tris; $t++) { $i0 = 3 * $t; $i1 = 3 * $t + 1; $i2 = 3 * $t + 2
            $ux = $g.P[3 * $i1] - $g.P[3 * $i0]; $uy = $g.P[3 * $i1 + 1] - $g.P[3 * $i0 + 1]; $uz = $g.P[3 * $i1 + 2] - $g.P[3 * $i0 + 2]; $vx = $g.P[3 * $i2] - $g.P[3 * $i0]; $vy = $g.P[3 * $i2 + 1] - $g.P[3 * $i0 + 1]; $vz = $g.P[3 * $i2 + 2] - $g.P[3 * $i0 + 2]
            $nx = [Math]::Abs($uy * $vz - $uz * $vy); $ny = [Math]::Abs($uz * $vx - $ux * $vz); $nz = [Math]::Abs($ux * $vy - $uy * $vx)
            foreach ($v in $i0, $i1, $i2) { $px = $g.P[3 * $v]; $py = $g.P[3 * $v + 1]; $pz = $g.P[3 * $v + 2]
                if ($ny -ge $nx -and $ny -ge $nz) { $a = $pz; $bq = $px + 3.2 } elseif ($nx -ge $nz) { $a = $pz; $bq = 6.3 - $py } else { $a = $px; $bq = 6.3 - $py }
                $g.T[2 * $v] = [single](($cx + 4 + ($a - $bx0) / $span * 248) / $W); $g.T[2 * $v + 1] = [single](($cy + 4 + [Math]::Max(0, [Math]::Min($span, $bq)) / $span * 248) / $H) } }
        for ($q2 = 0; $q2 -lt $g.I.Count; $q2 += 3) { $a = $g.I[$q2 + 1]; $g.I[$q2 + 1] = $g.I[$q2 + 2]; $g.I[$q2 + 2] = $a }   # winding (mirrored X)
        $o.Append($g) }
    $o }
$body = Get-ShermanLod 0.55; "Sherman $(Get-Info $body)"
$mid = Get-ShermanLod 0.11; $lo = Get-ShermanLod 0.03
$c = [Chunk]::Load("$Game\models\vehicles\us_tank.mmod")
Set-LodMesh $c 0 @($body, $mid, $lo) 'us_tank_ultra.tga' ([single[]]@(0.9, 0.96, 1.0))
Set-LodMesh $c 2 @($lo) 'us_tank_ultra.tga' ([single[]]@(1.0))
[IO.File]::WriteAllBytes("$o\us_tank.mmod", $c.ToBytes()); $built += , @("$o\us_tank.mmod", 'models\vehicles\us_tank.mmod'); $built += , @("$o\us_tank_ultra.dds", 'models\textures\us_tank_ultra.dds')

foreach ($b in $built) { if ($b[0] -like '*.mmod') { "built $($b[0]) ($([Math]::Round((Get-Item $b[0]).Length / 1KB)) KB), round trip $([Chunk]::RoundTrip($b[0]))" } }
if ($Install) {
    if (Get-Process | ? { $_.ProcessName -match 'battlestation' }) { throw 'game running' }
    $bk = "$Game\_ultra_tools\backup\pre_LAND_20261203"
    foreach ($b in $built) { $dst = "$Game\$($b[1])"; if (Test-Path $dst) { $k = "$bk\$($b[1])"; [void](New-Item -ItemType Directory -Force (Split-Path $k)); if (-not (Test-Path $k)) { Copy-Item $dst $k } } else { Add-Content "$bk\added_files.txt" $b[1] }
        Copy-Item $b[0] $dst -Force; "$($b[1]) installed, MD5 $((Get-FileHash $dst -Algorithm MD5).Hash)" } }
