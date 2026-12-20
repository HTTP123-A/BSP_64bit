# 2026-11-29 INSTGUARD: crash 0xC0000005 at 0xB557A4 (29/11 13:16), 2 min after a D3D device reset (DXVK log): the geometry
# instancing writers 0xB55780 (instance data "uf44" x 9, 0x90 bytes) and 0xB556F0 (x 3, 0x30 bytes) store an instance's matrix
# into the locked instance vertex buffer (argument 2) without checking it - same kind of fault as RAYGUARD.
# Guard: on entry VirtualQuery the destination [arg2, +size); unless committed and writable, return (ret 8) without writing.
#   cave 0xCE1780: W(ptr, size) checker (stdcall, eax = 1 ok / 0 no), then the two entry stubs.
#   hooks: 0xB556F0 (5 bytes: mov eax,[esp+4] / push esi), 0xB55780 (8 bytes: sub esp,30h / push ebx / mov ebx,[esp+38h]).
# -Off puts the original bytes back and clears the cave. Close the game first.
param([switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
function Off([uint32]$va) { [int]($va - 0x400000) }
$cave = 0xCE1780; $caveLen = 0x100
$hA = 0xB556F0; $origA = [byte[]](0x8B, 0x44, 0x24, 0x04, 0x56)
$hB = 0xB55780; $origB = [byte[]](0x83, 0xEC, 0x30, 0x53, 0x8B, 0x5C, 0x24, 0x38)
$b = [IO.File]::ReadAllBytes($Exe)
function Rel([uint32]$next, [uint32]$to) { [BitConverter]::GetBytes([int]($to - $next)) }
$c = New-Object Collections.Generic.List[byte]
function E([byte[]]$x) { $c.AddRange($x) }
function Call([uint32]$to) { E 0xE8; E (Rel ($cave + $c.Count + 4) $to) }
function Jmp([uint32]$to) { E 0xE9; E (Rel ($cave + $c.Count + 4) $to) }
$fix = New-Object Collections.Generic.List[int]
function Jcc([byte]$op) { E ($op, 0x00); $fix.Add($c.Count - 1) }
# ---- W(ptr, size): [esp+44h] = ptr, [esp+48h] = size after pushad + sub esp,20h
$W = $cave
E (0x60)                                     # pushad
E (0x83, 0xEC, 0x20)                         # sub esp, 20h
E (0xC7, 0x44, 0x24, 0x3C, 0, 0, 0, 0)       # saved eax = 0
E (0x8B, 0x44, 0x24, 0x44)                   # mov eax, ptr
E (0x85, 0xC0); Jcc 0x74                     # jz out
E (0x6A, 0x1C, 0x8D, 0x4C, 0x24, 0x04, 0x51, 0x50)   # push 1Ch / lea ecx,[esp+4] / push ecx / push eax
E (0xFF, 0x15); E ([BitConverter]::GetBytes([uint32]0xCE2070))   # call [VirtualQuery]
E (0x85, 0xC0); Jcc 0x74
E (0x81, 0x7C, 0x24, 0x10, 0x00, 0x10, 0x00, 0x00); Jcc 0x75     # State == MEM_COMMIT
E (0x8B, 0x44, 0x24, 0x14)                   # Protect
E (0xA9, 0x00, 0x01, 0x00, 0x00); Jcc 0x75   # no PAGE_GUARD
E (0xA8, 0xCC); Jcc 0x74                     # writable
E (0x8B, 0x44, 0x24, 0x44, 0x03, 0x44, 0x24, 0x48)   # eax = ptr + size
E (0x8B, 0x14, 0x24, 0x03, 0x54, 0x24, 0x0C)         # edx = BaseAddress + RegionSize
E (0x3B, 0xC2); Jcc 0x77                     # cmp / ja out
E (0xC7, 0x44, 0x24, 0x3C, 1, 0, 0, 0)       # saved eax = 1
$out = $c.Count; foreach ($s in $fix) { $c[$s] = [byte]($out - ($s + 1)) }
E (0x83, 0xC4, 0x20, 0x61, 0xC2, 0x08, 0x00) # add esp,20h / popad / ret 8
# ---- stub A (0xB556F0, 0x30 bytes)
$sA = $cave + $c.Count
E (0x6A, 0x30, 0xFF, 0x74, 0x24, 0x0C); Call $W        # push 30h / push [esp+0Ch] (arg 2) / call W
E (0x85, 0xC0, 0x74, 0x0A)                             # test eax,eax / jz +10 (to ret 8)
E (0x8B, 0x44, 0x24, 0x04, 0x56); Jmp 0xB556F5         # original / back
E (0xC2, 0x08, 0x00)                                   # skip: ret 8
# ---- stub B (0xB55780, 0x90 bytes)
$sB = $cave + $c.Count
E (0x68, 0x90, 0x00, 0x00, 0x00, 0xFF, 0x74, 0x24, 0x0C); Call $W
E (0x85, 0xC0, 0x74, 0x0D)                             # jz +13
E (0x83, 0xEC, 0x30, 0x53, 0x8B, 0x5C, 0x24, 0x38); Jmp 0xB55788
E (0xC2, 0x08, 0x00)
if ($c.Count -gt $caveLen) { throw 'cave too long' }
$jA = New-Object byte[] 5; $jA[0] = 0xE9; (Rel ($hA + 5) $sA).CopyTo($jA, 1)
$jB = New-Object byte[] 8; $jB[0] = 0xE9; (Rel ($hB + 5) $sB).CopyTo($jB, 1); for ($i = 5; $i -lt 8; $i++) { $jB[$i] = 0x90 }
$curA = [BitConverter]::ToString($b, (Off $hA), 5); $curB = [BitConverter]::ToString($b, (Off $hB), 8)
if ($curA -ne [BitConverter]::ToString($origA) -and $curA -ne [BitConverter]::ToString($jA)) { throw "hook A bytes $curA" }
if ($curB -ne [BitConverter]::ToString($origB) -and $curB -ne [BitConverter]::ToString($jB)) { throw "hook B bytes $curB" }
$co = Off $cave; for ($i = -0x28; $i -lt 0; $i++) { }   # (OPTFIX ends at 0xCE1758)
if ($curA -eq [BitConverter]::ToString($origA) -and -not $Off) { for ($i = 0; $i -lt $caveLen; $i++) { if ($b[$co + $i] -ne 0) { throw 'cave not empty' } } }
if ($Off) { $origA.CopyTo($b, (Off $hA)); $origB.CopyTo($b, (Off $hB)); for ($i = 0; $i -lt $caveLen; $i++) { $b[$co + $i] = 0 } }
else { $c.ToArray().CopyTo($b, $co); $jA.CopyTo($b, (Off $hA)); $jB.CopyTo($b, (Off $hB)) }
[IO.File]::WriteAllBytes($Exe, $b)
"instance guard patch: off $Off, cave $($c.Count) bytes, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
