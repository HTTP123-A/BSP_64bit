// sample64.cs - sampling profiler from outside for the x64 game (tools/perf/sample64.ps1, or the step sample:SECONDS[:THREADS] of the hidden runner). Suspends one thread, copies its registers and the top of its stack,
// resumes it, unwinds from the copy with dbghelp. Names from boot.pdb. Output: text table (self / with children / who calls the waits) per thread.
using System; using System.Collections.Generic; using System.Diagnostics; using System.Runtime.InteropServices; using System.Text; using System.IO; using System.Linq; using System.Threading;
public static class Sample64 {
  [DllImport("kernel32")] static extern IntPtr OpenThread(uint a, bool i, uint t);
  [DllImport("kernel32")] static extern uint SuspendThread(IntPtr h); [DllImport("kernel32")] static extern uint ResumeThread(IntPtr h); [DllImport("kernel32")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32")] static extern bool GetThreadContext(IntPtr h, IntPtr c);
  [DllImport("kernel32")] static extern bool ReadProcessMemory(IntPtr p, ulong a, IntPtr b, IntPtr n, out IntPtr got);
  [DllImport("kernel32")] static extern IntPtr OpenProcess(uint a, bool i, int p);
  [DllImport("winmm")] static extern uint timeBeginPeriod(uint p); [DllImport("winmm")] static extern uint timeEndPeriod(uint p);
  [DllImport("kernel32")] static extern bool GetThreadTimes(IntPtr h, out long c, out long e, out long k, out long u);
  [DllImport("dbghelp", CharSet = CharSet.Ansi)] static extern bool SymInitialize(IntPtr p, string path, bool invade);
  [DllImport("dbghelp")] static extern uint SymSetOptions(uint o); [DllImport("dbghelp")] static extern bool SymCleanup(IntPtr p);
  [DllImport("dbghelp")] static extern bool SymFromAddr(IntPtr p, ulong a, out ulong d, IntPtr s);
  [DllImport("dbghelp")] static extern IntPtr SymFunctionTableAccess64(IntPtr p, ulong a); [DllImport("dbghelp")] static extern ulong SymGetModuleBase64(IntPtr p, ulong a);
  delegate bool ReadCb(IntPtr p, ulong a, IntPtr b, uint n, out uint got); delegate IntPtr TabCb(IntPtr p, ulong a); delegate ulong ModCb(IntPtr p, ulong a);
  [DllImport("dbghelp")] static extern bool StackWalk64(uint m, IntPtr p, IntPtr t, IntPtr f, IntPtr c, ReadCb r, TabCb tab, ModCb mod, IntPtr x);
  const int STK = 49152, MAXF = 64; static IntPtr H, stk = Marshal.AllocHGlobal(STK); static ulong sp; static int have;
  static byte[] tmp = new byte[65536];
  static bool Read(IntPtr p, ulong a, IntPtr b, uint n, out uint got) { got = 0;
    if (a >= sp && a + n <= sp + (ulong)have) { Marshal.Copy(IntPtr.Add(stk, (int)(a - sp)), tmp, 0, (int)n); Marshal.Copy(tmp, 0, b, (int)n); got = n; return true; }
    IntPtr g; bool ok = ReadProcessMemory(H, a, b, (IntPtr)n, out g); got = (uint)g; return ok; }
  static Dictionary<ulong, string> names = new Dictionary<ulong, string>(); static List<Tuple<ulong, ulong, string>> mods = new List<Tuple<ulong, ulong, string>>();
  static string Mod(ulong a) { foreach (var m in mods) if (a >= m.Item1 && a < m.Item2) return m.Item3; return "?"; }
  static string Name(ulong a) { string s; if (names.TryGetValue(a, out s)) return s; IntPtr b = Marshal.AllocHGlobal(2200); for (int i = 0; i < 2200; i += 8) Marshal.WriteInt64(b, i, 0);
    Marshal.WriteInt32(b, 0, 88); Marshal.WriteInt32(b, 80, 2000); ulong d; s = Mod(a) + "!"; if (SymFromAddr(H, a, out d, b)) s += Marshal.PtrToStringAnsi(IntPtr.Add(b, 84)); else s += "?"; Marshal.FreeHGlobal(b); names[a] = s; return s; }
  public static string Run(int pid, string symPath, int seconds, int threads, string outFile) {
    var pr = Process.GetProcessById(pid); H = OpenProcess(0x1FFFFF, false, pid); if (H == IntPtr.Zero) return "no access to the process";
    foreach (ProcessModule m in pr.Modules) mods.Add(Tuple.Create((ulong)m.BaseAddress, (ulong)m.BaseAddress + (ulong)m.ModuleMemorySize, Path.GetFileNameWithoutExtension(m.FileName).Replace("Battlestations Pacific x64", "game")));
    SymSetOptions(0x2 | 0x4 | 0x10000); if (!SymInitialize(H, symPath, true)) return "SymInitialize " + Marshal.GetLastWin32Error();
    var cpu = new Dictionary<int, double>(); foreach (ProcessThread t in pr.Threads) try { cpu[t.Id] = t.TotalProcessorTime.TotalMilliseconds; } catch { }
    Thread.Sleep(1000); pr.Refresh(); var busy = new List<KeyValuePair<double, int>>(); foreach (ProcessThread t in pr.Threads) try { double c; cpu.TryGetValue(t.Id, out c); busy.Add(new KeyValuePair<double, int>(t.TotalProcessorTime.TotalMilliseconds - c, t.Id)); } catch { }
    busy = busy.OrderByDescending(x => x.Key).Take(threads).ToList();
    var ths = busy.Select(x => OpenThread(0x5A, false, (uint)x.Value)).ToArray(); var stacks = busy.Select(x => new List<ulong[]>()).ToArray();
    IntPtr raw = Marshal.AllocHGlobal(1232 + 16), ctx = (IntPtr)(((long)raw + 15) & ~15L), frame = Marshal.AllocHGlobal(512); ReadCb rd = Read; TabCb tb = SymFunctionTableAccess64; ModCb md = SymGetModuleBase64;
    timeBeginPeriod(1); var w = Stopwatch.StartNew(); var held = new Stopwatch(); int ticks = 0, failed = 0; var buf = new ulong[MAXF];
    var k0 = new long[ths.Length]; var u0 = new long[ths.Length]; long d1, d2; for (int i = 0; i < ths.Length; ++i) GetThreadTimes(ths[i], out d1, out d2, out k0[i], out u0[i]);
    while (w.Elapsed.TotalSeconds < seconds) { ++ticks;
      for (int i = 0; i < ths.Length; ++i) { for (int z = 0; z < 1232; z += 8) Marshal.WriteInt64(ctx, z, 0); Marshal.WriteInt32(ctx, 0x30, 0x10000B);
        held.Start(); if (SuspendThread(ths[i]) == 0xFFFFFFFF) { held.Stop(); ++failed; continue; }
        bool ok = GetThreadContext(ths[i], ctx); sp = (ulong)Marshal.ReadInt64(ctx, 0x98); IntPtr g = IntPtr.Zero; have = 0; for (int n = STK; ok && n >= 4096; n /= 2) if (ReadProcessMemory(H, sp, stk, (IntPtr)n, out g)) { have = n; break; }
        ResumeThread(ths[i]); held.Stop(); if (!ok) { ++failed; continue; }
        for (int z = 0; z < 512; z += 8) Marshal.WriteInt64(frame, z, 0); Marshal.WriteInt64(frame, 0, Marshal.ReadInt64(ctx, 0xF8)); Marshal.WriteInt32(frame, 12, 3); Marshal.WriteInt64(frame, 32, Marshal.ReadInt64(ctx, 0xA0)); Marshal.WriteInt32(frame, 44, 3); Marshal.WriteInt64(frame, 48, (long)sp); Marshal.WriteInt32(frame, 60, 3);
        int c = 0; while (c < MAXF && StackWalk64(0x8664, H, ths[i], frame, ctx, rd, tb, md, IntPtr.Zero)) { ulong pc = (ulong)Marshal.ReadInt64(frame, 0); if (pc == 0) break; buf[c] = c == 0 ? pc : pc - 1; ++c; }
        stacks[i].Add(buf.Take(c).ToArray()); }
      Thread.Sleep(1); }
    timeEndPeriod(1); double secs = w.Elapsed.TotalSeconds; var o = new StringBuilder(); o.AppendFormat("sample64: pid {0}, {1:F1} s, {2} rounds, {3} failed, {4:F0} us stopped per sample\n", pid, secs, ticks, failed, held.Elapsed.TotalMilliseconds * 1000 / Math.Max(1, ticks * ths.Length));
    for (int i = 0; i < ths.Length; ++i) { long k1, u1; GetThreadTimes(ths[i], out d1, out d2, out k1, out u1); int n = stacks[i].Count; if (n == 0) continue;
      var self = new Dictionary<string, int>(); var all = new Dictionary<string, int>(); var byMod = new Dictionary<string, int>(); var wait = new Dictionary<string, int>(); Action<Dictionary<string, int>, string> inc = (q, s) => { int v; q.TryGetValue(s, out v); q[s] = v + 1; };
      foreach (var st in stacks[i]) { if (st.Length == 0) continue; var ns = st.Select(Name).ToArray(); inc(self, ns[0]); inc(byMod, ns[0].Split('!')[0]); foreach (var s in ns.Distinct()) inc(all, s);
        if (!ns[0].StartsWith("game!")) inc(wait, ns[0] + "  <-  " + string.Join(" <- ", ns.Where(s => s.StartsWith("game!")).Take(3))); }
      o.AppendFormat("\n==== thread {0}: {1} samples, cpu user {2:F0} % kernel {3:F0} % of the time\nby module: {4}\n", busy[i].Value, n, (u1 - u0[i]) / 1e5 / secs, (k1 - k0[i]) / 1e5 / secs, string.Join(", ", byMod.OrderByDescending(x => x.Value).Take(10).Select(x => string.Format("{0} {1:F1} %", x.Key, 100.0 * x.Value / n))));
      o.Append("-- self\n"); foreach (var x in self.OrderByDescending(x => x.Value).Take(80)) o.AppendFormat("{0,6:F2} %  {1}\n", 100.0 * x.Value / n, x.Key);
      o.Append("-- with children\n"); foreach (var x in all.OrderByDescending(x => x.Value).Take(120)) o.AppendFormat("{0,6:F2} %  {1}\n", 100.0 * x.Value / n, x.Key);
      o.Append("-- outside the game code, and who called\n"); foreach (var x in wait.OrderByDescending(x => x.Value).Take(40)) o.AppendFormat("{0,6:F2} %  {1}\n", 100.0 * x.Value / n, x.Key); }
    File.WriteAllText(outFile, o.ToString()); foreach (var h in ths) CloseHandle(h); SymCleanup(H); return o.ToString().Split('\n')[0]; }
}
