// 2026-12-06 PERF: read-only sampling profiler for battlestationspacific.exe (32-bit, WOW64). No debugger, no code patch.
// Sampler thread (~1 kHz): every thread that used CPU in the last 100 ms is suspended for a few microseconds, its EIP/ESP read
// (Wow64GetThreadContext) plus 64 stack dwords (later filtered to return addresses), then resumed.
// Counter thread (1 Hz): process/system CPU, per-thread CPU, memory, page faults, IO, GPU engine use + GPU memory (perf counters),
// every 10 s the 32-bit address space (committed / free / largest free block).
// Output dir: samples.bin (int32 ms, int32 tid, uint32 eip, uint32 esp, 64 x uint32 stack), counters.csv, threads.csv, modules.csv, vmem.csv
using System; using System.Collections.Generic; using System.Diagnostics; using System.IO; using System.Linq;
using System.Runtime.InteropServices; using System.Text; using System.Threading;

public static class PerfSampler {
  [DllImport("kernel32", SetLastError = true)] static extern IntPtr OpenProcess(int acc, bool inh, int pid);
  [DllImport("kernel32", SetLastError = true)] static extern IntPtr OpenThread(int acc, bool inh, int tid);
  [DllImport("kernel32")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32")] static extern uint WaitForSingleObject(IntPtr h, uint ms);
  [DllImport("kernel32")] static extern uint SuspendThread(IntPtr h);
  [DllImport("kernel32")] static extern uint ResumeThread(IntPtr h);
  [DllImport("kernel32")] static extern bool Wow64GetThreadContext(IntPtr h, byte[] ctx);
  [DllImport("kernel32")] static extern bool ReadProcessMemory(IntPtr p, IntPtr a, byte[] b, int n, out IntPtr r);
  [DllImport("kernel32")] static extern bool GetThreadTimes(IntPtr h, out long c, out long e, out long k, out long u);
  [DllImport("kernel32")] static extern bool GetProcessTimes(IntPtr h, out long c, out long e, out long k, out long u);
  [DllImport("kernel32")] static extern bool GetSystemTimes(out long idle, out long k, out long u);
  [DllImport("kernel32")] static extern IntPtr CreateToolhelp32Snapshot(uint f, int pid);
  [DllImport("kernel32")] static extern bool Thread32First(IntPtr s, ref TE32 e);
  [DllImport("kernel32")] static extern bool Thread32Next(IntPtr s, ref TE32 e);
  [DllImport("kernel32")] static extern bool GetProcessIoCounters(IntPtr h, out IOC c);
  [DllImport("kernel32")] static extern int VirtualQueryEx(IntPtr p, IntPtr a, out MBI m, int len);
  [DllImport("kernel32")] static extern bool GlobalMemoryStatusEx(ref MSX m);
  [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern int GetThreadDescription(IntPtr h, out IntPtr s);
  [DllImport("kernel32")] static extern IntPtr LocalFree(IntPtr p);
  [DllImport("psapi")] static extern bool GetProcessMemoryInfo(IntPtr h, out PMC c, int cb);
  [DllImport("psapi")] static extern bool EnumProcessModulesEx(IntPtr h, [Out] IntPtr[] m, int cb, out int need, int flag);
  [DllImport("psapi", CharSet = CharSet.Unicode)] static extern int GetModuleFileNameExW(IntPtr h, IntPtr m, StringBuilder s, int n);
  [DllImport("psapi")] static extern bool GetModuleInformation(IntPtr h, IntPtr m, out MODINFO i, int cb);
  [DllImport("ntdll")] static extern int NtQueryInformationThread(IntPtr h, int cls, out IntPtr v, int len, IntPtr ret);
  [DllImport("winmm")] static extern uint timeBeginPeriod(uint p);
  [DllImport("winmm")] static extern uint timeEndPeriod(uint p);
  [StructLayout(LayoutKind.Sequential)] struct TE32 { public uint dwSize, cntUsage, th32ThreadID, th32OwnerProcessID; public int tpBasePri, tpDeltaPri; public uint dwFlags; }
  [StructLayout(LayoutKind.Sequential)] struct IOC { public ulong ReadOps, WriteOps, OtherOps, ReadBytes, WriteBytes, OtherBytes; }
  [StructLayout(LayoutKind.Sequential)] struct MBI { public IntPtr Base, AllocBase; public uint AllocProt; public IntPtr Size; public uint State, Protect, Type; }
  [StructLayout(LayoutKind.Sequential)] struct MSX { public uint Len, Load; public ulong TotalPhys, AvailPhys, TotalPage, AvailPage, TotalVirt, AvailVirt, AvailExt; }
  [StructLayout(LayoutKind.Sequential)] struct PMC { public uint cb, PageFaultCount; public IntPtr PeakWS, WS, QPPeak, QP, QNPPeak, QNP, Pagefile, PeakPagefile, Private; }
  [StructLayout(LayoutKind.Sequential)] struct MODINFO { public IntPtr Base; public uint Size; public IntPtr Entry; }

  class Th { public int Tid; public IntPtr H; public long Cpu, CpuWin; public bool Hot; public string Name = ""; public uint Start; public long Samples; }
  static readonly object Lk = new object();
  static Dictionary<int, Th> Threads = new Dictionary<int, Th>();
  static volatile bool Stop;
  public static string Status = "";

  static List<int> ThreadIds(int pid) {
    var r = new List<int>(); IntPtr s = CreateToolhelp32Snapshot(4, 0); if (s == (IntPtr)(-1)) return r;
    var e = new TE32 { dwSize = (uint)Marshal.SizeOf(typeof(TE32)) };
    if (Thread32First(s, ref e)) do { if (e.th32OwnerProcessID == pid) r.Add((int)e.th32ThreadID); e.dwSize = (uint)Marshal.SizeOf(typeof(TE32)); } while (Thread32Next(s, ref e));
    CloseHandle(s); return r;
  }
  static void RefreshThreads(int pid) {
    var ids = ThreadIds(pid);
    lock (Lk) {
      foreach (var id in ids) if (!Threads.ContainsKey(id)) {
        IntPtr h = OpenThread(0x0002 | 0x0008 | 0x0040 | 0x0800, false, id); if (h == IntPtr.Zero) continue;
        var t = new Th { Tid = id, H = h }; IntPtr sp;
        if (GetThreadDescription(h, out sp) >= 0 && sp != IntPtr.Zero) { t.Name = Marshal.PtrToStringUni(sp) ?? ""; LocalFree(sp); }
        IntPtr st; if (NtQueryInformationThread(h, 9, out st, IntPtr.Size, IntPtr.Zero) == 0) t.Start = (uint)(st.ToInt64() & 0xFFFFFFFF);
        long c, ex, k, u; if (GetThreadTimes(h, out c, out ex, out k, out u)) t.Cpu = k + u;
        Threads[id] = t; }
    }
  }
  [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern bool Module32FirstW(IntPtr s, ref ME32 e);
  [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern bool Module32NextW(IntPtr s, ref ME32 e);
  [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)] struct ME32 { public uint dwSize, th32ModuleID, th32ProcessID, GlblcntUsage, ProccntUsage; public IntPtr modBaseAddr; public uint modBaseSize; public IntPtr hModule; [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 256)] public string szModule; [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 260)] public string szExePath; }
  static int Pid;
  static void Modules(IntPtr ph, string file) {
    { var sb2 = new StringBuilder("base,size,path\r\n"); int cnt = 0; IntPtr s = CreateToolhelp32Snapshot(0x8 | 0x10, Pid);
      if (s != (IntPtr)(-1)) { var e = new ME32 { dwSize = (uint)Marshal.SizeOf(typeof(ME32)) };
        if (Module32FirstW(s, ref e)) do { sb2.AppendFormat("{0:X8},{1:X},{2}\r\n", e.modBaseAddr.ToInt64(), e.modBaseSize, e.szExePath); cnt++; e.dwSize = (uint)Marshal.SizeOf(typeof(ME32)); } while (Module32NextW(s, ref e));
        CloseHandle(s); }
      if (cnt > 0) { File.WriteAllText(file, sb2.ToString()); return; } }
    var m = new IntPtr[1024]; int need;
    if (!EnumProcessModulesEx(ph, m, IntPtr.Size * m.Length, out need, 1)) return;
    var sb = new StringBuilder("base,size,path\r\n"); int n = Math.Min(m.Length, need / IntPtr.Size);
    for (int i = 0; i < n; i++) { MODINFO mi; var nm = new StringBuilder(520); GetModuleFileNameExW(ph, m[i], nm, 520);
      if (GetModuleInformation(ph, m[i], out mi, Marshal.SizeOf(typeof(MODINFO)))) sb.AppendFormat("{0:X8},{1:X},{2}\r\n", mi.Base.ToInt64(), mi.Size, nm); }
    File.WriteAllText(file, sb.ToString());
  }

  static void SamplerLoop(IntPtr ph, string dir, Stopwatch sw) {
    var ctx = new byte[0x2CC]; var stk = new byte[256]; IntPtr rd;
    using (var bw = new BinaryWriter(new FileStream(Path.Combine(dir, "samples.bin"), FileMode.Create, FileAccess.Write, FileShare.Read, 1 << 20))) {
      long n = 0;
      while (!Stop) {
        Th[] hot; lock (Lk) hot = Threads.Values.Where(t => t.Hot).ToArray();
        foreach (var t in hot) {
          BitConverter.GetBytes(0x00010003).CopyTo(ctx, 0); // WOW64 CONTROL | INTEGER
          if (SuspendThread(t.H) == 0xFFFFFFFF) continue;
          bool ok = Wow64GetThreadContext(t.H, ctx); uint esp = BitConverter.ToUInt32(ctx, 0xC4), eip = BitConverter.ToUInt32(ctx, 0xB8);
          bool sok = ok && ReadProcessMemory(ph, (IntPtr)esp, stk, stk.Length, out rd) && rd.ToInt64() == stk.Length;
          ResumeThread(t.H);
          if (!ok) continue;
          if (!sok) Array.Clear(stk, 0, stk.Length);
          bw.Write((int)sw.ElapsedMilliseconds); bw.Write(t.Tid); bw.Write(eip); bw.Write(esp); bw.Write(stk); t.Samples++; n++;
        }
        Thread.Sleep(1);
      }
      bw.Flush();
    }
  }

  static void WriteThreads(string dir) {
    var tw = new StringBuilder("tid,name,start,cpu_s,samples\r\n");
    lock (Lk) foreach (var t in Threads.Values.OrderByDescending(x => x.Cpu)) tw.AppendFormat("{0},{1},{2:X8},{3:F1},{4}\r\n", t.Tid, t.Name.Replace(',', ' '), t.Start, t.Cpu / 1e7, t.Samples);
    File.WriteAllText(Path.Combine(dir, "threads.csv"), tw.ToString());
  }
  public static string Run(int pid, string dir, double maxHours) {
    Directory.CreateDirectory(dir); Pid = pid;
    IntPtr ph = OpenProcess(0x0400 | 0x0010 | 0x00100000, false, pid); // + SYNCHRONIZE (2026-12-06: without it WaitForSingleObject failed and the run never ended) if (ph == IntPtr.Zero) return "OpenProcess failed " + Marshal.GetLastWin32Error();
    timeBeginPeriod(1); var sw = Stopwatch.StartNew(); Stop = false; Threads.Clear();
    RefreshThreads(pid); Modules(ph, Path.Combine(dir, "modules.csv"));
    var samp = new Thread(() => SamplerLoop(ph, dir, sw)) { Priority = ThreadPriority.Highest, IsBackground = true }; samp.Start();
    var cw = new StreamWriter(Path.Combine(dir, "counters.csv"), false, Encoding.ASCII) { AutoFlush = true };
    var vw = new StreamWriter(Path.Combine(dir, "vmem.csv"), false, Encoding.ASCII) { AutoFlush = true };
    cw.WriteLine("t_s,proc_cpu_pct,sys_cpu_pct,top_thread_pct,top_tid,threads_over_50,ws_mb,private_mb,pagefaults_per_s,read_mb_s,write_mb_s,read_ops_s,sys_avail_mb,gpu_3d_pct,gpu_copy_pct,gpu_other_pct,gpu_ded_mb,gpu_shared_mb");
    vw.WriteLine("t_s,committed_mb,reserved_mb,free_mb,largest_free_mb,regions");
    long pc0 = 0, pe0, pk0, pu0, si0, sk0, su0; long c, e, k, u; GetProcessTimes(ph, out c, out pe0, out pk0, out pu0); pc0 = pk0 + pu0; GetSystemTimes(out si0, out sk0, out su0);
    IOC io0; GetProcessIoCounters(ph, out io0); PMC pm; GetProcessMemoryInfo(ph, out pm, Marshal.SizeOf(typeof(PMC))); uint pf0 = pm.PageFaultCount;
    var gpu = new List<KeyValuePair<string, PerformanceCounter>>(); var gmem = new List<KeyValuePair<string, PerformanceCounter>>(); string tag = "pid_" + pid + "_";
    long tLast = sw.ElapsedMilliseconds, tWin = tLast; int sec = 0;
    while (WaitForSingleObject(ph, 0) != 0 && sw.Elapsed.TotalHours < maxHours) {
      Thread.Sleep(100);
      long now = sw.ElapsedMilliseconds; double win = Math.Max(1, now - tWin) * 10000.0; tWin = now;
      lock (Lk) foreach (var t in Threads.Values) { if (GetThreadTimes(t.H, out c, out e, out k, out u)) { long d = k + u - t.Cpu; t.Cpu = k + u; t.CpuWin += d; t.Hot = d > win * 0.01; } }
      if (now - tLast < 1000) continue;
      double dt = (now - tLast) / 1000.0; tLast = now; sec++;
      if (sec % 2 == 0) RefreshThreads(pid);
      if (sec % 30 == 1) { Modules(ph, Path.Combine(dir, "modules.csv")); WriteThreads(dir); }
      long pk, pu, si, sk, su; GetProcessTimes(ph, out c, out e, out pk, out pu); GetSystemTimes(out si, out sk, out su);
      double proc = (pk + pu - pc0) / (dt * 1e7) * 100; pc0 = pk + pu;
      double sysTot = (sk - sk0) + (su - su0), sysBusy = sysTot - (si - si0); double sys = sysTot > 0 ? sysBusy / sysTot * 100 : 0; si0 = si; sk0 = sk; su0 = su;
      double top = 0; int topTid = 0, over50 = 0;
      lock (Lk) foreach (var t in Threads.Values) { double p = t.CpuWin / (dt * 1e7) * 100; if (p > top) { top = p; topTid = t.Tid; } if (p > 50) over50++; t.CpuWin = 0; }
      IOC io; GetProcessIoCounters(ph, out io); GetProcessMemoryInfo(ph, out pm, Marshal.SizeOf(typeof(PMC)));
      var ms = new MSX { Len = (uint)Marshal.SizeOf(typeof(MSX)) }; GlobalMemoryStatusEx(ref ms);
      if (sec % 5 == 1) { try {
          var cat = new PerformanceCounterCategory("GPU Engine"); var have = new HashSet<string>(gpu.Select(x => x.Key));
          foreach (var inst in cat.GetInstanceNames()) if (inst.StartsWith(tag) && !have.Contains(inst)) gpu.Add(new KeyValuePair<string, PerformanceCounter>(inst, new PerformanceCounter("GPU Engine", "Utilization Percentage", inst, true)));
          var cm = new PerformanceCounterCategory("GPU Process Memory"); var hm = new HashSet<string>(gmem.Select(x => x.Key.Substring(0, x.Key.Length - 2)));
          foreach (var inst in cm.GetInstanceNames()) if (inst.StartsWith(tag) && !hm.Contains(inst)) { gmem.Add(new KeyValuePair<string, PerformanceCounter>(inst + "|d", new PerformanceCounter("GPU Process Memory", "Dedicated Usage", inst, true))); gmem.Add(new KeyValuePair<string, PerformanceCounter>(inst + "|s", new PerformanceCounter("GPU Process Memory", "Shared Usage", inst, true))); }
        } catch { } }
      double g3d = 0, gcp = 0, got = 0, gded = 0, gsh = 0;
      foreach (var kv in gpu) { float v; try { v = kv.Value.NextValue(); } catch { continue; } if (kv.Key.Contains("engtype_3D")) g3d = Math.Max(g3d, v); else if (kv.Key.Contains("engtype_Copy")) gcp = Math.Max(gcp, v); else got = Math.Max(got, v); }
      foreach (var kv in gmem) { float v; try { v = kv.Value.NextValue(); } catch { continue; } if (kv.Key.EndsWith("|d")) gded += v / 1048576.0; else gsh += v / 1048576.0; }
      cw.WriteLine(string.Join(",", new object[] { (now / 1000.0).ToString("F1"), proc.ToString("F1"), sys.ToString("F1"), top.ToString("F1"), topTid, over50,
        (pm.WS.ToInt64() >> 20), (pm.Private.ToInt64() >> 20), ((pm.PageFaultCount - pf0) / dt).ToString("F0"), ((io.ReadBytes - io0.ReadBytes) / dt / 1048576).ToString("F2"),
        ((io.WriteBytes - io0.WriteBytes) / dt / 1048576).ToString("F2"), ((io.ReadOps - io0.ReadOps) / dt).ToString("F0"), (ms.AvailPhys >> 20), g3d.ToString("F1"), gcp.ToString("F1"), got.ToString("F1"), gded.ToString("F0"), gsh.ToString("F0") }));
      pf0 = pm.PageFaultCount; io0 = io;
      if (sec % 10 == 1) { long a = 0x10000, com = 0, res = 0, fre = 0, big = 0; int nreg = 0; MBI m;
        while (a < 0xFFFF0000L && VirtualQueryEx(ph, (IntPtr)a, out m, Marshal.SizeOf(typeof(MBI))) != 0) { long sz = m.Size.ToInt64(); if (sz <= 0) break; nreg++;
          if (m.State == 0x1000) com += sz; else if (m.State == 0x2000) res += sz; else { fre += sz; if (sz > big) big = sz; } a += sz; }
        vw.WriteLine("{0:F0},{1},{2},{3},{4},{5}", now / 1000.0, com >> 20, res >> 20, fre >> 20, big >> 20, nreg); }
      Status = string.Format("{0}s cpu {1:F0}% main {2:F0}% gpu {3:F0}% priv {4} MB", sec, proc, top, g3d, pm.Private.ToInt64() >> 20);
    }
    Stop = true; samp.Join(5000); timeEndPeriod(1);
    var tw = new StringBuilder("tid,name,start,cpu_s,samples\r\n");
    lock (Lk) foreach (var t in Threads.Values.OrderByDescending(x => x.Cpu)) { tw.AppendFormat("{0},{1},{2:X8},{3:F1},{4}\r\n", t.Tid, t.Name.Replace(',', ' '), t.Start, t.Cpu / 1e7, t.Samples); CloseHandle(t.H); }
    File.WriteAllText(Path.Combine(dir, "threads.csv"), tw.ToString());
    cw.Close(); vw.Close(); CloseHandle(ph);
    return "done " + sw.Elapsed.ToString();
  }
}
