# 2026-12-06 crash catcher (read-only diagnosis). The AAM key-3 crash is exception 0xC000000D raised by the CRT
# _invalid_parameter (0xBF66EF, reached from _invalid_parameter_noinfo 0xBF6713 - checked vector / iterator misuse).
# This attaches as a debugger, puts an EXECUTE hardware breakpoint on 0xBF66EF and 0xBF6713, and on a hit (or on any
# access violation / other second-chance exception) writes EIP, registers and the return addresses found on the stack.
# Use: start the mission first, then run:  powershell -File crash_catch.ps1 [-Minutes 20]   ... then reproduce the crash.
# The game still dies afterwards (we only watch). Output appended to MOD\analysis\crash_catch.txt
param([int]$Minutes = 20, [string]$Out = "$PSScriptRoot\..\..\analysis\crash_catch.txt")
$src = @'
using System; using System.Collections.Generic; using System.Diagnostics; using System.Runtime.InteropServices; using System.Text; using System.IO;
public static class CrashCatch {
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
  const int CTX = 0x2CC, FL = 0x00010017; // WOW64 CONTROL | INTEGER | DEBUG_REGISTERS
  static uint[] Bp = { 0xBF66EF, 0xBF6713 };
  static void SetDr(int tid, bool on) {
    IntPtr h = OpenThread(0x1FFFFF, false, tid); if (h == IntPtr.Zero) return;
    SuspendThread(h); var c = new byte[CTX]; BitConverter.GetBytes(FL).CopyTo(c, 0);
    if (Wow64GetThreadContext(h, c)) {
      uint dr7 = 0;
      for (int i = 0; i < 4; i++) { uint v = on && i < Bp.Length ? Bp[i] : 0; BitConverter.GetBytes(v).CopyTo(c, 4 + 4 * i); if (v != 0) dr7 |= 1u << (2 * i); } // execute, len 1
      BitConverter.GetBytes(0u).CopyTo(c, 20); BitConverter.GetBytes(dr7).CopyTo(c, 24); Wow64SetThreadContext(h, c); }
    ResumeThread(h); CloseHandle(h);
  }
  static string Dump(IntPtr ph, byte[] c) {
    var sb = new StringBuilder(); uint eip = BitConverter.ToUInt32(c, 0xB8), esp = BitConverter.ToUInt32(c, 0xC4), ebp = BitConverter.ToUInt32(c, 0xB4);
    string[] rn = { "edi", "esi", "ebx", "edx", "ecx", "eax" }; sb.AppendFormat("EIP {0:X8} ESP {1:X8} EBP {2:X8}", eip, esp, ebp);
    for (int i = 0; i < 6; i++) sb.AppendFormat(" {0} {1:X8}", rn[i], BitConverter.ToUInt32(c, 0x9C + 4 * i)); sb.AppendLine();
    var st = new byte[0x800]; IntPtr r; if (ReadProcessMemory(ph, (IntPtr)esp, st, st.Length, out r)) {
      sb.Append("stack return-address candidates (offset:value): ");
      for (int i = 0; i + 4 <= (int)r; i += 4) { uint v = BitConverter.ToUInt32(st, i);
        if ((v >= 0x401000 && v < 0xCE2000) || (v >= 0x122F000 && v < 0x1255000)) sb.AppendFormat("+{0:X}:{1:X8} ", i, v); }
      sb.AppendLine(); }
    return sb.ToString();
  }
  public static string Run(int pid, int minutes, string outFile) {
    IntPtr ph = OpenProcess(0x0410, false, pid);
    if (!DebugActiveProcess(pid)) return "DebugActiveProcess failed " + Marshal.GetLastWin32Error();
    DebugSetProcessKillOnExit(false);
    var ev = new byte[0x100]; var sw = Stopwatch.StartNew(); bool armed = false; int hits = 0; var log = new StringBuilder();
    Action<string> W = s => { log.Append(s); File.AppendAllText(outFile, s); };
    while (sw.Elapsed.TotalMinutes < minutes) {
      if (!WaitForDebugEvent(ev, 200)) { if (!armed) { foreach (ProcessThread t in Process.GetProcessById(pid).Threads) SetDr(t.Id, true); armed = true; W("armed\r\n"); } continue; }
      int code = BitConverter.ToInt32(ev, 0), epid = BitConverter.ToInt32(ev, 4), tid = BitConverter.ToInt32(ev, 8); uint stc = 0x00010002;
      if (code == 2) SetDr(tid, true);
      if (code == 5) { W("process exited\r\n"); break; }
      if (code == 1) {
        int o = 12 + (IntPtr.Size == 8 ? 4 : 0); uint ex = BitConverter.ToUInt32(ev, o); uint addr = BitConverter.ToUInt32(ev, IntPtr.Size == 8 ? o + 16 : o + 12);
        IntPtr h = OpenThread(0x1FFFFF, false, tid); var c = new byte[CTX]; BitConverter.GetBytes(FL).CopyTo(c, 0);
        if (ex == 0x80000004 || ex == 0x4000001E) {
          if (Wow64GetThreadContext(h, c) && hits < 6) { hits++; W(string.Format("[{0}] HIT invalid_parameter tid {1}\r\n", DateTime.Now.ToString("HH:mm:ss.fff"), tid) + Dump(ph, c)); }
          uint fl = BitConverter.ToUInt32(c, 0xC0); BitConverter.GetBytes(fl | 0x10000).CopyTo(c, 0xC0); BitConverter.GetBytes(0u).CopyTo(c, 20); Wow64SetThreadContext(h, c); // RF: resume past the breakpoint
        } else if (ex != 0x80000003 && ex != 0x4000001F) {
          if (Wow64GetThreadContext(h, c) && hits < 12) { hits++; W(string.Format("[{0}] EXCEPTION {1:X8} at {2:X8} tid {3}\r\n", DateTime.Now.ToString("HH:mm:ss.fff"), ex, addr, tid) + Dump(ph, c)); }
          stc = 0x80010001; }
        CloseHandle(h);
      }
      ContinueDebugEvent(epid, tid, stc);
    }
    try { foreach (ProcessThread t in Process.GetProcessById(pid).Threads) SetDr(t.Id, false);
      var sw2 = Stopwatch.StartNew(); while (sw2.ElapsedMilliseconds < 1000) { if (!WaitForDebugEvent(ev, 100)) continue; ContinueDebugEvent(BitConverter.ToInt32(ev, 4), BitConverter.ToInt32(ev, 8), 0x00010002); }
      DebugActiveProcessStop(pid); } catch { }
    CloseHandle(ph); return log.ToString();
  }
}
'@
if (-not ('CrashCatch' -as [type])) { Add-Type -TypeDefinition $src }
$p = Get-Process | Where-Object { $_.Name -like 'battlestation*' } | Select-Object -First 1
if (-not $p) { throw 'game is not running' }
$full = [IO.Path]::GetFullPath($Out); "[$(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')] pid $($p.Id) crash_catch $Minutes min`r`n" | Out-File $full -Append -Encoding utf8
"watching pid $($p.Id) for $Minutes min - now reproduce the crash (press 3). Output: $full"
[CrashCatch]::Run($p.Id, $Minutes, $full)
