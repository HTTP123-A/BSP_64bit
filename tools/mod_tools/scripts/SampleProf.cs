using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;

// Minimal sampling profiler for a 32-bit (WOW64) process: periodically suspends the busiest
// thread, reads EIP/ESP/EBP, the return address at [ESP] and an EBP chain, then resumes it.
public static class SampleProf {
    [DllImport("kernel32.dll", SetLastError = true)] static extern IntPtr OpenThread(int access, bool inherit, int tid);
    [DllImport("kernel32.dll", SetLastError = true)] static extern IntPtr OpenProcess(int access, bool inherit, int pid);
    [DllImport("kernel32.dll")] static extern int Wow64SuspendThread(IntPtr h);
    [DllImport("kernel32.dll")] static extern int ResumeThread(IntPtr h);
    [DllImport("kernel32.dll")] static extern bool Wow64GetThreadContext(IntPtr h, byte[] ctx);
    [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
    [DllImport("kernel32.dll")] static extern bool ReadProcessMemory(IntPtr p, IntPtr addr, byte[] buf, int size, out IntPtr read);
    [DllImport("psapi.dll")] static extern bool EnumProcessModulesEx(IntPtr p, IntPtr[] mods, int cb, out int needed, int filter);
    [DllImport("psapi.dll", CharSet = CharSet.Unicode)] static extern int GetModuleFileNameExW(IntPtr p, IntPtr mod, StringBuilder sb, int size);
    [StructLayout(LayoutKind.Sequential)] struct MODINFO { public IntPtr Base; public int Size; public IntPtr Entry; }
    [DllImport("psapi.dll")] static extern bool GetModuleInformation(IntPtr p, IntPtr mod, out MODINFO mi, int cb);

    [DllImport("winmm.dll")] static extern int timeBeginPeriod(int ms);
    const int THREAD_ALL = 0x0002 | 0x0008 | 0x0040; // suspend/resume, get context, query info
    const int PROC_READ = 0x0010 | 0x0400;           // VM read, query info

    public static string DumpModules(int pid, string path) {
        IntPtr hp = OpenProcess(PROC_READ, false, pid);
        IntPtr[] mods = new IntPtr[1024]; int needed;
        EnumProcessModulesEx(hp, mods, mods.Length * IntPtr.Size, out needed, 1 /*LIST_MODULES_32BIT*/);
        var sbOut = new StringBuilder("base,size,name\n");
        for (int i = 0; i < needed / IntPtr.Size; i++) {
            var sb = new StringBuilder(512); GetModuleFileNameExW(hp, mods[i], sb, 512);
            MODINFO mi; GetModuleInformation(hp, mods[i], out mi, Marshal.SizeOf(typeof(MODINFO)));
            sbOut.AppendFormat("{0},{1},{2}\n", mi.Base.ToInt64(), mi.Size, Path.GetFileName(sb.ToString()));
        }
        CloseHandle(hp); File.WriteAllText(path, sbOut.ToString()); return sbOut.ToString();
    }

    // Samples until the process exits. Output CSV: ms,tid,eip,ret,f1,f2,f3,f4 (hex)
    public static int Run(int pid, string outPath, int hz) {
        timeBeginPeriod(1);
        var proc = Process.GetProcessById(pid);
        IntPtr hp = OpenProcess(PROC_READ, false, pid);
        var ctx = new byte[716]; var buf4 = new byte[8]; IntPtr rd;
        var sw = Stopwatch.StartNew(); int n = 0; int target = -1; long nextPick = 0;
        var lastCpu = new Dictionary<int, double>();
        using (var w = new StreamWriter(outPath)) {
            w.WriteLine("ms,tid,eip,ret,f1,f2,f3,f4");
            while (!proc.HasExited) {
                if (sw.ElapsedMilliseconds >= nextPick) { // re-pick busiest thread every 2 s
                    try { proc.Refresh(); double best = -1;
                        foreach (ProcessThread t in proc.Threads) { double c; try { c = t.TotalProcessorTime.TotalMilliseconds; } catch { continue; }
                            double prev; lastCpu.TryGetValue(t.Id, out prev); double d = c - prev; lastCpu[t.Id] = c;
                            if (d > best) { best = d; target = t.Id; } }
                    } catch { break; }
                    nextPick = sw.ElapsedMilliseconds + 2000;
                }
                if (target > 0) {
                    IntPtr ht = OpenThread(THREAD_ALL, false, target);
                    if (ht != IntPtr.Zero) {
                        if (Wow64SuspendThread(ht) != -1) {
                            BitConverter.GetBytes(0x10001).CopyTo(ctx, 0); // WOW64_CONTEXT_CONTROL
                            BitConverter.GetBytes(0x10001 | 0x2).CopyTo(ctx, 0); // + INTEGER (for EBP)
                            uint eip = 0, esp = 0, ebp = 0;
                            if (Wow64GetThreadContext(ht, ctx)) { eip = BitConverter.ToUInt32(ctx, 184); esp = BitConverter.ToUInt32(ctx, 196); ebp = BitConverter.ToUInt32(ctx, 180); }
                            uint ret = 0; uint[] fr = new uint[4];
                            if (esp != 0 && ReadProcessMemory(hp, new IntPtr(esp), buf4, 4, out rd)) ret = BitConverter.ToUInt32(buf4, 0);
                            uint b = ebp;
                            for (int k = 0; k < 4 && b != 0; k++) { if (!ReadProcessMemory(hp, new IntPtr(b), buf4, 8, out rd)) break; fr[k] = BitConverter.ToUInt32(buf4, 4); uint nb = BitConverter.ToUInt32(buf4, 0); if (nb <= b) break; b = nb; }
                            ResumeThread(ht);
                            w.WriteLine("{0},{1},{2:X8},{3:X8},{4:X8},{5:X8},{6:X8},{7:X8}", sw.ElapsedMilliseconds, target, eip, ret, fr[0], fr[1], fr[2], fr[3]);
                            n++;
                        }
                        CloseHandle(ht);
                    }
                }
                Thread.Sleep(Math.Max(1, 1000 / hz));
            }
        }
        CloseHandle(hp); return n;
    }
}
