# 2026-12-03 PLANEGUN_FX: plane gun muzzle effects by caliber.
# Before: every forward plane gun used Effects[32] (machinegun_shot_small, 7.7mm look) or [34] (machinegun_shot_20mm),
# so .50 cal, 13.2mm, 30mm, 37-40mm and 57-75mm cannons looked like rifle-caliber or 20mm guns.
# Groups (ContFireEfx of the arcade device table, GameMode 0):
#   light 7.7mm/.30        -> 32 (unchanged)
#   heavy MG .50 / 13.2mm  -> 719 MuzzlePlaneHMG      (small flash x1.4, brighter)
#   20mm                   -> 34 (unchanged)
#   30-40mm cannon         -> 720 MuzzlePlaneCannon   (20mm flash x1.45 + light world-space smoke puff)
#   57-75mm cannon         -> 721 MuzzlePlaneBigGun   (20mm flash x2.1, slower + heavier smoke)
# Usage: make_gunfx.ps1 [-Install]   (without -Install: builds the .pes into MOD\gunfx_build and prints the changes)
param([switch]$Install)
$ErrorActionPreference = 'Stop'
$GameDir = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'; $Build = 'C:\BSP\Battlestation Pacifics\MOD\gunfx_build'
$Enc = [Text.Encoding]::GetEncoding(28591); $Inv = [Globalization.CultureInfo]::InvariantCulture
[void](New-Item -ItemType Directory -Force $Build)

# scale the value column of a curve: "Param X <rand> Const v" | "Linear n t v ..." | "Hermite n (t v a b c d)..."
function Edit-Curve([string]$line, [double]$k) {
    if ($line -notmatch '^(\s*Param \S+ \S+ )(Const|Linear|Hermite) (.*)$') { return $line }
    $pre = $Matches[1]; $kind = $Matches[2]; $nums = $Matches[3].Trim() -split '\s+'
    if ($kind -eq 'Const') { $nums[0] = ([double]::Parse($nums[0], $Inv) * $k).ToString('F4', $Inv) }
    else { $n = [int]$nums[0]; $step = if ($kind -eq 'Linear') { 2 } else { 6 }
        for ($i = 0; $i -lt $n; $i++) { $j = 1 + $i * $step + 1; $nums[$j] = ([double]::Parse($nums[$j], $Inv) * $k).ToString('F4', $Inv) } }
    return "$pre$kind " + ($nums -join ' ') + ' ' }
function Set-Const([string]$line, [double]$v) { if ($line -match '^(\s*Param \S+ \S+ )Const ') { return "$($Matches[1])Const " + $v.ToString('F4', $Inv) }; return $line }

# flash: copy of a stock file, sizes x kSize, alpha x kAlpha (capped at 1), flash rate PerSec = rate (0 = keep)
function New-Flash([string]$src, [string]$dst, [double]$kSize, [double]$kAlpha, [double]$rate) {
    $out = foreach ($ln in [IO.File]::ReadAllLines("$GameDir\particles\$src", $Enc)) {
        if ($ln -match '^\s*Param (Size|Length|Width) ') { Edit-Curve $ln $kSize }
        elseif ($ln -match '^\s*Param MaxParticleSize ([\d.]+)') { $ln -replace '[\d.]+$', ([double]$Matches[1] * $kSize).ToString('F4', $Inv) }
        elseif ($ln -match '^\s*Param Alpha ') { Edit-Curve $ln $kAlpha }
        elseif ($rate -gt 0 -and $ln -match '^\s*Param ParticleEmission ') { Set-Const $ln $rate }
        elseif ($ln -match '^\s*Param Coords ') { $c = $ln.Trim() -split '\s+'; $c[5] = ([double]::Parse($c[5], $Inv) * $kSize).ToString('F4', $Inv); "`t" + ($c -join ' ') }
        else { $ln } }
    [IO.File]::WriteAllLines("$Build\$dst", [string[]]$out, $Enc) }

# smoke: world-space puffs left in the air behind the plane (plane_windsmoke.pes layout, gunshot_small "fust" look)
function New-Smoke([string]$dst, [double]$s0, [double]$s1, [double]$life, [double]$alpha, [double]$rate) {
    $map = @{
        'ParticleEmission' = "Param ParticleEmission 0.0000 Const $($rate.ToString('F4', $Inv))"
        'Lifetime' = $null
        'Size' = "Param Size 20.0000 Linear 2 0.0000 $($s0.ToString('F4', $Inv)) 100.0000 $($s1.ToString('F4', $Inv)) "
        'Texture' = 'Param Texture p_animsmoke_0000.tga'
        'AnimOnOff' = 'Param AnimOnOff 1'
        'AnimPlaySpeed' = 'Param AnimPlaySpeed 0.0000 Const 20.0000'
        'AnimRndStartFrame' = 'Param AnimRndStartFrame 1'
        'AnimLoop' = 'Param AnimLoop 1'
        'Alpha' = "Param Alpha 0.0000 Hermite 3 0.0000 0.0000 0.0000 0.0000 1.0000 0.0000 20.0000 $($alpha.ToString('F4', $Inv)) -1.0000 0.0000 1.0000 0.0000 100.0000 0.0000 -1.0000 0.0000 0.0000 0.0000 "
        'Color_R' = 'Param Color_R 0.0000 Const 0.6500'; 'Color_G' = 'Param Color_G 0.0000 Const 0.6400'; 'Color_B' = 'Param Color_B 0.0000 Const 0.6200'
        'MaxParticles' = 'Param MaxParticles 0.0000 Const 40.0000'
        'MaxParticleSize' = "Param MaxParticleSize $(($s1 * 1.2).ToString('F4', $Inv))"
        'MaxAngle' = 'Param MaxAngle 0.0000 Const 10.0000'; 'InnerDistance' = 'Param InnerDistance 0.0000 Const 0.0000'; 'OuterDistance' = 'Param OuterDistance 0.0000 Const 0.2000'
        'LODInnerDistance' = 'Param LODInnerDistance 0.0000 Const 700.0000'; 'LODOuterDistance' = 'Param LODOuterDistance 0.0000 Const 1200.0000'
        'InheritedSpeed' = 'Param InheritedSpeed 0.0000 Const 0.1500' }
    $inParticle = $false
    $out = foreach ($ln in [IO.File]::ReadAllLines("$GameDir\particles\plane_windsmoke.pes", $Enc)) {
        if ($ln -match '^\s*Particle ') { $inParticle = $true }
        if ($ln -match '^(\s*)Param (\S+)') { $ind = $Matches[1]; $key = $Matches[2]
            if ($key -eq 'Lifetime') { if ($inParticle) { "$($ind)Param Lifetime 0.0000 Const $($life.ToString('F4', $Inv))" } else { "$($ind)Param Lifetime 0.0000 Const 0.1000" }; continue }
            if ($map.ContainsKey($key)) { "$ind$($map[$key])"; continue } }
        $ln }
    [IO.File]::WriteAllLines("$Build\$dst", [string[]]$out, $Enc) }

New-Flash 'machinegun_shot_small.pes' 'machinegun_shot_hmg.pes' 1.4 1.25 0
New-Flash 'machinegun_shot_20mm.pes' 'machinegun_shot_30mm.pes' 1.45 1.2 4
New-Flash 'machinegun_shot_20mm.pes' 'machinegun_shot_57mm.pes' 2.1 1.3 2.2
New-Smoke 'plane_gun_smoke.pes' 0.5 3.0 0.9 0.32 14
New-Smoke 'plane_gun_smoke_big.pes' 0.9 5.5 1.4 0.45 6
Get-ChildItem $Build -Filter *.pes | ForEach-Object { '{0} {1} bytes' -f $_.Name, $_.Length }

# effects 719-721
$fx = @'

Effects[719] = -- plane heavy MG muzzle (.50 cal, 13.2mm), 2026-12-03 PLANEGUN_FX
{
	[1] = { ["Autostart"] = true, ["Particle"] = "machinegun_shot_hmg.pes", ["Type"] = "Particle", },
	["Name"] = "MuzzlePlaneHMG",
	["Type"] = "Particle",
}

Effects[720] = -- plane cannon muzzle (30-40mm): flash + light smoke, 2026-12-03 PLANEGUN_FX
{
	[1] = { ["Autostart"] = true, ["Particle"] = "machinegun_shot_30mm.pes", ["Type"] = "Particle", },
	[2] = { ["Autostart"] = true, ["Particle"] = "plane_gun_smoke.pes", ["Type"] = "Particle", },
	["Name"] = "MuzzlePlaneCannon",
	["Type"] = "Particle",
}

Effects[721] = -- plane big gun muzzle (57-75mm): big slow flash + heavy smoke, 2026-12-03 PLANEGUN_FX
{
	[1] = { ["Autostart"] = true, ["Particle"] = "machinegun_shot_57mm.pes", ["Type"] = "Particle", },
	[2] = { ["Autostart"] = true, ["Particle"] = "plane_gun_smoke_big.pes", ["Type"] = "Particle", },
	["Name"] = "MuzzlePlaneBigGun",
	["Type"] = "Particle",
}
'@
$EfxFile = "$GameDir\scripts\datatables\autoload\effects.lua"; $EfxText = [IO.File]::ReadAllText($EfxFile, $Enc)
if ($EfxText -match '(?m)^Effects\[(719|720|721)\]') { throw "Effects[$($Matches[1])] already exists" }

# device ContFireEfx by caliber (arcade table)
$Groups = @{ 719 = @(94, 95, 97, 100, 782); 720 = @(103, 524, 2012, 2013, 2038, 2045); 721 = @(2027, 2028, 2037) }
$DevFile = "$GameDir\scripts\datatables\classtables\arcade\deviceclasses.lua"; $Dev = [IO.File]::ReadAllLines($DevFile, $Enc); $DevOut = [string[]]$Dev.Clone()
$Starts = @{}; for ($i = 0; $i -lt $Dev.Count; $i++) { if ($Dev[$i] -match '^ArcadeTable\[(\d+)\]') { $Starts[[int]$Matches[1]] = $i } }
$Changed = 0
foreach ($fxId in $Groups.Keys) { foreach ($id in $Groups[$fxId]) {
    if (-not $Starts.ContainsKey($id)) { throw "device $id not found" }
    $i = $Starts[$id] + 1; $hit = 0
    while ($i -lt $Dev.Count -and $Dev[$i] -notmatch '^ArcadeTable\[') {
        if ($Dev[$i] -match '^(\s*)\["ContFireEfx"\] = (\d+),') { "device {0}: ContFireEfx {1} -> {2}" -f $id, $Matches[2], $fxId; $DevOut[$i] = "$($Matches[1])[""ContFireEfx""] = $fxId,"; $hit++; $Changed++ }
        $i++ }
    if ($hit -eq 0) { throw "device $id has no ContFireEfx" } } }
"$Changed ContFireEfx lines changed"

if ($Install) {
    if (Get-Process | Where-Object { $_.Name -match 'battlestation' }) { throw 'game running' }
    Add-Type -TypeDefinition ([IO.File]::ReadAllText("$GameDir\_ultra_tools\scripts\LuaCheck.cs")) -Language CSharp -ErrorAction SilentlyContinue
    $NewEfx = $EfxText.TrimEnd() + "`r`n" + ($fx -replace "`r?`n", "`r`n") + "`r`n"; $NewDev = ($DevOut -join "`r`n") + "`r`n"
    foreach ($t in @($NewEfx, $NewDev)) { $er = [LuaCheck]::Check($t); if ($er) { throw "LuaCheck: $er" } }
    $bk = "$GameDir\_ultra_tools\backup\pre_PLANEGUN_FX_20261203"; [void](New-Item -ItemType Directory -Force $bk)
    if (-not (Test-Path "$bk\effects.lua")) { Copy-Item $EfxFile "$bk\effects.lua" }
    if (-not (Test-Path "$bk\deviceclasses_arcade.lua")) { Copy-Item $DevFile "$bk\deviceclasses_arcade.lua" }
    $added = "$GameDir\_ultra_tools\backup\pre_PLANEGUN_FX_20261203\added_files.txt"; $list = @()
    foreach ($p in Get-ChildItem $Build -Filter *.pes) { $dst = "$GameDir\particles\$($p.Name)"; if (Test-Path $dst) { throw "$dst exists" }; Copy-Item $p.FullName $dst; $list += "particles\$($p.Name)" }
    [IO.File]::WriteAllLines($added, [string[]]$list)
    [IO.File]::WriteAllText($EfxFile, $NewEfx, $Enc); [IO.File]::WriteAllText($DevFile, $NewDev, $Enc)
    "installed: effects.lua MD5 $((Get-FileHash $EfxFile -Algorithm MD5).Hash), deviceclasses MD5 $((Get-FileHash $DevFile -Algorithm MD5).Hash)"
}
