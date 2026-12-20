# 2026-11-29 RAYGUARD: crash 0xC0000005 at 0x70A852 (29/11 08:09) in the renderer of the three 16x16 grid layers at 0, +40, -40 deg
# (0xE19B04/08/0C, the underwater light shafts, drawn by 0x8E2560): it locks its vertex buffer and writes count*2 vertices
# without checking the lock. The DXVK log shows a device reset (window minimized and restored) a few minutes before.
# Guard: before the write loop, VirtualQuery the range [base+offset, +stride*count*2); unless it is committed and writable,
# skip the vertices for this frame (the engine's own "no items" path 0x70AA16, which still unlocks).
#   hook 0x70A777 (5 bytes: mov edi,[esi+8] / xor ecx,ecx) -> jmp cave 0xCE1680; VirtualQuery from the IAT at 0xCE2070.
# -Off puts the original bytes back and clears the cave. Close the game first.
param([switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
function Off([uint32]$va) { [int]($va - 0x400000) }
$hook = 0x70A777; $cave = 0xCE1680; $caveLen = 0x80
$orig = [byte[]](0x8B, 0x7E, 0x08, 0x33, 0xC9)
$b = [IO.File]::ReadAllBytes($Exe)
function Rel([uint32]$next, [uint32]$to) { [BitConverter]::GetBytes([int]($to - $next)) }
$c = New-Object Collections.Generic.List[byte]
function E([byte[]]$x) { $c.AddRange($x) }
function Jmp([uint32]$to) { E 0xE9; E (Rel ($cave + $c.Count + 4) $to) }
$skips = New-Object Collections.Generic.List[int]
function Jcc([byte]$op) { E ($op, 0x00); $skips.Add($c.Count - 1) }   # short jump to skip, patched below
E (0x83, 0xEC, 0x20)                         # sub esp, 20h            (MEMORY_BASIC_INFORMATION at esp)
E (0x8B, 0x46, 0x78)                         # mov eax, [esi+78h]      vertex buffer
E (0x8B, 0x50, 0x08)                         # mov edx, [eax+8]        locked base
E (0x85, 0xD2); Jcc 0x74                     # test edx, edx / jz skip
E (0x03, 0x50, 0x10)                         # add edx, [eax+10h]      start of the writes
E (0x6A, 0x1C)                               # push 1Ch
E (0x8D, 0x4C, 0x24, 0x04)                   # lea ecx, [esp+4]
E (0x51, 0x52)                               # push ecx / push edx
E (0xFF, 0x15); E ([BitConverter]::GetBytes([uint32]0xCE2070))   # call [VirtualQuery]
E (0x85, 0xC0); Jcc 0x74                     # test eax, eax / jz skip
E (0x81, 0x7C, 0x24, 0x10, 0x00, 0x10, 0x00, 0x00); Jcc 0x75   # cmp State, MEM_COMMIT / jne skip
E (0x8B, 0x44, 0x24, 0x14)                   # mov eax, Protect
E (0xA9, 0x00, 0x01, 0x00, 0x00); Jcc 0x75   # test eax, PAGE_GUARD / jnz skip
E (0xA8, 0xCC); Jcc 0x74                     # test al, RW|WC|ERW|EWC (04|08|40|80) / jz skip
E (0x8B, 0x46, 0x78)                         # mov eax, [esi+78h]
E (0x8B, 0x48, 0x0C)                         # mov ecx, [eax+0Ch]      stride
E (0x0F, 0xAF, 0x4E, 0x04)                   # imul ecx, [esi+4]       count
E (0x03, 0xC9)                               # add ecx, ecx            two vertices each
E (0x8B, 0x50, 0x08)                         # mov edx, [eax+8]
E (0x03, 0x50, 0x10)                         # add edx, [eax+10h]
E (0x03, 0xD1)                               # add edx, ecx            end of the writes
E (0x8B, 0x04, 0x24)                         # mov eax, BaseAddress
E (0x03, 0x44, 0x24, 0x0C)                   # add eax, RegionSize
E (0x3B, 0xD0); Jcc 0x77                     # cmp edx, eax / ja skip
E (0x83, 0xC4, 0x20)                         # add esp, 20h
E (0x8B, 0x7E, 0x08, 0x33, 0xC9)             # the original two instructions
Jmp 0x70A77C
$skip = $c.Count
E (0x83, 0xC4, 0x20)                         # skip: add esp, 20h
Jmp 0x70AA16                                 # no vertices this frame (still unlocks)
foreach ($s in $skips) { $d = $skip - ($s + 1); if ($d -gt 127) { throw 'short jump too far' }; $c[$s] = [byte]$d }
if ($c.Count -gt $caveLen) { throw 'cave too long' }
$jmp = New-Object byte[] 5; $jmp[0] = 0xE9; (Rel ($hook + 5) $cave).CopyTo($jmp, 1)
$ho = Off $hook; $co = Off $cave
$cur = [BitConverter]::ToString($b, $ho, 5)
if ($cur -ne [BitConverter]::ToString($orig) -and $cur -ne [BitConverter]::ToString($jmp)) { throw "hook bytes $cur" }
for ($i = 0; $i -lt 0x80; $i++) { if ($b[(Off 0xCE1600) + $i] -ne 0 -and $i -ge 0x40) { throw 'GUNAIM cave longer than expected' } }
if ($cur -eq [BitConverter]::ToString($orig) -and -not $Off) { for ($i = 0; $i -lt $caveLen; $i++) { if ($b[$co + $i] -ne 0) { throw 'cave not empty' } } }
if ($Off) { $orig.CopyTo($b, $ho); for ($i = 0; $i -lt $caveLen; $i++) { $b[$co + $i] = 0 } }
else { $c.ToArray().CopyTo($b, $co); $jmp.CopyTo($b, $ho) }
[IO.File]::WriteAllBytes($Exe, $b)
"ray guard patch: off $Off, cave $($c.Count) bytes, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
