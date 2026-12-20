# pipeline_supervisor.ps1 - keeps "bsptool pipeline watch" alive, not tied to any Claude session.
# Start detached (survives the session that launched it):
#   Invoke-CimMethod -ClassName Win32_Process -MethodName Create -Arguments @{
#     CommandLine = 'powershell -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "<this file>"' }
# Stop: create MOD\pipeline\STOP_SUPERVISOR.txt (it exits after the current watch is stopped between passes),
#       or kill the supervisor pid written in MOD\pipeline\supervisor.json.
# Restarts the watcher when it exits, and kills+restarts it when its heartbeat is older than -HangSec
# (a pass that sits in a game test beats on every log line; 1 h of silence = hung).
param([int]$Interval = 60, [int]$HangSec = 3600, [int]$RestartDelay = 2)   # 09/12 14:20: was 30 s (idle machines per deploy)
$ErrorActionPreference = 'Continue'
$tool = Split-Path -Parent $MyInvocation.MyCommand.Path
$mod = Split-Path -Parent (Split-Path -Parent $tool)
$pipe = Join-Path $mod 'pipeline'
$log = Join-Path $pipe ("reports\supervisor_{0:yyyyMMdd}.log" -f (Get-Date))
$stop = Join-Path $pipe 'STOP_SUPERVISOR.txt'
$hbFile = Join-Path $pipe 'heartbeat.json'
New-Item -ItemType Directory -Force (Split-Path $log) | Out-Null
# started via Win32_Process.Create the env has no APPDATA/LOCALAPPDATA/USERPROFILE -> python loses the user
# site-packages (unicorn ...). Fill them from the shell folders (bsppipeline.fix_user_env does the same).
$fill = @{ APPDATA = 'ApplicationData'; LOCALAPPDATA = 'LocalApplicationData'; USERPROFILE = 'UserProfile' }
foreach ($k in $fill.Keys) {
    if (-not [Environment]::GetEnvironmentVariable($k)) {
        [Environment]::SetEnvironmentVariable($k, [Environment]::GetFolderPath($fill[$k]), 'Process')
    }
}
if ($env:TEMP -notlike "$env:LOCALAPPDATA*") { $env:TEMP = $env:TMP = Join-Path $env:LOCALAPPDATA 'Temp' }
function Say($t) { Add-Content -Path $log -Value ("{0:HH:mm:ss} {1}" -f (Get-Date), $t) -Encoding utf8 }

$mtx = New-Object System.Threading.Mutex($false, 'Global\BSP_PIPELINE_SUPERVISOR')
try { $own = $mtx.WaitOne(0) } catch [System.Threading.AbandonedMutexException] { $own = $true }   # previous one was killed
if (-not $own) { Say "another supervisor is running; exit"; exit 0 }
@{ pid = $PID; started = (Get-Date).ToString('s'); log = $log } | ConvertTo-Json | Set-Content (Join-Path $pipe 'supervisor.json') -Encoding utf8
Say "supervisor pid $PID start (interval $Interval s, hang $HangSec s)"

function Find-Watch {
    Get-CimInstance Win32_Process -Filter "Name='python.exe' OR Name='py.exe' OR Name='pythonw.exe'" |
        Where-Object { $_.CommandLine -match 'bsptool\.py"?\s+pipeline\s+watch' }
}
function HbAge {
    # seconds of "no sign of life": the beat thread writes 'time' every 60 s; a hung pass shows as
    # - a running step past its limit + 30 min (sh() kills at the limit, so it should have ended), or
    # - no running step and no progress (log line) for longer than -HangSec, or
    # - the beat itself old (thread/process frozen)
    try {
        $h = Get-Content $hbFile -Raw | ConvertFrom-Json
        $now = Get-Date
        $beat = ($now - [datetime]$h.time).TotalSeconds
        if ($beat -gt 600) { return $beat }
        if ($h.running) {
            $lim = if ($h.running.limit_min) { [int]$h.running.limit_min } else { 120 }
            $over = ($now - [datetime]$h.running.since).TotalSeconds - ($lim + 30) * 60
            return $(if ($over -gt 0) { $HangSec + $over } else { 0 })
        }
        if ($h.progress) { return ($now - [datetime]$h.progress).TotalSeconds }
        return $beat
    } catch { return 1e9 }
}

$proc = $null
try {
    while (-not (Test-Path $stop)) {
        $w = @(Find-Watch)
        if (-not $proc -and $w.Count -gt 0) {
            # a watcher started by someone else: adopt it (do not run two)
            $proc = Get-Process -Id $w[0].ProcessId -ErrorAction SilentlyContinue
            if ($proc) { Say "adopted running watcher pid $($proc.Id)" }
        }
        if ($proc -and $proc.HasExited) {
            Say "watcher pid $($proc.Id) exited (code $($proc.ExitCode)); restart in $RestartDelay s"
            $proc = $null
            Start-Sleep -Seconds $RestartDelay
            continue
        }
        if ($proc -and (HbAge) -gt $HangSec) {
            $runlock = Join-Path $pipe 'state\run.lock'
            Say "watcher pid $($proc.Id) heartbeat $([int](HbAge)) s old -> hung; kill (run.lock: $(Test-Path $runlock))"
            Get-CimInstance Win32_Process -Filter "ParentProcessId=$($proc.Id)" | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }
            Stop-Process -Id $proc.Id -Force -ErrorAction SilentlyContinue
            $proc = $null
            continue
        }
        if (-not $proc) {
            $out = Join-Path $pipe ("reports\watch_stdout_{0:yyyyMMdd_HHmm}.log" -f (Get-Date))
            $proc = Start-Process -FilePath 'py' -ArgumentList @('-3', "`"$tool\bsptool.py`"", 'pipeline', 'watch') `
                -WorkingDirectory $tool -WindowStyle Hidden -PassThru `
                -RedirectStandardOutput $out -RedirectStandardError ($out -replace '\.log$', '.err')
            Say "started watcher pid $($proc.Id) (stdout $out)"
        }
        # 09/12: the progress page publisher (publish_progress.ps1) is kept alive too: publish.json older than 15 min
        $pubHb = Join-Path $mod 'analysis\dash\publish.json'
        $pubAge = try { ((Get-Date) - [datetime]((Get-Content $pubHb -Raw | ConvertFrom-Json).time)).TotalSeconds } catch { 1e9 }
        if ($pubAge -gt 900 -and -not (Test-Path (Join-Path $tool 'STOP_PUBLISH.txt'))) {
            $pp = Start-Process -FilePath 'powershell' -ArgumentList @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-WindowStyle', 'Hidden',
                '-File', "`"$tool\publish_progress.ps1`"") -WorkingDirectory $tool -WindowStyle Hidden -PassThru
            Say "progress publisher heartbeat $([int]$pubAge) s old -> started pid $($pp.Id)"
        }
        # 09/12 14:20: wake as soon as the watcher exits (was a fixed sleep: up to 60 s of idle machines per deploy)
        if ($proc -and -not $proc.HasExited) { [void]$proc.WaitForExit($Interval * 1000) } else { Start-Sleep -Seconds $Interval }
    }
    Say "STOP_SUPERVISOR.txt found; supervisor exits (watcher left running: $([bool]($proc -and -not $proc.HasExited)))"
} finally {
    $mtx.ReleaseMutex()
}
