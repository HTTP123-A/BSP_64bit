# Sampling profiler for battlestationspacific.exe (32-bit), read-only: every ~1 ms suspends each busy game thread for a moment,
# reads its EIP (Wow64GetThreadContext), resumes it. No debugger, no code change. Output: hottest 4 KB pages / 64-byte buckets
# per thread, so the hot engine functions can be found and rewritten (SSE, worker thread).
# Use: play a heavy scene, then run:  powershell -File perf_sample.ps1 [-Seconds 30] [-IntervalMs 1]
param([int]$Seconds = 30, [int]$IntervalMs = 1, [string]$Out = "$PSScriptRoot\..\..\analysis\perf_sample.txt")
$src = @'
using System; using System.Collections.Generic; using System.Diagnostics; using System.Runtime.InteropServices; using System.Linq;
public static class PerfSample {
  [DllImport("kernel32")] static extern IntPtr OpenThread(int acc, bool inh, int tid);
  [DllImport("kernel32")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32")] static extern bool Wow64GetThreadContext(IntPtr h, byte[] ctx);
  [DllImport("kernel32")] static extern uint Wow64SuspendThread(IntPtr h);
  [DllImport("kernel32")] static extern uint ResumeThread(IntPtr h);
  [DllImport("winmm")] static extern uint timeBeginPeriod(uint p);
  [DllImport("winmm")] static extern uint timeEndPeriod(uint p);
  public static string Run(int pid, int seconds, int intervalMs) {
    var p = Process.GetProcessById(pid); var hs = new Dictionary<int, IntPtr>(); var cpu0 = new Dictionary<int, TimeSpan>();
    foreach (ProcessThread t in p.Threads) { var h = OpenThread(0x004A, false, t.Id); if (h != IntPtr.Zero) { hs[t.Id] = h; try { cpu0[t.Id] = t.TotalProcessorTime; } catch { } } }
    var hist = new Dictionary<int, Dictionary<uint, int>>(); var tot = new Dictionary<int, int>(); var ctx = new byte[0x2CC];
    timeBeginPeriod(1); var sw = Stopwatch.StartNew(); int rounds = 0;
    while (sw.Elapsed.TotalSeconds < seconds) {
      foreach (var kv in hs) {
        if (Wow64SuspendThread(kv.Value) == 0xFFFFFFFF) continue;
        BitConverter.GetBytes(0x00010001).CopyTo(ctx, 0);
        if (Wow64GetThreadContext(kv.Value, ctx)) { uint eip = BitConverter.ToUInt32(ctx, 0xB8);
          Dictionary<uint, int> d; if (!hist.TryGetValue(kv.Key, out d)) hist[kv.Key] = d = new Dictionary<uint, int>();
          uint k = eip & 0xFFFFFFC0; int n; d.TryGetValue(k, out n); d[k] = n + 1; int m; tot.TryGetValue(kv.Key, out m); tot[kv.Key] = m + 1; }
        ResumeThread(kv.Value);
      }
      rounds++; System.Threading.Thread.Sleep(intervalMs);
    }
    timeEndPeriod(1);
    var sb = new System.Text.StringBuilder(); p.Refresh();
    var cpu = new Dictionary<int, double>();
    foreach (ProcessThread t in p.Threads) { TimeSpan a; if (cpu0.TryGetValue(t.Id, out a)) try { cpu[t.Id] = (t.TotalProcessorTime - a).TotalSeconds; } catch { } }
    sb.AppendFormat("{0} rounds in {1:F1} s\r\n", rounds, sw.Elapsed.TotalSeconds);
    foreach (var tid in cpu.OrderByDescending(x => x.Value).Take(6).Select(x => x.Key)) {
      if (!hist.ContainsKey(tid)) continue; var d = hist[tid]; int n = tot[tid];
      sb.AppendFormat("== thread {0}: CPU {1:F1} s of {2:F1} s, {3} samples\r\n", tid, cpu[tid], sw.Elapsed.TotalSeconds, n);
      sb.AppendLine("  pages (4 KB):");
      foreach (var g in d.GroupBy(x => x.Key & 0xFFFFF000).Select(g => new { k = g.Key, c = g.Sum(x => x.Value) }).OrderByDescending(x => x.c).Take(25))
        sb.AppendFormat("    {0:X8}  {1,6:F2} %\r\n", g.k, 100.0 * g.c / n);
      sb.AppendLine("  buckets (64 B):");
      foreach (var x in d.OrderByDescending(x => x.Value).Take(40)) sb.AppendFormat("    {0:X8}  {1,6:F2} %\r\n", x.Key, 100.0 * x.Value / n);
    }
    foreach (var h in hs.Values) CloseHandle(h);
    return sb.ToString();
  }
}
'@
Add-Type -TypeDefinition $src -ReferencedAssemblies System.Core
$p = Get-Process | Where-Object { $_.Name -like 'battlestation*' } | Select-Object -First 1
if (-not $p) { throw 'game is not running' }
$res = [PerfSample]::Run($p.Id, $Seconds, $IntervalMs)
"[$(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')] pid $($p.Id)`r`n$res" | Out-File -FilePath $Out -Append -Encoding utf8
$res
