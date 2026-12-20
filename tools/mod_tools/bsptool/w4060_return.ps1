# w4060_return.ps1 - give win4060 back (10/12, user via coordinator): at -At (06:55) stop, kill game/native exe, remove every
# BSP* scheduled task (BSPWATCH2 too), delete GAME_LOCK, remove the n64run folder, write MACHINE_OFF_win4060.txt, check clean.
# Touches only D:\test on the machine. Start detached; log in MOD\pipeline\reports\w4060_return_<date>.log.
param([string]$At = '2026-12-10T06:55:00', [switch]$Now)
$ErrorActionPreference = 'Continue'
$tool = Split-Path -Parent $MyInvocation.MyCommand.Path
$mod = Split-Path -Parent (Split-Path -Parent $tool)
$pipe = Join-Path $mod 'pipeline'
$log = Join-Path $pipe ("reports\w4060_return_{0:yyyyMMdd}.log" -f (Get-Date))
function Say($t) { Add-Content -Path $log -Value ("{0:HH:mm:ss} {1}" -f (Get-Date), $t) -Encoding utf8 }
Say "armed for $At (pid $PID)"
if (-not $Now) { while ((Get-Date) -lt [datetime]$At) { Start-Sleep -Seconds 20 } }
Set-Content (Join-Path $pipe 'MACHINE_OFF_win4060.txt') "10/12 $(Get-Date -Format HH:mm) bsptool w4060_return: lent until 07:15, given back" -Encoding utf8
Say 'MACHINE_OFF written (pipeline stops giving work)'
. (Join-Path $mod 'analysis\automation\bspauto.ps1')
$ErrorActionPreference = 'Continue'
Set-BspTarget W4060 | Out-Null
$body = @'
$g = 'D:\test\Battlestations Pacific'
Get-CimInstance Win32_Process | Where-Object { $_.Name -match '^(battlestationspacific|bsp_hybrid|bsp_native64)' -and $_.ExecutablePath -and $_.ExecutablePath.StartsWith('D:\test\', 'OrdinalIgnoreCase') } | ForEach-Object { Stop-Process -Id $_.ProcessId -Force; "KILL $env:COMPUTERNAME pid $($_.ProcessId) $($_.Name) from $($_.ExecutablePath) (win4060 return)" }
Get-ScheduledTask -ErrorAction SilentlyContinue | Where-Object { $_.TaskName -like 'BSP*' } | ForEach-Object { Stop-ScheduledTask -TaskName $_.TaskName -ErrorAction SilentlyContinue; Unregister-ScheduledTask -TaskName $_.TaskName -Confirm:$false; "task removed $($_.TaskName)" }
foreach ($f in "$g\GAME_LOCK.txt", "$g\GAME_WANT.txt") { if (Test-Path $f) { Remove-Item $f -Force; "removed $f" } }
if (Test-Path 'D:\test\n64run') { Remove-Item 'D:\test\n64run' -Recurse -Force; 'removed D:\test\n64run' }
Start-Sleep 2
$left = @(Get-ScheduledTask -ErrorAction SilentlyContinue | Where-Object { $_.TaskName -like 'BSP*' }).Count
$gp = @(Get-Process -ErrorAction SilentlyContinue | Where-Object { $_.ProcessName -match '^(battlestationspacific|bsp_hybrid|bsp_native64)' }).Count
"CHECK tasks=$left game=$gp lock=$(Test-Path "$g\GAME_LOCK.txt")"
'@
for ($i = 0; $i -lt 3; $i++) {
    $out = Invoke-Bsp $body
    $out | ForEach-Object { Say "  $_" }
    if (($out -join ' ') -match 'CHECK tasks=0 game=0 lock=False') { Say 'win4060 clean, given back'; break }
    Say "not clean yet (try $($i + 1)); retry in 60 s"
    Start-Sleep -Seconds 60
}
