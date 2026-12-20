# 2026-12-03 WAKE_STOP: ship wakes (WaterTracer) were still cut after WAKE_FIX (StopTime 1.5 s).
# Per-frame update 0x872790, stop test at 0x872B04..0x872B77 (strip is "forward" when [ebp+20] = 1):
#   stop timer [ebp+30] += dt while speed < StopSpeed; stop when timer > StopTime          (data: StopTime, fixed by WAKE_FIX)
#   0x872B37: fld 0.1 (0xD7A3A0); fcomi; jb 0x872B47; cmp [ebp+20],1; je STOP              <- forward strip stops AT ONCE when the
#             node speed is <= 0.1 for a single frame (a frame where the position did not move gives speed 0)
#   0x872B47: reverse strip stops at once when speed > 0.1 (kept)
# Patch: 0x872B3F jb (72 06) -> jmp short (EB 06): a forward strip only stops through the StopTime timer.
# Usage: wake_stop_patch.ps1 [-Off]. Close the game first. Backup: _ultra_tools\backup\pre_WAKE_STOP_20261203\battlestationspacific.exe
param([switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'Battlestation' }) { throw 'game is running' }
$BK = "$(Split-Path $Exe)\_ultra_tools\backup\pre_WAKE_STOP_20261203"
$b = [IO.File]::ReadAllBytes($Exe)
$pe = [BitConverter]::ToInt32($b, 0x3C); $ns = [BitConverter]::ToUInt16($b, $pe + 6); $opt = [BitConverter]::ToUInt16($b, $pe + 20); $ib = [BitConverter]::ToUInt32($b, $pe + 24 + 28); $sh = $pe + 24 + $opt
function Get-Off([uint32]$va) { for ($i = 0; $i -lt $ns; $i++) { $s = $sh + 40 * $i; $vs = [BitConverter]::ToUInt32($b, $s + 8); $vaS = [BitConverter]::ToUInt32($b, $s + 12); $raw = [BitConverter]::ToUInt32($b, $s + 20); $rv = $va - $ib; if ($rv -ge $vaS -and $rv -lt $vaS + $vs) { return [int]($raw + $rv - $vaS) } }; throw 'va' }
$o = Get-Off 0x872B37
$ctx = [BitConverter]::ToString($b, $o, 12)   # DD-05-A0-A3-D7-00-DB-F1-xx-06-83-7D
if ($ctx -notmatch '^DD-05-A0-A3-D7-00-DB-F1-(72|EB)-06-83-7D$') { throw "unexpected bytes at 0x872B37: $ctx" }
$want = if ($Off) { 0x72 } else { 0xEB }
if ($b[$o + 8] -eq $want) { "already " + $(if ($Off) { 'off' } else { 'on' }); return }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
$b[$o + 8] = [byte]$want; [IO.File]::WriteAllBytes($Exe, $b)
"WAKE_STOP " + $(if ($Off) { 'off' } else { 'on' }) + ", exe MD5 " + (Get-FileHash $Exe -Algorithm MD5).Hash
