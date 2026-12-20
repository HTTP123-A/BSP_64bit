$ErrorActionPreference = 'Stop'
$zip = 'C:\BSP\Battlestation Pacifics\MOD\BSPWoM_EoLM_v1.zip'
$dst = 'C:\BSP\Battlestation Pacifics\MOD\_WoM_setup'
$log = 'C:\BSP\Battlestation Pacifics\install_log.txt'
function L($m) { "[$(Get-Date -f 'yyyy-MM-dd HH:mm:ss')] $m" | Out-File $log -Append -Encoding utf8 }

if (Test-Path $dst) { if ((Get-ChildItem $dst -Force).Count -gt 0) { throw "$dst khong trong" } }
else { New-Item -ItemType Directory $dst | Out-Null; L "CREATED  $dst" }

# Expected sizes from the zip central directory
Add-Type -AssemblyName System.IO.Compression.FileSystem
$a = [IO.Compression.ZipFile]::OpenRead($zip)
$expected = @{}; foreach ($e in $a.Entries) { $expected[$e.FullName] = $e.Length }
$a.Dispose()

# Explorer zip handler (supports the compression method .NET/tar reject)
$sh = New-Object -ComObject Shell.Application
$sh.NameSpace($dst).CopyHere($sh.NameSpace($zip).Items(), 0x14)

$deadline = (Get-Date).AddMinutes(60)
do {
  Start-Sleep 10
  $done = $true
  foreach ($k in $expected.Keys) {
    $p = Join-Path $dst $k
    if (-not (Test-Path $p) -or (Get-Item $p).Length -ne $expected[$k]) { $done = $false; break }
  }
} until ($done -or (Get-Date) -gt $deadline)
Start-Sleep 5

foreach ($k in ($expected.Keys | Sort-Object)) {
  $p = Join-Path $dst $k
  $ok = (Test-Path $p) -and (Get-Item $p).Length -eq $expected[$k]
  L ("EXTRACT  {0}  ({1} bytes) {2}" -f $p, $expected[$k], $(if ($ok) { 'OK' } else { 'FAIL/INCOMPLETE' }))
  "{0}`t{1}" -f $k, $(if ($ok) { 'OK' } else { 'FAIL' })
}
