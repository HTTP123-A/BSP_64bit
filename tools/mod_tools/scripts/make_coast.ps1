# 2026-12-03 COAST_TEX: sand and rock tiles of the terrain base atlas from Poly Haven CC0 photos (see tools_mmod\CoastTex.cs).
# Usage: . <scratch>\ld.ps1 first is NOT needed; this script loads ld.ps1 from -Loader (the scratch loader that compiles tools_mmod).
# make_coast.ps1 -Loader <path to ld.ps1> [-SandContrast 1.0] [-RockContrast 1.0] [-RockBump 1.0] [-Install]
param([Parameter(Mandatory)][string]$Loader, [double]$SandContrast = 0.85, [double]$RockContrast = 1.0, [double]$RockBump = 1.0, [double]$SandSat = 0.35, [double]$RockSat = 0.25, [switch]$Install)
$ErrorActionPreference = 'Stop'
$GameDir = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific'; $T = "$GameDir\_ultra_tools\tools_mmod"
$Src = 'C:\BSP\Battlestation Pacifics\Models\PolyHaven_coast'; $Out = 'C:\BSP\Battlestation Pacifics\MOD\coast_build'; [void](New-Item -ItemType Directory -Force $Out)
$bk = "$GameDir\_ultra_tools\backup\pre_COAST_TEX_20261203"
# always build from the original atlases (backup once installed)
$ColIn = if (Test-Path "$bk\terrain_alap_atlas.dds") { "$bk\terrain_alap_atlas.dds" } else { "$GameDir\effects\terrain_alap_atlas.dds" }
$NrIn = if (Test-Path "$bk\terrain_alap_nr_atlas.dds") { "$bk\terrain_alap_nr_atlas.dds" } else { "$GameDir\effects\terrain_alap_nr_atlas.dds" }
Add-Type -Path "$T\Vfx.cs", "$T\DdsDec.cs", "$T\CoastTex.cs" -ReferencedAssemblies System.Drawing; $ExtraCs = @(); . $Loader
$w = 0; $h = 0; $fc = ''; $col = [DdsDec]::Load($ColIn, [ref]$w, [ref]$h, [ref]$fc); if ($w -ne 2048 -or $fc -ne 'DXT1') { throw "unexpected colour atlas $w $fc" }
'sand:' + [CoastTex]::Colour($col, 0, "$Src\aerial_beach_01_diff_1k.jpg", $SandContrast, $SandSat)
'rock:' + [CoastTex]::Colour($col, 3, "$Src\aerial_rocks_02_diff_1k.jpg", $RockContrast, $RockSat)
[DdsDec]::Png($col, 2048, 2048, "$Out\new_colour.png", 0)
[Build]::DdsRaw([CoastTex]::ToBgr($col), 2048, 2048, "$Out\terrain_alap_atlas.dds")
$nr = [Vfx]::Dxt5($NrIn); 'rock bump:' + [CoastTex]::Normal($nr, 1024, "$Src\aerial_rocks_02_nor_dx_1k.jpg", $RockBump)
[Vfx]::SaveDxt5($nr, $NrIn, "$Out\terrain_alap_nr_atlas.dds", 11)
foreach ($f in 'terrain_alap_atlas.dds', 'terrain_alap_nr_atlas.dds') { '{0}: {1:N0} bytes (old {2:N0})' -f $f, (Get-Item "$Out\$f").Length, (Get-Item "$GameDir\effects\$f").Length }
if ($Install) {
    if (Get-Process | Where-Object { $_.Name -match 'battlestation' }) { throw 'game running' }
    [void](New-Item -ItemType Directory -Force $bk)
    foreach ($f in 'terrain_alap_atlas.dds', 'terrain_alap_nr_atlas.dds') { if (-not (Test-Path "$bk\$f")) { Copy-Item "$GameDir\effects\$f" "$bk\$f" }; Copy-Item "$Out\$f" "$GameDir\effects\$f" -Force
        '{0} installed, MD5 {1}' -f $f, (Get-FileHash "$GameDir\effects\$f" -Algorithm MD5).Hash }
}
