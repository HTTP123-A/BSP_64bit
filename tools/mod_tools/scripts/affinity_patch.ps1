# 2026-11-29 AFFINITY (CPU): at start the exe pins its main thread to CPU 0: 0x8F83FC call GetCurrentThread, 0x8F8402
# push 1 / push eax / call [SetThreadAffinityMask] (a 2009 workaround for QueryPerformanceCounter drifting between cores of old
# CPUs; Windows 10/11 has an invariant QPC). CPU 0 takes most interrupts / DPCs, and the main thread (game logic, AI, Lua,
# D3D9 calls into DXVK) could never move to a free or faster core. Patch: the 9 bytes at 0x8F8402 become NOPs (no push, no
# call: stack balanced; eax is not used afterwards). The other SetThreadAffinityMask reference is the unused import thunk.
# -Off puts the original bytes back. Close the game first.
param([switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$va = 0x8F8402; $o = [int]($va - 0x400000)
$orig = [byte[]](0x6A, 0x01, 0x50, 0xFF, 0x15, 0x84, 0x22, 0xCE, 0x00)
$nops = [byte[]](0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90)
$b = [IO.File]::ReadAllBytes($Exe)
$cur = [BitConverter]::ToString($b, $o, 9)
if ($cur -ne [BitConverter]::ToString($orig) -and $cur -ne [BitConverter]::ToString($nops)) { throw "unexpected bytes $cur" }
$prev = [BitConverter]::ToString($b, $o - 6, 6); if ($prev -ne 'FF-15-88-22-CE-00') { throw "no GetCurrentThread call before: $prev" }
if ($Off) { $orig.CopyTo($b, $o) } else { $nops.CopyTo($b, $o) }
[IO.File]::WriteAllBytes($Exe, $b)
"affinity patch: off $Off, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
