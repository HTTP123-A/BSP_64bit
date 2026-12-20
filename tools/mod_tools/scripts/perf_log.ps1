param([string]$Label = 'run', [int]$WaitMinutes = 60, [double]$Interval = 1.0)
# Waits for battlestationspacific.exe, then logs once per $Interval s until it exits:
# process CPU (% of one core), busiest thread (% of one core) = main-thread bound indicator,
# working set / private / virtual MB (32-bit limit ~4096 virtual), GPU util + VRAM from nvidia-smi,
# or on AMD / Intel (no nvidia-smi) from the Windows GPU counters of this process (memory = dedicated + shared).
$outDir = 'C:\BSP\Battlestation Pacifics\MOD\perf_logs'; New-Item -ItemType Directory -Force $outDir | Out-Null
$csv = Join-Path $outDir ("{0:yyyyMMdd_HHmm}_{1}.csv" -f (Get-Date), $Label)
$deadline = (Get-Date).AddMinutes($WaitMinutes)
while (-not ($p = Get-Process battlestationspacific -ErrorAction SilentlyContinue | select -First 1)) { if ((Get-Date) -gt $deadline) { "game not started within $WaitMinutes min"; exit 1 }; Start-Sleep 2 }
"logging PID $($p.Id) -> $csv"
'time,cpu_pct_one_core,top_thread_pct,threads_over_50,ws_mb,private_mb,virtual_mb,gpu_util,gpu_mem_mb' | Out-File $csv -Encoding utf8
$prevT = @{}; $prevTotal = $p.TotalProcessorTime; $prevWall = Get-Date
$nv = [bool](Get-Command nvidia-smi -ErrorAction SilentlyContinue)
if (-not $nv) { "no nvidia-smi: GPU from Windows counters (3D engine % of this process, its dedicated + shared GPU memory)" }
while (-not $p.HasExited) {
    $gw = $null
    if ($nv) { Start-Sleep -Milliseconds ([int]($Interval * 1000)) }
    else {
        # Get-Counter itself waits one sample interval, so it replaces the sleep (AMD / Intel / any WDDM GPU)
        $pid0 = $p.Id
        try {
            $cs = (Get-Counter -Counter "\GPU Engine(pid_$($pid0)_*engtype_3D)\Utilization Percentage", "\GPU Process Memory(pid_$($pid0)_*)\Dedicated Usage", "\GPU Process Memory(pid_$($pid0)_*)\Shared Usage" -SampleInterval ([Math]::Max(1, [int]$Interval)) -MaxSamples 1 -ErrorAction Stop).CounterSamples
            $u = ($cs | Where-Object { $_.Path -like '*utilization percentage' } | Measure-Object CookedValue -Sum).Sum
            $mem = ($cs | Where-Object { $_.Path -like '*usage' } | Measure-Object CookedValue -Sum).Sum / 1MB
            $gw = @([Math]::Round($u), [Math]::Round($mem))
        } catch { Start-Sleep -Milliseconds ([int]($Interval * 1000)) }
    }
    try { $p.Refresh() } catch { break }; if ($p.HasExited) { break }
    $now = Get-Date; $dt = ($now - $prevWall).TotalSeconds; $prevWall = $now
    $tot = $p.TotalProcessorTime; $cpu = ($tot - $prevTotal).TotalSeconds / $dt * 100; $prevTotal = $tot
    $top = 0; $busy = 0; $cur = @{}
    foreach ($t in $p.Threads) { try { $v = $t.TotalProcessorTime.TotalSeconds; $cur[$t.Id] = $v; if ($prevT.ContainsKey($t.Id)) { $pc = ($v - $prevT[$t.Id]) / $dt * 100; if ($pc -gt $top) { $top = $pc }; if ($pc -gt 50) { $busy++ } } } catch {} }
    $prevT = $cur
    $g = if ($nv) { (& nvidia-smi --query-gpu=utilization.gpu,memory.used --format=csv,noheader,nounits 2>$null) -split ',\s*' } elseif ($gw) { $gw } else { @('', '') }
    [string]::Format([Globalization.CultureInfo]::InvariantCulture, "{0:HH:mm:ss},{1:F0},{2:F0},{3},{4:F0},{5:F0},{6:F0},{7},{8}", $now, $cpu, $top, $busy, ($p.WorkingSet64 / 1MB), ($p.PrivateMemorySize64 / 1MB), ($p.VirtualMemorySize64 / 1MB), $g[0], $g[1]) | Out-File $csv -Append -Encoding utf8
}
"game exited; rows: $((Get-Content $csv).Count - 1) -> $csv"

