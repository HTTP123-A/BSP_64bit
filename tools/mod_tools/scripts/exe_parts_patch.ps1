# Generic installer for hand-built exe patches (JSON from *_build.py: {"name", "parts": [{va, new, orig}]}).
# Every part must be either original or already patched; -Off puts the original bytes back.
# Usage: exe_parts_patch.ps1 -Json <file> [-Off]   (game closed). Backup: _ultra_tools\backup\pre_<NAME>_<date>\battlestationspacific.exe
param([Parameter(Mandatory)] [string]$Json, [switch]$Off,
      [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$p = Get-Content $Json -Raw | ConvertFrom-Json; $name = $p.name
$BK = "$(Split-Path $Exe)\_ultra_tools\backup\pre_$($name)_$(Get-Date -Format yyyyMMdd)"
$b = [IO.File]::ReadAllBytes($Exe)
$pe = [BitConverter]::ToInt32($b, 0x3C); $ns = [BitConverter]::ToUInt16($b, $pe + 6); $opt = [BitConverter]::ToUInt16($b, $pe + 20); $ib = [BitConverter]::ToUInt32($b, $pe + 52)
$secs = for ($i = 0; $i -lt $ns; $i++) { $s = $pe + 24 + $opt + 40 * $i; [pscustomobject]@{ VA = $ib + [BitConverter]::ToUInt32($b, $s + 12); Raw = [BitConverter]::ToUInt32($b, $s + 20); RS = [BitConverter]::ToUInt32($b, $s + 16) } }
function Get-Off([uint32]$va, [int]$n) { foreach ($s in $secs) { if ($va -ge $s.VA -and $va + $n -le $s.VA + $s.RS) { return [int]($s.Raw + $va - $s.VA) } }; throw ('VA 0x{0:X} not in a raw section' -f $va) }
function Get-HexAt([int]$o, [int]$n) { -join ($b[$o..($o + $n - 1)] | % { $_.ToString('x2') }) }
function Set-HexAt([int]$o, [string]$h) { for ($i = 0; $i -lt $h.Length / 2; $i++) { $b[$o + $i] = [Convert]::ToByte($h.Substring(2 * $i, 2), 16) } }
$parts = @(foreach ($q in $p.parts) { , @((Get-Off ([uint32]$q.va) ($q.new.Length / 2)), $q.new, $q.orig) })
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
$state = foreach ($q in $parts) { $now = Get-HexAt $q[0] ($q[1].Length / 2); if ($now -eq $q[1]) { 'new' } elseif ($now -eq $q[2]) { 'orig' } else { throw ('file 0x{0:X}: bytes are neither original nor patched' -f $q[0]) } }
if ($Off) {
    if (@($state | ? { $_ -eq 'new' }).Count -eq 0) { "$name not installed (MD5 $md5Old)"; return }
    foreach ($q in $parts) { Set-HexAt $q[0] $q[2] }
    [IO.File]::WriteAllBytes($Exe, $b); "$name off: exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return }
if (@($state | ? { $_ -eq 'orig' }).Count -eq 0) { "$name already installed (MD5 $md5Old)"; return }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
foreach ($q in $parts) { Set-HexAt $q[0] $q[1] }
[IO.File]::WriteAllBytes($Exe, $b)
$b = [IO.File]::ReadAllBytes($Exe)
foreach ($q in $parts) { if ((Get-HexAt $q[0] ($q[1].Length / 2)) -ne $q[1]) { throw 'verify failed' } }
"$name installed ($($parts.Count) parts): exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash); backup $BK"
