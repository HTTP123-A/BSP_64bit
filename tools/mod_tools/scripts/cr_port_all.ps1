param([switch]$DryRun, [switch]$TextOnly)
. "$PSScriptRoot\common.ps1"
$R = "C:\BSP\Battlestation Pacifics\MOD\_staging_packs\carolrandom\Carol and Random's Unit Releases"
$texIdx = @{}; Get-ChildItem "$KK\models\textures", "$KK\interface\textures" -Recurse -File | % { $texIdx[$_.Name.ToLower()] = 1 }
function Flat($dir, [hashtable]$extra) {
    # flat pack: textures\*.dds -> models\textures, *_ul -> fe\units, *_sm -> gui\units, plus explicit mesh map
    $h = @{}; foreach ($k in $extra.Keys) { $h[$k] = Join-Path $dir $extra[$k] }
    foreach ($f in Get-ChildItem -LiteralPath $dir -File | ? Extension -eq '.dds') {
        if ($f.BaseName -match '_ul$') { $h["interface\textures\fe\units\$($f.Name.ToLower())"] = $f.FullName }
        elseif ($f.BaseName -match '_sm$') { $h["interface\textures\gui\units\$($f.Name.ToLower())"] = $f.FullName } }
    if (Test-Path -LiteralPath "$dir\textures") { foreach ($f in Get-ChildItem -LiteralPath "$dir\textures" -File -Filter *.dds) { if (-not $texIdx[$f.Name.ToLower()]) { $h["models\textures\$($f.Name)"] = $f.FullName } } }
    $h
}
$ent = "$R\Enterprise (Full AA By Random Guy)\Enterprise (2)\Enterprise"; $ans = "$R\Anson (By Random Guy)\Anson\Anson"; $con = "$R\Conqueror (By Random Guy)\Conqueror\Conqueror"; $mal = "$R\Malta (By Random Guy)\Malta\Malta"
$jobs = @(
  @{ S = "$R\Wyoming\Wyoming\Wyoming.lua"; VC = 955; En = 'WyomingCR'; Ul = 2 }
  @{ S = "$R\Puerto Rico\Puerto Rico.lua"; VC = 956; En = 'PuertoRicoCR'; Ul = 2; MR = @{ 'models/ships/us/PuertoRico.mmod' = 'models/ships/us/PuertoRico_CR.mmod' } }
  @{ S = "$ent\Enterprise.txt"; VC = 957; En = 'EnterpriseAA'; Ul = 2; C = 'Enterprise 1945 (Full AA)'; MR = @{ 'models/ships/us/Enterprise.mmod' = 'models/ships/us/Enterprise_AA.mmod' }; FA = (Flat $ent @{ 'models\ships\us\Enterprise_AA.MMOD' = 'Enterprise.MMOD' }) }
  @{ S = "$R\Java\Java\Java\Java.lua"; VC = 958; En = 'JavaCR'; Ul = 2 }
  @{ S = "$R\Vampire\Vampire\Vampire\Vampire.lua"; VC = 959; En = 'VampireCR'; Ul = 301; C = 'Vampire' }
  @{ S = "$ans\Anson.txt"; VC = 960; En = 'Anson1944CR'; Ul = 301; C = 'Anson 1944'; FA = (Flat $ans @{ 'models\ships\rn\Anson.MMOD' = 'Anson.MMOD'; 'models\devices\rn\381mm.MMOD' = '381mm.MMOD' }) }
  @{ S = "$con\Conqueror.txt"; VC = 961; En = 'ConquerorCR'; Ul = 301; C = 'Conqueror'; FA = (Flat $con @{ 'models\ships\rn\Conqueror.MMOD' = 'Conqueror.MMOD'; 'models\devices\uk\419mm.MMOD' = '419mm.MMOD'; 'models\devices\uk\Conqueror133mm.MMOD' = 'Conqueror133mm.MMOD' }) }
  @{ S = "$mal\Malta.txt"; VC = 962; En = 'MaltaCR'; Ul = 301; C = 'Malta 1945'; FA = (Flat $mal @{ 'models\ships\rn\Malta.MMOD' = 'Malta.MMOD'; 'models\devices\uk\Malta113mm.MMOD' = 'Malta113mm.MMOD' }) }
  @{ S = "$R\Yubari\Yubari\Yubari\Yubari.lua"; VC = 963; En = 'YubariCR'; Ul = 50 }
  @{ S = "$R\Katori\Katori\Katori\Katori.lua"; VC = 964; En = 'KatoriCR'; Ul = 50 }
  @{ S = "$R\Hosho\Hosho\Hosho\Hosho.lua"; VC = 965; En = 'HoshoCR'; Ul = 50 }
  @{ S = "$R\Haruna\Haruna\Haruna\Haruna.lua"; VC = 966; En = 'Haruna1944CR'; Ul = 50; C = 'Haruna 1944' }
  @{ S = "$R\Akagi Pre Alpha\Akagi 2.0\Akagi 2.0\Akagi.lua"; VC = 967; En = 'Akagi2CR'; Ul = 50; C = 'Akagi 1941 (2.0 model)'; MR = @{ 'models/ships/japan/akagi.mmod' = 'models/ships/japan/Akagi2.mmod' } }
)
foreach ($j in $jobs) {
    Write-Host "=== $($j.VC) $(Split-Path $j.S -Leaf)"
    $a = @{ Script = $j.S; NewVC = $j.VC; EnumName = $j.En; UlAnchor = "$($j.Ul)"; Tag = 'CR pack'; DryRun = $DryRun; TextOnly = $TextOnly }
    if ($j.MR) { $a.MeshRename = $j.MR }; if ($j.FA) { $a.FlatAssets = $j.FA }; if ($j.C) { $a.NameOverride = $j.C }
    & "$PSScriptRoot\port_pack_unit.ps1" @a
}
