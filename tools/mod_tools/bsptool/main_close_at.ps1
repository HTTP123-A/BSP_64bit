# main_close_at.ps1 - close the main PC for game tests at -At: MAIN_ENABLED.txt -> MAIN_ENABLED_<stamp>_closed.txt
# (main_allowed refuses main from then on; main_input_guard exits). A test game still running then is killed.
param([string]$At = '2026-12-10T15:55:00')
$pipe = Join-Path (Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path))) 'pipeline'
$log = Join-Path $pipe ("reports\main_guard_{0:yyyyMMdd}.log" -f (Get-Date))
function Say($t) { Add-Content -Path $log -Value ("{0:HH:mm:ss} {1}" -f (Get-Date), $t) -Encoding utf8 }
Say "main close armed for $At (pid $PID)"
while ((Get-Date) -lt [datetime]$At) { Start-Sleep -Seconds 15 }
$g = Join-Path $pipe 'MAIN_ENABLED.txt'
if (Test-Path $g) { Rename-Item $g ("MAIN_ENABLED_{0:yyyyMMdd_HHmm}_closed.txt" -f (Get-Date)); Say 'main closed (gate renamed)' }
Start-Sleep 60   # a run that started just before may still be up: the window is over
# only a PIPELINE game (main GAME_LOCK held by PIPE-...): never the user's own game
$lock = 'C:\BSP\Battlestation Pacifics\MOD\analysis\GAME_LOCK.txt'
if (-not ((Test-Path $lock) -and ((Get-Content $lock -TotalCount 1) -like 'PIPE-*'))) { Say 'closing: no pipeline lock on main, nothing killed'; exit 0 }
@(Get-CimInstance Win32_Process -ErrorAction SilentlyContinue | Where-Object { $_.Name -match '^(battlestationspacific|bsp_hybrid|bsp_native64)' -and $_.ExecutablePath -and $_.ExecutablePath.StartsWith('C:\BSP\Battlestation Pacifics\MOD\', 'OrdinalIgnoreCase') -and -not $_.ExecutablePath.StartsWith('C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game\', 'OrdinalIgnoreCase') }) |
    ForEach-Object { Stop-Process -Id $_.ProcessId -Force; Say "KILL $env:COMPUTERNAME pid $($_.ProcessId) $($_.Name) from $($_.ExecutablePath) (main window closed)" }
