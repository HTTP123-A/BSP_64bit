# 2026-11-30 XLIVELOG: xlive.dll (AlterBSP / xlivelessness, a Debug build) writes xlive_debug.log on the game's main thread:
# one line per XNotifyGetNext() call (107k of 120k lines in 3 min, 2-3 MB per run). Its debug logger is gated by one byte,
# 0x104D31F8 (file offset 0x3843F8, initial value 1); the 15 readers (0x1026DCD2 .. 0x1026E9C8) are all inside the log module
# and only skip logging when it is 0. bsp_debug.log (the engine log, easylogging) is a different logger and stays.
# -Off writes 1 back. Close the game first.
param([switch]$Off, [string]$Dll = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\xlive.dll')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$G = Split-Path $Dll; $BK = "$G\_ultra_tools\backup\pre_XLIVELOG_20261130"
$flagAt = 0x3843F8
$b = [IO.File]::ReadAllBytes($Dll)
$want = if ($Off) { 1 } else { 0 }
if ($b[$flagAt] -eq $want) { "XLIVELOG already $(if ($Off) { 'off' } else { 'on' })"; return }
if ($b[$flagAt] -notin 0, 1 -or $b[$flagAt + 1] -ne 0 -or $b[$flagAt + 2] -ne 0 -or $b[$flagAt + 3] -ne 0) { throw ("unexpected flag bytes {0}" -f [BitConverter]::ToString($b, $flagAt, 4)) }
if (-not $Off) { [void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\xlive.dll")) { Copy-Item $Dll "$BK\xlive.dll" } }
$b[$flagAt] = [byte]$want
[IO.File]::WriteAllBytes($Dll, $b)
"XLIVELOG $(if ($Off) { 'off: debug log on again' } else { 'on: xlive debug log disabled' }); xlive.dll MD5 $((Get-FileHash $Dll -Algorithm MD5).Hash)"
