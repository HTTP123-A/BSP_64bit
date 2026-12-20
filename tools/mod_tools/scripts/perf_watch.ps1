# 2026-12-06 PERF: wait for the game, profile it until it exits (perf_sampler.cs, read-only), then write the report
# (perf_report.py). Output: MOD\analysis\perf\<yyyyMMdd_HHmmss>\ (raw files + report.md).
# Use: powershell -File perf_watch.ps1 [-WaitHours 3] [-MaxHours 4] [-Proc battlestation]
param([double]$WaitHours = 3, [double]$MaxHours = 4, [string]$Proc = 'battlestation')
$ErrorActionPreference = 'Stop'
if (-not ('PerfSampler' -as [type])) { Add-Type -Path "$PSScriptRoot\perf_sampler.cs" }
$t0 = Get-Date; "waiting for '$Proc*' (up to $WaitHours h) ..."
do { $p = Get-Process | Where-Object { $_.Name -like "$Proc*" } | Select-Object -First 1; if ($p) { break }; Start-Sleep -Seconds 2 } while (((Get-Date) - $t0).TotalHours -lt $WaitHours)
if (-not $p) { 'game not started'; return }
$dir = Join-Path ([IO.Path]::GetFullPath("$PSScriptRoot\..\..\analysis\perf")) (Get-Date -Format 'yyyyMMdd_HHmmss')
"[$(Get-Date -Format HH:mm:ss)] profiling pid $($p.Id) -> $dir"
[PerfSampler]::Run($p.Id, $dir, $MaxHours)
"[$(Get-Date -Format HH:mm:ss)] game exited, writing report"
if (Test-Path "$PSScriptRoot\perf_report.py") { py "$PSScriptRoot\perf_report.py" $dir }
