using System;
using System.Collections.Generic;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;

// Read-only disassembly of a crash dump with the dbgeng.dll that ships with Windows.
public static class Dbg {
    [DllImport("dbgeng.dll")] static extern int DebugCreate(ref Guid iid, out IntPtr obj);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int QI(IntPtr t, ref Guid iid, out IntPtr o);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int OpenDump(IntPtr t, [MarshalAs(UnmanagedType.LPStr)] string f);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int Wait(IntPtr t, uint flags, uint ms);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int Dis(IntPtr t, ulong off, uint flags, StringBuilder b, uint n, out uint sz, out ulong end);
    static IntPtr client, control; static Dis dis;
    static T Fn<T>(IntPtr o, int idx) { var vt = Marshal.ReadIntPtr(o); return (T)(object)Marshal.GetDelegateForFunctionPointer(Marshal.ReadIntPtr(vt, (idx + 3) * IntPtr.Size), typeof(T)); }
    public static string Open(string dump) {
        var ic = new Guid("27fe5639-8407-4f47-8364-ee118fb08ac8"); int hr = DebugCreate(ref ic, out client); if (hr != 0) return "create " + hr.ToString("X");
        var ict = new Guid("5182e668-105e-416e-ad92-24ef800424ba"); var qi = (QI)Marshal.GetDelegateForFunctionPointer(Marshal.ReadIntPtr(Marshal.ReadIntPtr(client)), typeof(QI)); hr = qi(client, ref ict, out control); if (hr != 0) return "control " + hr.ToString("X");
        hr = Fn<OpenDump>(client, 16)(client, dump); if (hr != 0) return "open " + hr.ToString("X"); hr = Fn<Wait>(control, 90)(control, 0, 60000); dis = Fn<Dis>(control, 23); return "wait " + hr.ToString("X");
    }
    public static string At(ulong va, int count) { var s = new StringBuilder(); for (int i = 0; i < count; i++) { var b = new StringBuilder(512); uint n; ulong e; if (dis(control, va, 0, b, 512, out n, out e) != 0) { s.AppendLine(va.ToString("X8") + " ??"); break; } s.Append(b.ToString().TrimEnd()); s.Append("\n"); va = e; } return s.ToString(); }
    public static string Range(ulong va, ulong end) { var s = new StringBuilder(); int guard = 0; while (va < end && guard++ < 3000) { var b = new StringBuilder(512); uint n; ulong e; if (dis(control, va, 0, b, 512, out n, out e) != 0) break; s.Append(b.ToString().TrimEnd()); s.Append("\n"); va = e; } return s.ToString(); }
}
