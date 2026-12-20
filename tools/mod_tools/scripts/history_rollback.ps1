# Hoan tac pre_HISTORY (tau va may bay dung lich su trong nhiem vu)
if(Get-Process battlestationspacific -ErrorAction SilentlyContinue){ throw 'Tat game truoc' }
$b='C:\BSP\Battlestation Pacifics\_backup_KK_original\pre_HISTORY'; $g='C:\BSP\BSP_Source\out\game'
Get-ChildItem $b -Recurse -File | ForEach-Object { Copy-Item $_.FullName ($g+$_.FullName.Substring($b.Length)) -Force }
'Da tra lai'

# REORG 15/12/2026: keep C:\BSP\BSP_Source\assets in step with the game (hard links); harmless when nothing changed
& python -B 'C:\BSP\BSP_Source\tools\build\assets.py' sync | Out-Host
