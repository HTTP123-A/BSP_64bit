# Hardware read/write breakpoint tracer for battlestationspacific.exe (32-bit) - read-only diagnosis.
# Attaches as a debugger, puts DR0..DR3 on the given addresses (4 bytes, read/write), logs every EIP that touches them,
# then removes the breakpoints and detaches (the game keeps running).
# Default: planeglobals singleton ([0xF87440]) + 0x210 (Dynamics.Ceiling) and + 0x214 (CeilingForce).
# Use: start a mission, fly a plane (climb high), then run:  powershell -File hwbp_trace.ps1 [-Seconds 60]
# -BasePtr 0 = the -Offsets are absolute addresses (ceil_scan.ps1 uses this).
param([int]$Seconds = 60, [string[]]$Offsets = @('0x210', '0x214'), [string]$BasePtr = '0xF87440',
      [string]$Out = "$PSScriptRoot\..\..\analysis\hwbp_trace.txt")
$src = @'
using System; using System.Collections.Generic; using System.Diagnostics; using System.Runtime.InteropServices;
public static class HwBp3 {
  [DllImport("kernel32")] static extern bool DebugActiveProcess(int pid);
  [DllImport("kernel32")] static extern bool DebugActiveProcessStop(int pid);
  [DllImport("kernel32")] static extern bool DebugSetProcessKillOnExit(bool k);
  [DllImport("kernel32")] static extern bool WaitForDebugEvent(byte[] ev, int ms);
  [DllImport("kernel32")] static extern bool ContinueDebugEvent(int pid, int tid, uint status);
  [DllImport("kernel32")] static extern IntPtr OpenThread(int acc, bool inh, int tid);
  [DllImport("kernel32")] static extern IntPtr OpenProcess(int acc, bool inh, int pid);
  [DllImport("kernel32")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32")] static extern bool Wow64GetThreadContext(IntPtr h, byte[] ctx);
  [DllImport("kernel32")] static extern bool Wow64SetThreadContext(IntPtr h, byte[] ctx);
  [DllImport("kernel32")] static extern uint SuspendThread(IntPtr h);
  [DllImport("kernel32")] static extern uint ResumeThread(IntPtr h);
  [DllImport("kernel32")] static extern bool ReadProcessMemory(IntPtr p, IntPtr a, byte[] b, int n, out IntPtr r);
  const int CTX = 0x2CC, FL = 0x00010011; // WOW64 CONTROL | DEBUG_REGISTERS
  static void SetDr(int tid, uint[] a) {
    IntPtr h = OpenThread(0x1FFFFF, false, tid); if (h == IntPtr.Zero) return;
    SuspendThread(h); var c = new byte[CTX]; BitConverter.GetBytes(FL).CopyTo(c, 0);
    if (Wow64GetThreadContext(h, c)) {
      uint dr7 = 0;
      for (int i = 0; i < 4; i++) { uint v = i < a.Length ? a[i] : 0; BitConverter.GetBytes(v).CopyTo(c, 4 + 4 * i);
        if (v != 0) dr7 |= (1u << (2 * i)) | (0xFu << (16 + 4 * i)); } // local enable, RW=11 LEN=11
      BitConverter.GetBytes(0u).CopyTo(c, 20); BitConverter.GetBytes(dr7).CopyTo(c, 24);
      Wow64SetThreadContext(h, c); }
    ResumeThread(h); CloseHandle(h);
  }
  public static string Run(int pid, uint basePtr, uint[] offs, int seconds) {
    uint bas = 0;
    if (basePtr != 0) { IntPtr ph = OpenProcess(0x0410, false, pid); var buf = new byte[4]; IntPtr r;
      if (!ReadProcessMemory(ph, (IntPtr)basePtr, buf, 4, out r)) return "cannot read base pointer";
      CloseHandle(ph); bas = BitConverter.ToUInt32(buf, 0); if (bas == 0) return "base pointer is 0 (no plane globals yet)"; }
    var addrs = new List<uint>(); foreach (var o in offs) addrs.Add(bas + o); var a = addrs.ToArray();
    if (!DebugActiveProcess(pid)) return "DebugActiveProcess failed " + Marshal.GetLastWin32Error();
    DebugSetProcessKillOnExit(false);
    var hits = new Dictionary<string, int>(); var ev = new byte[0x100]; var sw = Stopwatch.StartNew(); bool armed = false;
    while (sw.Elapsed.TotalSeconds < seconds) {
      if (!WaitForDebugEvent(ev, 200)) { if (!armed) { foreach (ProcessThread t in Process.GetProcessById(pid).Threads) SetDr(t.Id, a); armed = true; } continue; }
      int code = BitConverter.ToInt32(ev, 0), epid = BitConverter.ToInt32(ev, 4), tid = BitConverter.ToInt32(ev, 8); uint st = 0x00010002; // DBG_CONTINUE
      if (code == 2) SetDr(tid, a); // CREATE_THREAD
      if (code == 1) { uint ex = BitConverter.ToUInt32(ev, 12 + (IntPtr.Size == 8 ? 4 : 0)); // EXCEPTION_RECORD after 3 ints (+pad on x64)
        if (ex == 0x80000004 || ex == 0x4000001E) { // single step (WOW64 variant too)
          IntPtr h = OpenThread(0x1FFFFF, false, tid); var c = new byte[CTX]; BitConverter.GetBytes(FL).CopyTo(c, 0);
          if (Wow64GetThreadContext(h, c)) { uint dr6 = BitConverter.ToUInt32(c, 20), eip = BitConverter.ToUInt32(c, 0xB8);
            string k = string.Format("{0:X8} dr6={1:X}", eip, dr6 & 0xF); int n; hits.TryGetValue(k, out n); hits[k] = n + 1;
            BitConverter.GetBytes(0u).CopyTo(c, 20); Wow64SetThreadContext(h, c); }
          CloseHandle(h); }
        else if (ex != 0x80000003 && ex != 0x4000001F) st = 0x80010001; // DBG_EXCEPTION_NOT_HANDLED
      }
      if (code == 5) break; // EXIT_PROCESS
      ContinueDebugEvent(epid, tid, st);
    }
    foreach (ProcessThread t in Process.GetProcessById(pid).Threads) SetDr(t.Id, new uint[0]);
    // 2026-12-06: drain debug events queued before the breakpoints were cleared; a pending single-step left at detach
    // reached the game as an unhandled 0x80000004 and killed it.
    var sw2 = Stopwatch.StartNew();
    while (sw2.ElapsedMilliseconds < 1000) { if (!WaitForDebugEvent(ev, 100)) continue;
      int c2 = BitConverter.ToInt32(ev, 0), p2 = BitConverter.ToInt32(ev, 4), t2 = BitConverter.ToInt32(ev, 8); uint s2 = 0x00010002;
      if (c2 == 1) { uint ex2 = BitConverter.ToUInt32(ev, 12 + (IntPtr.Size == 8 ? 4 : 0)); if (ex2 != 0x80000004 && ex2 != 0x4000001E && ex2 != 0x80000003 && ex2 != 0x4000001F) s2 = 0x80010001; }
      ContinueDebugEvent(p2, t2, s2); }
    DebugActiveProcessStop(pid);
    var sb = new System.Text.StringBuilder(); sb.AppendFormat("base {0:X8}; watched", bas); foreach (var x in a) sb.AppendFormat(" {0:X8}", x); sb.AppendLine();
    sb.AppendLine("EIP after access (instruction is just before it), dr6 bit = which address, count:");
    foreach (var kv in hits) sb.AppendLine(kv.Key + "  x" + kv.Value);
    return sb.ToString();
  }
}
'@
if (-not ('HwBp3' -as [type])) { Add-Type -TypeDefinition $src }
$p = Get-Process | Where-Object { $_.Name -like 'battlestation*' } | Select-Object -First 1
if (-not $p) { throw 'game is not running' }
$offs = [uint32[]]@($Offsets | ForEach-Object { [Convert]::ToUInt32($_, 16) })
$res = [HwBp3]::Run($p.Id, [Convert]::ToUInt32($BasePtr, 16), $offs, $Seconds)
$stamp = Get-Date -Format 'yyyy-MM-dd HH:mm:ss'
"[$stamp] pid $($p.Id) seconds $Seconds`r`n$res" | Out-File -FilePath $Out -Append -Encoding utf8
$res
