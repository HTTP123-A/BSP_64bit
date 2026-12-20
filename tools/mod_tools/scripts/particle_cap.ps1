# 2026-12-05 PARTICLE_CAP: crash fix (05/12 00:18, Typhoon, Community Allied: c0000005 at 0xB09EC1, a write exactly onto the page
# past the end of a vertex buffer). The engine's particle batch (object with counts at +1F4 / +1F0) counts every particle quad of a
# frame, locks count*4 vertices (stride 0x38) of a shared dynamic vertex buffer, then two quad writers (0xB06B10, 0xB09510) write
# one quad per particle and only decrement the "left" counter (+1B8 / +1CC) without testing it. The shared index buffer holds
# 60000 indices = 10000 quads (manager init 0xAF14B4), so a frame with more quads than that overruns the buffer.
# Patch: (A) at the lock (0xAF63CE) both counts are clamped to CAP quads; (B, C) each writer returns 0 (= particle not drawn, the
# same value as its own "too transparent" exit) when its counter is already 0. Code at .ultra+0x3F0..0x4A0 (VA 0x122F3F0).
# Usage: particle_cap.ps1 [-Off] [-Cap 10000]  (game closed). Backup _ultra_tools\backup\pre_PARTICLE_CAP_20261205\battlestationspacific.exe
param([switch]$Off, [int]$Cap = 10000, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestation' }) { throw 'close the game first' }
if ($Cap -lt 1000 -or $Cap -gt 10000) { throw 'Cap must be 1000..10000 (index buffer = 10000 quads)' }
$BK = "$(Split-Path $Exe)\_ultra_tools\backup\pre_PARTICLE_CAP_20261205"
$b = [IO.File]::ReadAllBytes($Exe)
$pe = [BitConverter]::ToInt32($b, 0x3C); $ns = [BitConverter]::ToUInt16($b, $pe + 6); $opt = [BitConverter]::ToUInt16($b, $pe + 20); $ib = [BitConverter]::ToUInt32($b, $pe + 52)
$secs = for ($i = 0; $i -lt $ns; $i++) { $s = $pe + 24 + $opt + 40 * $i; [pscustomobject]@{ VA = $ib + [BitConverter]::ToUInt32($b, $s + 12); Raw = [BitConverter]::ToUInt32($b, $s + 20); RS = [BitConverter]::ToUInt32($b, $s + 16) } }
function Get-Off([uint32]$va, [int]$n) { foreach ($s in $secs) { if ($va -ge $s.VA -and $va + $n -le $s.VA + $s.RS) { return [int]($s.Raw + $va - $s.VA) } }; throw ('VA 0x{0:X} not in a raw section' -f $va) }
function Get-Hex([uint32]$va, [int]$n) { $o = Get-Off $va $n; -join ($b[$o..($o + $n - 1)] | % { $_.ToString('x2') }) }
function Set-Hex([uint32]$va, [string]$h) { $o = Get-Off $va ($h.Length / 2); for ($i = 0; $i -lt $h.Length / 2; $i++) { $b[$o + $i] = [Convert]::ToByte($h.Substring(2 * $i, 2), 16) } }
function LE([int64]$v) { -join ([BitConverter]::GetBytes([int32]$v) | % { $_.ToString('x2') }) }
function Jmp([uint32]$from, [uint32]$to) { 'e9' + (LE ($to - ($from + 5))) }
$C = LE $Cap
# (A) lock clamp, hook 0xAF63CE (mov eax,[esi+1F4h], 6 bytes)
$hA = 0xAF63CE; $cA = 0x122F3F0; $oA = '8b86f4010000'
$codeA = '81bef4010000' + $C + '7e0a' + 'c786f4010000' + $C + '81bef0010000' + $C + '7e0a' + 'c786f0010000' + $C + '8b86f4010000'
$codeA += Jmp ($cA + $codeA.Length / 2) 0xAF63D4
# (B) writer 0xB09510 (particle in ebx), hook 0xB0954D: mov ecx,[ebx+64h] / cmp byte [ecx+65h],0 / mov eax,[eax+8]
$hB = 0xB0954D; $cB = 0x122F430; $oB = '8b4b64807965008b4008'
$codeB = '8b4b64' + '8b4008' + '80796500' + '7409' + '83b8cc01000000' + 'eb07' + '83b8b801000000' + '7e09' + '80796500'
$codeB += Jmp ($cB + $codeB.Length / 2) 0xB09557
$codeB += '5e' + '33c0' + '5b' + '81c484000000' + 'c21400'
# (C) writer 0xB06B10 (particle in edi), hook 0xB06B40
# 11/12 (L): C starts at 0x122F46F, not 0x122F470. C is 0x31 bytes, so from 0x122F470 its last byte (the 00 of ret 14h) was
# 0x122F4A0 = LUASLOT_C's first byte, and LUASLOT overwrote it (ret 0x8114 -> ESP off by 0x8100 when the counter is 0).
$hC = 0xB06B40; $cC = 0x122F46F; $oC = '8b4f64807965008b4008'
$codeC = '8b4f64' + '8b4008' + '80796500' + '7409' + '83b8cc01000000' + 'eb07' + '83b8b801000000' + '7e09' + '80796500'
$codeC += Jmp ($cC + $codeC.Length / 2) 0xB06B4A
$codeC += '5f' + '33c0' + '5d' + '83c458' + 'c21400'
$jA = (Jmp $hA $cA) + '90'; $jB = (Jmp $hB $cB) + '9090909090'; $jC = (Jmp $hC $cC) + '9090909090'
# each cave must end before the next one starts; C before LUASLOT_C (0x122F4A0, tools\scripts\luaslot_build.py CODE)
if ($cA + $codeA.Length / 2 -gt $cB -or $cB + $codeB.Length / 2 -gt $cC -or $cC + $codeC.Length / 2 -gt 0x122F4A0) { throw 'cave overlaps the next one' }
$patches = @(@($hA, $oA, $jA, $cA, $codeA), @($hB, $oB, $jB, $cB, $codeB), @($hC, $oC, $jC, $cC, $codeC))
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
if ($Off) {
    foreach ($p in $patches) { $now = Get-Hex $p[0] ($p[1].Length / 2); if ($now -eq $p[1]) { continue }; if ($now -ne $p[2]) { throw ('hook 0x{0:X} bytes {1} unexpected' -f $p[0], $now) }; Set-Hex $p[0] $p[1]; Set-Hex $p[3] ('00' * ($p[4].Length / 2)) }
    [IO.File]::WriteAllBytes($Exe, $b); "PARTICLE_CAP off: exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return }
$done = 0; foreach ($p in $patches) { if ((Get-Hex $p[0] ($p[1].Length / 2)) -eq $p[2] -and (Get-Hex $p[3] ($p[4].Length / 2)) -eq $p[4]) { $done++ } }
if ($done -eq 3) { "PARTICLE_CAP already installed (MD5 $md5Old)"; return }
foreach ($p in $patches) { $now = Get-Hex $p[0] ($p[1].Length / 2); if ($now -ne $p[1]) { throw ('hook 0x{0:X} bytes {1} are not original' -f $p[0], $now) }
    $cv = Get-Hex $p[3] ($p[4].Length / 2); if ($cv -ne ('00' * ($p[4].Length / 2))) { throw ('cave 0x{0:X} not free: {1}' -f $p[3], $cv) } }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
foreach ($p in $patches) { Set-Hex $p[3] $p[4]; Set-Hex $p[0] $p[2] }
[IO.File]::WriteAllBytes($Exe, $b)
foreach ($p in $patches) { if ((Get-Hex $p[0] ($p[2].Length / 2)) -ne $p[2] -or (Get-Hex $p[3] ($p[4].Length / 2)) -ne $p[4]) { throw 'verify failed' } }
"PARTICLE_CAP installed (cap $Cap quads): caves A {0} B {1} C {2} bytes; exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)" -f ($codeA.Length / 2), ($codeB.Length / 2), ($codeC.Length / 2)
