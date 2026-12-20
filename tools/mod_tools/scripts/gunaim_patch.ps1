# 2026-11-29 GUNAIM: GunForceFireWithAngle(gun, yaw, pitch, true) with a 4th argument only sets the gun's aim (turret yaw / barrel
# pitch, radians, relative to its platform) through the engine's own aim setter 0x85ABA0 and does not fire. The gun then turns at
# its HorzRotSpeed / VertRotSpeed. The angles must lie in one of the platform's Windows, else nothing happens.
# Calls with 3 arguments (the SM / Perry code) fire exactly as before.
#   hook 0x8BE743 (12 bytes: mov esi,[edi] / mov ecx,ebp / mov byte [esp+538h],5) -> jmp cave 0xCE1600
#   cave: same EH byte; if Lua arg count ([esp+18h]+0Ch = [esp+24h]) >= 4: aim(arg1, arg2), jump to 0x8BE771 (after the fire call)
#         else the original two moves and back to 0x8BE74F.
# -Off puts the original bytes back and clears the cave. Close the game first.
param([switch]$Off, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
function Off([uint32]$va) { [int]($va - 0x400000) }   # raw 0x1000 <-> VA 0x401000
$hook = 0x8BE743; $cave = 0xCE1600; $caveLen = 0x80
$orig = [byte[]](0x8B, 0x37, 0x8B, 0xCD, 0xC6, 0x84, 0x24, 0x38, 0x05, 0x00, 0x00, 0x05)
$b = [IO.File]::ReadAllBytes($Exe)
function Rel([uint32]$next, [uint32]$to) { [BitConverter]::GetBytes([int]($to - $next)) }
# ---- cave code
$c = New-Object Collections.Generic.List[byte]
function E([byte[]]$x) { $c.AddRange($x) }
function Call([uint32]$to) { E 0xE8; E (Rel ($cave + $c.Count + 4) $to) }
function Jmp([uint32]$to) { E 0xE9; E (Rel ($cave + $c.Count + 4) $to) }
E (0xC6, 0x84, 0x24, 0x38, 0x05, 0x00, 0x00, 0x05)   # mov byte [esp+538h], 5
E (0x8B, 0x44, 0x24, 0x24)                           # mov eax, [esp+24h]   (Lua argument count)
E (0x83, 0xF8, 0x04)                                 # cmp eax, 4
E (0x7C, 0x00); $jl = $c.Count - 1                   # jl normal
E (0x8B, 0xCD); Call 0xB66270                        # pitch = float(arg 2)
E (0x51, 0xD9, 0x1C, 0x24)                           # push ecx / fstp [esp]
E (0x8B, 0xCB); Call 0xB66270                        # yaw = float(arg 1)
E (0x51, 0xD9, 0x1C, 0x24)
E (0x8B, 0xCF); Call 0x85ABA0                        # gun->SetAim(yaw, pitch)  (ret 8)
Jmp 0x8BE771                                         # skip the fire call
$c[$jl] = [byte]($c.Count - ($jl + 1))
E (0x8B, 0x37, 0x8B, 0xCD)                           # normal: mov esi,[edi] / mov ecx,ebp
Jmp 0x8BE74F
if ($c.Count -gt $caveLen) { throw 'cave too long' }
$jmp = New-Object byte[] 12; $jmp[0] = 0xE9; (Rel ($hook + 5) $cave).CopyTo($jmp, 1); for ($i = 5; $i -lt 12; $i++) { $jmp[$i] = 0x90 }
# ---- checks
$ho = Off $hook; $co = Off $cave
$cur = [BitConverter]::ToString($b, $ho, 12)
if ($cur -ne [BitConverter]::ToString($orig) -and $cur -ne [BitConverter]::ToString($jmp)) { throw "hook bytes $cur" }
$heelEnd = Off 0xCE1400; if ($co -lt $heelEnd) { throw 'cave overlaps the heel cave' }
if ($cur -eq [BitConverter]::ToString($orig) -and -not $Off) { for ($i = 0; $i -lt $caveLen; $i++) { if ($b[$co + $i] -ne 0) { throw 'cave not empty' } } }
if ($Off) { $orig.CopyTo($b, $ho); for ($i = 0; $i -lt $caveLen; $i++) { $b[$co + $i] = 0 } }
else { $c.ToArray().CopyTo($b, $co); $jmp.CopyTo($b, $ho) }
[IO.File]::WriteAllBytes($Exe, $b)
"gun aim patch: off $Off, cave $($c.Count) bytes, MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
