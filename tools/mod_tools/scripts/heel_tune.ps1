# Heel in turns: sets strength (K), cap on yaw rate x speed, and the roll limit in degrees. -Off removes the hook. Close the game first.
param([double]$K=6,[double]$AMax=2,[double]$LimitDeg=10,[switch]$Off)
$ErrorActionPreference='Stop'; if(Get-Process | ? { $_.ProcessName -match 'battlestations' }){ throw 'Dong game truoc.' }
$f='C:\BSP\BSP_Source\out\game\battlestationspacific.exe'; Add-Type -Path "$PSScriptRoot\Heel.cs"; $b=[IO.File]::ReadAllBytes($f); $h=0x533AA7; $c=0x8E1200
$orig=[byte[]](0xD9,0x86,0x84,0x03,0,0); $jmp=New-Object byte[] 6; $jmp[0]=0xE9; [BitConverter]::GetBytes([int](0xCE1220-0x933AAC)).CopyTo($jmp,1); $jmp[5]=0x90
$cur=[BitConverter]::ToString($b,$h,6); if($cur -ne [BitConverter]::ToString($orig) -and $cur -ne [BitConverter]::ToString($jmp)){ throw "hook bytes $cur" }
if($cur -eq [BitConverter]::ToString($orig)){ for($i=0;$i -lt 0x200;$i++){ if($b[$c+$i] -ne 0 -and -not $Off){ throw 'cave not empty' } } }
if($Off){ $orig.CopyTo($b,$h); for($i=0;$i -lt 0x200;$i++){ $b[$c+$i]=0 } } else { [Heel]::Data($K,$AMax,$LimitDeg).CopyTo($b,$c); [Heel]::Code(0xCE1200,0xCE1220,0x933AAD).CopyTo($b,$c+0x20); $jmp.CopyTo($b,$h) }
[IO.File]::WriteAllBytes($f,$b); "K $K, AMax $AMax, limit $LimitDeg deg, off $Off, MD5 $((Get-FileHash $f -Algorithm MD5).Hash)"

# REORG 15/12/2026: keep C:\BSP\BSP_Source\assets in step with the game (hard links); harmless when nothing changed
& python -B 'C:\BSP\BSP_Source\tools\build\assets.py' sync | Out-Host
