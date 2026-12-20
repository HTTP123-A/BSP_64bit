param([switch]$DryRun, [int]$From = 0)
$S = "$PSScriptRoot\port_pack_unit.ps1"
$ST = 'C:\BSP\Battlestation Pacifics\MOD\_staging_packs'; $KKP = 'C:\BSP\BSP_Source\out\game'
$WN = "$ST\warnavy\War Navy (German Bundle)"
$cat = @{ 'models/devices/kms/catapult_kms.mmod' = 'models/devices/kms/catapult_kms_wn.mmod' }
$kkIdx = @{}; Get-ChildItem "$KKP\models\textures", "$KKP\interface\textures" -Recurse -File | % { $kkIdx[$_.Name.ToLower()] = 1 }
function Flat($pairs, $texDir) { $h = @{}; foreach ($k in $pairs.Keys) { $h[$k] = $pairs[$k] }
    Get-ChildItem $texDir -File | ? { $_.Extension -match '(?i)\.(dds|tga)$' -and -not $kkIdx[$_.Name.ToLower()] } | % { $h["models\textures\$($_.Name)"] = $_.FullName }; $h }
$hornetFlat = Flat @{ 'models\ships\us\Hornet.MMOD' = "$ST\hornet\Le Hornet\Hornet.MMOD"; 'interface\textures\fe\units\hornet_ul.dds' = "$ST\hornet\Le Hornet\hornet_ul.dds" } "$ST\hornet\Le Hornet\DUMP IN BattlestationsPacificmodelstextures"
$weserFlat = Flat @{ 'models\ships\kms\Weser.MMOD' = "$ST\weser\Weser\Weser.MMOD"; 'models\devices\kms\105mmDopLC38.MMOD' = "$ST\weser\Weser\105mmDopLC38.MMOD"; 'interface\textures\fe\units\weser_ul.dds' = "$ST\weser\Weser\weser_ul.dds"; 'interface\textures\gui\units\weser_sm.dds' = "$ST\weser\Weser\weser_sm.dds" } "$ST\weser\Weser\textures"
# Script, NewVC (0 = keep), Enum, UlAnchor, MeshRename, Flat
$units = @(
  @("$WN\Admiral Graf Spee\Graf Spee Scripts.lua", 0, 'GrafSpee', '840', @{}, $null),
  @("$WN\Gneisenau\Gneisenau.lua", 951, 'Gneisenau', '870', $cat, $null),
  @("$WN\Scharnhorst\Scharnhorst script.lua", 0, 'Scharnhorst', '951', $cat, $null),
  @("$WN\Tirpitz\Tirpitz Scripts.lua", 952, 'Tirpitz', '884', @{}, $null),
  @("$WN\Friedrich Der Grosse\Friedrich Der Grosse Scripts.lua", 0, 'FriedrichDG', '952', @{}, $null),
  @("$WN\Grosser Kurfuerst\Grosser Kurfurst Scripts.lua", 0, 'GrosserKurfuerst', '873', @{}, $null),
  @("$WN\Clausewitz\Clausewitz Scripts.lua", 0, 'Clausewitz', '879', $cat, $null),
  @("$WN\Hindenburg\Hindenburg script.lua", 0, 'Hindenburg', '872', @{}, $null),
  @("$WN\Nuernberg\Nurenberg Scripts.lua", 0, 'Nurnberg', '880', @{}, $null),
  @("$WN\Georg Hoffmann\Georg Hoffmann Scripts.lua", 0, 'GeorgHoffmann', '882', @{}, $null),
  @("$WN\Leberecht Maass\Maass scripts.lua", 0, 'LeberechtMaass', '874', @{}, $null),
  @("$WN\Z-46\Z-46 Scripts.lua", 953, 'Z46', '881', @{ 'models/ships/kms/z46.mmod' = 'models/ships/kms/z46_wn.mmod' }, $null),
  @("$WN\Graf Zeppelin and Air Wing\Graf Zeppelin\Graf Zeppelin Scripts.lua", 0, 'GrafZeppelinCV', '953', @{}, $null),
  @("$ST\weser\Weser\Weser stuff.txt", 954, 'WeserCV', '875', @{}, $weserFlat),
  @("$WN\Graf Zeppelin and Air Wing\Bf 109 T\Bf 109 T-2 Script.lua", 0, 'Bf109T', '887', @{}, $null),
  @("$WN\Graf Zeppelin and Air Wing\Fw 190 A-5U13\Fw 190 A-15U13 Script.lua", 0, 'Fw190A5', '876', @{}, $null),
  @("$WN\Graf Zeppelin and Air Wing\Ju 87 D-5\Ju 87 D-5 Script.lua", 0, 'Ju87D5', '878', @{}, $null),
  @("$ST\hornet\Le Hornet\HORNET TEXT READ ME USE IN NOTEPAD++.txt", 0, 'Hornet1942', '841', @{}, $hornetFlat)
)
foreach ($u in ($units | select -Skip $From)) {
    "--- $(Split-Path $u[0] -Leaf)"
    $a = @{ Script = $u[0]; EnumName = $u[2]; UlAnchor = $u[3]; MeshRename = $u[4] }
    if ($u[1]) { $a.NewVC = $u[1] }; if ($u[5]) { $a.FlatAssets = $u[5] }; if ($DryRun) { $a.DryRun = $true; $a.UlAnchor = '840' }
    & $S @a 6>&1 | Select-String -NotMatch 'copy \\models\\textures'
}

# REORG 15/12/2026: keep C:\BSP\BSP_Source\assets in step with the game (hard links); harmless when nothing changed
& python -B 'C:\BSP\BSP_Source\tools\build\assets.py' sync | Out-Host
