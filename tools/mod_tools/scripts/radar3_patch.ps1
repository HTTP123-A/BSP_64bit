# 2026-12-04 RADAR3: install / remove the third turning antenna (Note "radar_3") on top of RADAR_SPIN.
# Bytes come from radar3_build.py (hand-encoded, checked by capstone): python -I radar3_build.py x <json> [rpm3]
# Changes: 5 bytes at 0xCE14F9 (REGP tail -> jmp REG3), KRETU 0xCE1FD4 (-> UPD3), omega3 0xCE1FD8, "radar_3" 0xCE1FF0,
# code 202 B at .ultra+0x300 (VA 0x122F300). A ship needs radar_1 or radar_2 too for its radar_3 to turn.
# Usage: radar3_patch.ps1 [-Off]  (game closed). Backup _ultra_tools\backup\pre_RADAR3_20261204\battlestationspacific.exe
param([switch]$Off, [string]$Json = 'C:\BSP\Battlestation Pacifics\MOD\radar_build\radar3_patch.json',
      [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$BK = "$(Split-Path $Exe)\_ultra_tools\backup\pre_RADAR3_20261204"
$b = [IO.File]::ReadAllBytes($Exe)
$pe = [BitConverter]::ToInt32($b, 0x3C); $ns = [BitConverter]::ToUInt16($b, $pe + 6); $opt = [BitConverter]::ToUInt16($b, $pe + 20); $ib = [BitConverter]::ToUInt32($b, $pe + 52)
$secs = for ($i = 0; $i -lt $ns; $i++) { $s = $pe + 24 + $opt + 40 * $i; [pscustomobject]@{ Name = [Text.Encoding]::ASCII.GetString($b, $s, 8).Trim([char]0); VA = $ib + [BitConverter]::ToUInt32($b, $s + 12); VS = [BitConverter]::ToUInt32($b, $s + 8); Raw = [BitConverter]::ToUInt32($b, $s + 20); RS = [BitConverter]::ToUInt32($b, $s + 16) } }
function Get-Off([uint32]$va, [int]$n) { foreach ($s in $secs) { if ($va -ge $s.VA -and $va + $n -le $s.VA + $s.RS) { return [int]($s.Raw + $va - $s.VA) } }; throw ('VA 0x{0:X} not in a raw section' -f $va) }
function Get-Hex([uint32]$va, [int]$n) { $o = Get-Off $va $n; -join ($b[$o..($o + $n - 1)] | % { $_.ToString('x2') }) }
function Set-Hex([uint32]$va, [string]$h) { $o = Get-Off $va ($h.Length / 2); for ($i = 0; $i -lt $h.Length / 2; $i++) { $b[$o + $i] = [Convert]::ToByte($h.Substring(2 * $i, 2), 16) } }
$p = Get-Content $Json -Raw | ConvertFrom-Json
$parts = @(@($p.hook_r_va, $p.hook_r, $p.hook_r_orig), @($p.kretu_va, $p.kretu, $p.kretu_orig), @($p.kom3_va, $p.kom3, ('00' * ($p.kom3.Length / 2))),
    @($p.kstr3_va, $p.kstr3, ('00' * ($p.kstr3.Length / 2))), @($p.code_va, $p.code, ('00' * ($p.code.Length / 2))))
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
if ($Off) {
    foreach ($q in $parts) { $now = Get-Hex $q[0] ($q[1].Length / 2); if ($now -ne $q[1] -and $now -ne $q[2]) { throw ('0x{0:X}: unexpected bytes {1}' -f $q[0], $now) }; Set-Hex $q[0] $q[2] }
    [IO.File]::WriteAllBytes($Exe, $b); "RADAR3 off: exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return }
$state = foreach ($q in $parts) { $now = Get-Hex $q[0] ($q[1].Length / 2); if ($now -eq $q[1]) { 'new' } elseif ($now -eq $q[2]) { 'orig' } else { throw ('0x{0:X}: bytes {1} are neither original nor patched' -f $q[0], $now) } }
if (@($state | ? { $_ -eq 'orig' }).Count -eq 0) { "RADAR3 already installed (MD5 $md5Old)"; return }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
foreach ($q in $parts) { Set-Hex $q[0] $q[1] }
[IO.File]::WriteAllBytes($Exe, $b)
foreach ($q in $parts) { if ((Get-Hex $q[0] ($q[1].Length / 2)) -ne $q[1]) { throw 'verify failed' } }
"RADAR3 installed ($($secs.Count) sections, code at 0x{0:X} = file 0x{1:X}): exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)" -f $p.code_va, (Get-Off $p.code_va 4)
