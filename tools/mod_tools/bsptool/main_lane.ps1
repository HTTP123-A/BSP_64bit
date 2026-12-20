# main_lane.ps1 - 10/12 15:05: the watcher (started 06:53) keeps old code while it holds the laptop night soak, so the
# specs for the main PC run through pipeline_lane.py (own process, current code), one at a time, until the main window
# closes (MAIN_ENABLED.txt gone). Specs: inbox\*_main.json with "machines": ["main"].
$tool = Split-Path -Parent $MyInvocation.MyCommand.Path
$pipe = Join-Path (Split-Path -Parent (Split-Path -Parent $tool)) 'pipeline'
$log = Join-Path $pipe ("reports\main_lane_{0:yyyyMMdd}.log" -f (Get-Date))
function Say($t) { Add-Content -Path $log -Value ("{0:HH:mm:ss} {1}" -f (Get-Date), $t) -Encoding utf8 }
Say "main lane pid $PID start"
while (Test-Path (Join-Path $pipe 'MAIN_ENABLED.txt')) {
    # pipeline\inbox_main\: the old watcher does not scan it (it refused a main game_dir spec with its old checks)
    $im = Join-Path $pipe 'inbox_main'
    New-Item -ItemType Directory -Force $im | Out-Null
    $specs = @(Get-ChildItem $im -Filter '*.json' | Sort-Object { -[int]((Get-Content $_.FullName -Raw | ConvertFrom-Json).priority) })
    if (-not $specs.Count) { Start-Sleep 10; continue }
    # one main game at a time: wait while any pipeline_lane.py runs (e.g. a lane started by an older main_lane)
    if (Get-CimInstance Win32_Process -Filter "Name='python.exe' OR Name='py.exe'" | Where-Object { $_.CommandLine -match 'pipeline_lane\.py' }) { Start-Sleep 10; continue }
    # 11/12: the input guard exits with the gate (13:08) and nobody restarted it when the gate reopened (14:11):
    # no main game without the guard
    if (-not (Get-CimInstance Win32_Process -Filter "Name='powershell.exe'" | Where-Object { $_.CommandLine -match 'main_input_guard\.ps1' })) {
        Start-Process powershell -WindowStyle Hidden -ArgumentList '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ('"' + (Join-Path $tool 'main_input_guard.ps1') + '"')
        Say 'input guard was not running: started'; Start-Sleep 5; continue
    }
    $s = $specs[0]
    Say "run $($s.Name)"
    $out = & py -3 (Join-Path $tool 'pipeline_lane.py') $s.FullName 2>&1 | Out-String
    Say ("  " + (($out -split "`n" | Where-Object { $_ -match 'PASSED|FAILED|waiting|refused|error' } | Select-Object -Last 3) -join ' | '))
    if ($out -match 'waiting') { Start-Sleep 60 }
}
Say 'main closed: lane exits'

