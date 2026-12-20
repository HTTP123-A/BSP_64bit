# 2026-12-04 SPLASH_CAP: crash fix. The engine's water splash ring list (render object "Splashes", vector at obj+4F8, count at
# obj+4FC) has no upper bound; its draw (0xB9CB80) locks count*3 vertices (stride 0x28) of a fixed dynamic buffer (4096 vertices) and
# writes past it once the list is long -> access violation at 0xB9CD9B (crash 04/12 23:42, Typhoon, Community Allied, after many
# torpedoes / decoys under water; the long list also costs frame time = the stutter seen while submerged).
# Patch: the add function 0xB9E3F0 (only caller 0x873A6E, which stores the result; both remove paths test it for 0) returns 0 when
# the list already holds CAP rings. Code 28 bytes at .ultra+0x3D0 (VA 0x122F3D0), hook 6 bytes at 0xB9E3F0.
# Usage: splash_cap.ps1 [-Off] [-Cap 1024]  (game closed). Backup _ultra_tools\backup\pre_SPLASH_CAP_20261204\battlestationspacific.exe
param([switch]$Off, [int]$Cap = 1024, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestation' }) { throw 'close the game first' }
if ($Cap -lt 64 -or $Cap -gt 1300) { throw 'Cap must be 64..1300 (buffer holds 4096 vertices = 1365 rings)' }
$BK = "$(Split-Path $Exe)\_ultra_tools\backup\pre_SPLASH_CAP_20261204"
$b = [IO.File]::ReadAllBytes($Exe)
$pe = [BitConverter]::ToInt32($b, 0x3C); $ns = [BitConverter]::ToUInt16($b, $pe + 6); $opt = [BitConverter]::ToUInt16($b, $pe + 20); $ib = [BitConverter]::ToUInt32($b, $pe + 52)
$secs = for ($i = 0; $i -lt $ns; $i++) { $s = $pe + 24 + $opt + 40 * $i; [pscustomobject]@{ VA = $ib + [BitConverter]::ToUInt32($b, $s + 12); Raw = [BitConverter]::ToUInt32($b, $s + 20); RS = [BitConverter]::ToUInt32($b, $s + 16) } }
function Get-Off([uint32]$va, [int]$n) { foreach ($s in $secs) { if ($va -ge $s.VA -and $va + $n -le $s.VA + $s.RS) { return [int]($s.Raw + $va - $s.VA) } }; throw ('VA 0x{0:X} not in a raw section' -f $va) }
function Get-Hex([uint32]$va, [int]$n) { $o = Get-Off $va $n; -join ($b[$o..($o + $n - 1)] | % { $_.ToString('x2') }) }
function Set-Hex([uint32]$va, [string]$h) { $o = Get-Off $va ($h.Length / 2); for ($i = 0; $i -lt $h.Length / 2; $i++) { $b[$o + $i] = [Convert]::ToByte($h.Substring(2 * $i, 2), 16) } }
function LE([int64]$v) { -join ([BitConverter]::GetBytes([int32]$v) | % { $_.ToString('x2') }) }
$HOOK = 0xB9E3F0; $CAVE = 0x122F3D0; $ORIG = '56576a248bf9'
# cave: cmp dword [ecx+4FCh],Cap / jb +5 / xor eax,eax / ret 10h / push esi / push edi / push 24h / mov edi,ecx / jmp 0xB9E3F6
$code = '81b9fc040000' + (LE $Cap) + '7205' + '33c0' + 'c21000' + $ORIG + 'e9' + (LE (0xB9E3F6 - ($CAVE + 28)))
$HookBytes = 'e9' + (LE ($CAVE - ($HOOK + 5))) + '90'
if ($code.Length -ne 56) { throw "code length $($code.Length / 2)" }
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
$nowHook = Get-Hex $HOOK 6; $nowCave = Get-Hex $CAVE 28
if ($Off) {
    if ($nowHook -eq $ORIG) { "SPLASH_CAP not installed"; return }
    if ($nowHook -ne $HookBytes) { throw "hook bytes $nowHook unexpected" }
    Set-Hex $HOOK $ORIG; Set-Hex $CAVE ('00' * 28); [IO.File]::WriteAllBytes($Exe, $b); "SPLASH_CAP off: exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return }
if ($nowHook -eq $HookBytes -and $nowCave -eq $code) { "SPLASH_CAP already installed (MD5 $md5Old)"; return }
if ($nowHook -ne $ORIG) { throw "hook bytes $nowHook are not original" }
if ($nowCave -ne ('00' * 28) -and $nowCave -notmatch '^81b9fc040000') { throw "cave .ultra+0x3D0 not free: $nowCave" }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
Set-Hex $CAVE $code; Set-Hex $HOOK $HookBytes; [IO.File]::WriteAllBytes($Exe, $b)
if ((Get-Hex $HOOK 6) -ne $HookBytes -or (Get-Hex $CAVE 28) -ne $code) { throw 'verify failed' }
"SPLASH_CAP installed (cap $Cap rings, code at 0x{0:X} = file 0x{1:X}, hook {2}): exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)" -f $CAVE, (Get-Off $CAVE 4), $HookBytes
