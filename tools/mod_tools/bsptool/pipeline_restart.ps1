# pipeline_restart.ps1 - restart supervisor + watcher safely: never while the watcher has a run_scenario.ps1 child
# (a laptop/LG game test holding the lock under PIPE-<pkg>; a new watcher would re-enter the same session).
# Killing during build/offline/ps_auto steps is fine: the spec stays in the inbox and is redone, a lock left by
# ps_auto is re-entered by the same session name.
param([int]$MaxMin = 240)
$ErrorActionPreference = 'Continue'
$tool = Split-Path -Parent $MyInvocation.MyCommand.Path
$pipe = Join-Path (Split-Path -Parent (Split-Path -Parent $tool)) 'pipeline'
$log = Join-Path $pipe ("reports\supervisor_{0:yyyyMMdd}.log" -f (Get-Date))
function Say($t) { Add-Content -Path $log -Value ("{0:HH:mm:ss} restart: {1}" -f (Get-Date), $t) -Encoding utf8 }
function Watchers { @(Get-CimInstance Win32_Process | Where-Object { $_.CommandLine -match 'bsptool\.py"?\s+pipeline\s+watch' }) }
function Tree($id) { Get-CimInstance Win32_Process -Filter "ParentProcessId=$id" | ForEach-Object { $_; Tree $_.ProcessId } }

$sj = Join-Path $pipe 'supervisor.json'
if (Test-Path $sj) {
    $old = (Get-Content $sj -Raw | ConvertFrom-Json).pid
    if ($old -and $old -ne $PID) { Stop-Process -Id $old -Force -ErrorAction SilentlyContinue; Say "old supervisor $old stopped" }
}
$t0 = Get-Date
while (((Get-Date) - $t0).TotalMinutes -lt $MaxMin) {
    $w = Watchers
    $busy = $w | ForEach-Object { Tree $_.ProcessId } | Where-Object { $_.CommandLine -match 'run_scenario\.ps1|BSP_LOCK_HOLD|\\scenarios\\|bsptool\.py.*(install|uninstall)' }
    # 09/12 14:58: a script scenario (shadow_all.ps1) and the uninstall after it were not seen -> killed 1 s after the
    # B13 scenario ended. The heartbeat 'running' list of the watcher counts too.
    try { if (@((Get-Content (Join-Path $pipe 'heartbeat.json') -Raw | ConvertFrom-Json).running_all).Count -gt 0) { $busy = $true } } catch {}
    if (-not $busy) {
        foreach ($p in $w) {
            $kids = @(Tree $p.ProcessId)
            Stop-Process -Id $p.ProcessId -Force -ErrorAction SilentlyContinue
            $kids | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }
            Say "watcher $($p.ProcessId) killed (+$($kids.Count) children, no game test running)"
        }
        $lk = Join-Path $pipe 'state\run.lock'
        if (Test-Path $lk) { Remove-Item $lk -Force; Say 'stale run.lock removed' }
        $r = Invoke-CimMethod -ClassName Win32_Process -MethodName Create -Arguments @{
            CommandLine = "powershell -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File `"$tool\pipeline_supervisor.ps1`""
            CurrentDirectory = $tool }
        Say "new supervisor rc $($r.ReturnValue) pid $($r.ProcessId)"
        exit 0
    }
    Start-Sleep -Seconds 3
}
Say "gave up after $MaxMin min (a game test was always running); old supervisor already stopped, watcher left running"
exit 1
