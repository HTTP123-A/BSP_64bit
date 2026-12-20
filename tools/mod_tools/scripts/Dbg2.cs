using System; using System.Runtime.InteropServices; using System.Text;
// 2026-12-04: dbgeng client that can also READ memory from a minidump (IDebugDataSpaces::ReadVirtual) and disassemble.
public static class Dbg2 {
    [DllImport("dbgeng.dll")] static extern int DebugCreate(ref Guid iid, out IntPtr obj);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int QI(IntPtr t, ref Guid iid, out IntPtr o);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int OpenDump(IntPtr t, [MarshalAs(UnmanagedType.LPStr)] string f);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int Wait(IntPtr t, uint flags, uint ms);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int Dis(IntPtr t, ulong off, uint flags, StringBuilder b, uint n, out uint sz, out ulong end);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int RV(IntPtr t, ulong off, byte[] buf, uint n, out uint got);
    static IntPtr client, control, data; static Dis dis; static RV rv;
    static T Fn<T>(IntPtr o, int idx) { var vt = Marshal.ReadIntPtr(o); return (T)(object)Marshal.GetDelegateForFunctionPointer(Marshal.ReadIntPtr(vt, (idx + 3) * IntPtr.Size), typeof(T)); }
    public static string Open(string dump) {
        var ic = new Guid("27fe5639-8407-4f47-8364-ee118fb08ac8"); int hr = DebugCreate(ref ic, out client); if (hr != 0) return "create " + hr.ToString("X");
        var qi = (QI)Marshal.GetDelegateForFunctionPointer(Marshal.ReadIntPtr(Marshal.ReadIntPtr(client)), typeof(QI));
        var ict = new Guid("5182e668-105e-416e-ad92-24ef800424ba"); hr = qi(client, ref ict, out control); if (hr != 0) return "control " + hr.ToString("X");
        var ids = new Guid("88f7dfab-3ea7-4c3a-aefb-c4e8106173aa"); hr = qi(client, ref ids, out data); if (hr != 0) return "data " + hr.ToString("X");
        hr = Fn<OpenDump>(client, 16)(client, dump); if (hr != 0) return "open " + hr.ToString("X"); hr = Fn<Wait>(control, 90)(control, 0, 60000);
        dis = Fn<Dis>(control, 23); rv = Fn<RV>(data, 0); return "wait " + hr.ToString("X"); }
    public static bool U(ulong a, out uint v) { var b = new byte[4]; uint got; v = 0; if (rv(data, a, b, 4, out got) != 0 || got != 4) return false; v = BitConverter.ToUInt32(b, 0); return true; }
    public static string Dw(ulong a, int n) { var s = new StringBuilder(); for (int i = 0; i < n; i++) { uint v; s.Append(U(a + (ulong)(4 * i), out v) ? v.ToString("X8") : "????????"); s.Append(i % 8 == 7 ? "\n" : " "); } return s.ToString(); }
    // return addresses into the exe on the stack, with the instruction before each (to see the call)
    public static string Stack(ulong esp, int n) { var s = new StringBuilder(); for (int i = 0; i < n; i++) { uint v; if (!U(esp + (ulong)(4 * i), out v)) break; if (v < 0x401000 || v >= 0xCE2000) continue;
            var b = new StringBuilder(256); uint sz; ulong e; ulong st = v - 5; if (dis(control, st, 0, b, 256, out sz, out e) == 0 && e == v && b.ToString().Contains("call")) s.AppendFormat("[esp+{0:X}] ret {1:X}: {2}\n", 4 * i, v, b.ToString().Trim()); else { st = v - 6; b.Clear(); if (dis(control, st, 0, b, 256, out sz, out e) == 0 && e == v && b.ToString().Contains("call")) s.AppendFormat("[esp+{0:X}] ret {1:X}: {2}\n", 4 * i, v, b.ToString().Trim()); } } return s.ToString(); }
    public static string Range(ulong va, ulong end) { var s = new StringBuilder(); int guard = 0; while (va < end && guard++ < 3000) { var b = new StringBuilder(512); uint n; ulong e; if (dis(control, va, 0, b, 512, out n, out e) != 0) break; s.Append(b.ToString().TrimEnd()); s.Append("\n"); va = e; } return s.ToString(); }
}
