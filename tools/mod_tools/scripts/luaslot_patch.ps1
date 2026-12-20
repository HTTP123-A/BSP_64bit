# 2026-12-05 LUASLOT_C: lift the 50-slot limit of the engine's Lua stack tracker (crash 0xB66EB0 / 0xB66A20, e.g. Perry
# at Palawan). Bytes come from luaslot_build.py (hand-encoded, checked by capstone):
#   python luaslot_build.py <json>     (listing: MOD\luaslot_build\luaslot_listing.txt)
# Changes: 12 inline "add to slot" sites in 0xB669F1..0xB678D6 -> call ADD; 0xB66DE0 (remove) -> jmp REMOVE;
# constructors 0xB66BD0 / 0xB66C00 -> RELEASE first; code 704 B at .ultra+0x4A0 (VA 0x122F4A0);
# .ultra VirtualSize 0x1000 -> 0x22000 and SizeOfImage 0xE30000 -> 0xE51000 (zeroed pool of 16 x 340-slot blocks + stats).
# Usage: luaslot_patch.ps1 [-Off]  (game closed). Backup _ultra_tools\backup\pre_LUASLOT_C_20261205\battlestationspacific.exe
param([switch]$Off, [string]$Json = 'C:\BSP\Battlestation Pacifics\MOD\luaslot_build\luaslot_patch.json',
      [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$BK = "$(Split-Path $Exe)\_ultra_tools\backup\pre_LUASLOT_C_20261205"
$b = [IO.File]::ReadAllBytes($Exe)
$pe = [BitConverter]::ToInt32($b, 0x3C); $ns = [BitConverter]::ToUInt16($b, $pe + 6); $opt = [BitConverter]::ToUInt16($b, $pe + 20); $ib = [BitConverter]::ToUInt32($b, $pe + 52)
$secs = for ($i = 0; $i -lt $ns; $i++) { $s = $pe + 24 + $opt + 40 * $i; [pscustomobject]@{ VA = $ib + [BitConverter]::ToUInt32($b, $s + 12); Raw = [BitConverter]::ToUInt32($b, $s + 20); RS = [BitConverter]::ToUInt32($b, $s + 16) } }
function Get-Off([uint32]$va, [int]$n) { foreach ($s in $secs) { if ($va -ge $s.VA -and $va + $n -le $s.VA + $s.RS) { return [int]($s.Raw + $va - $s.VA) } }; throw ('VA 0x{0:X} not in a raw section' -f $va) }
function Get-HexAt([int]$o, [int]$n) { -join ($b[$o..($o + $n - 1)] | % { $_.ToString('x2') }) }
function Set-HexAt([int]$o, [string]$h) { for ($i = 0; $i -lt $h.Length / 2; $i++) { $b[$o + $i] = [Convert]::ToByte($h.Substring(2 * $i, 2), 16) } }
function Get-D32Hex([uint32]$v) { -join ([BitConverter]::GetBytes($v) | % { $_.ToString('x2') }) }
$p = Get-Content $Json -Raw | ConvertFrom-Json
# every part as (file offset, new hex, original hex); header dwords included
$parts = @(foreach ($q in $p.parts) { , @((Get-Off ([uint32]$q.va) ($q.new.Length / 2)), $q.new, $q.orig) })
$parts += , @([int]$p.hdr.vs_off, (Get-D32Hex $p.hdr.vs_new), (Get-D32Hex $p.hdr.vs_orig))
$parts += , @([int]$p.hdr.soi_off, (Get-D32Hex $p.hdr.soi_new), (Get-D32Hex $p.hdr.soi_orig))
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
$state = foreach ($q in $parts) { $now = Get-HexAt $q[0] ($q[1].Length / 2); if ($now -eq $q[1]) { 'new' } elseif ($now -eq $q[2]) { 'orig' } else { throw ('file 0x{0:X}: bytes {1} are neither original nor patched' -f $q[0], $now) } }
if ($Off) {
    if (@($state | ? { $_ -eq 'new' }).Count -eq 0) { "LUASLOT_C not installed (MD5 $md5Old)"; return }
    foreach ($q in $parts) { Set-HexAt $q[0] $q[2] }
    [IO.File]::WriteAllBytes($Exe, $b); "LUASLOT_C off: exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return }
if (@($state | ? { $_ -eq 'orig' }).Count -eq 0) { "LUASLOT_C already installed (MD5 $md5Old)"; return }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
foreach ($q in $parts) { Set-HexAt $q[0] $q[1] }
[IO.File]::WriteAllBytes($Exe, $b)
$b = [IO.File]::ReadAllBytes($Exe)
foreach ($q in $parts) { if ((Get-HexAt $q[0] ($q[1].Length / 2)) -ne $q[1]) { throw 'verify failed' } }
"LUASLOT_C installed ($($parts.Count) parts): exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)"
