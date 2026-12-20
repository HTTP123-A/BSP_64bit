# 2026-12-06 CEILING step 2 (read-only diagnosis). hwbp_trace showed that while flying only the AI routines (0x9C178E, 0x9FB809)
# and our own .ultra2 jet-ceiling code (0x1251060) touch PlaneGlobals+210h, and nothing touches +214h (CeilingForce).
# So the physics must use ANOTHER copy of Ceiling (1500.0) / CeilingForce (0.1) from planeglobals.lua.
# This script scans the game's memory for float 1500.0 with float 0.1 within 32 bytes, lists every hit, then
# (with -Trace) puts hardware breakpoints on the first hits (max 4 addresses) and logs which code reads them.
# Use: in a mission, fly a jet above ~1600 m, then:  powershell -File ceil_scan.ps1 -Trace [-Seconds 30] [-Skip 0]
# Output appended to MOD\analysis\ceil_scan.txt
param([switch]$Trace, [int]$Seconds = 30, [int]$Skip = 0, [string]$Out = "$PSScriptRoot\..\..\analysis\ceil_scan.txt")
$src = @'
using System; using System.Collections.Generic; using System.Runtime.InteropServices; using System.Text;
public static class CeilScan {
  [DllImport("kernel32")] static extern IntPtr OpenProcess(int acc, bool inh, int pid);
  [DllImport("kernel32")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32")] static extern bool ReadProcessMemory(IntPtr p, IntPtr a, byte[] b, int n, out IntPtr r);
  [DllImport("kernel32")] static extern int VirtualQueryEx(IntPtr p, IntPtr a, out MBI m, int len);
  [StructLayout(LayoutKind.Sequential)] public struct MBI { public IntPtr Base, AllocBase; public uint AllocProt; public IntPtr Size; public uint State, Protect, Type; }
  public static List<uint> Hits = new List<uint>();
  public static string Run(int pid) {
    IntPtr ph = OpenProcess(0x0410, false, pid); var sb = new StringBuilder(); Hits.Clear();
    var gb = new byte[4]; IntPtr r; ReadProcessMemory(ph, (IntPtr)0xF87440, gb, 4, out r); uint pg = BitConverter.ToUInt32(gb, 0);
    sb.AppendFormat("PlaneGlobals [0xF87440] = {0:X8} (+210h = {1:X8})\r\n", pg, pg + 0x210);
    long a = 0x10000; MBI m;
    while (a < 0x7FFF0000 && VirtualQueryEx(ph, (IntPtr)a, out m, Marshal.SizeOf(typeof(MBI))) != 0) {
      long sz = (long)m.Size; if (sz <= 0) break;
      bool ok = m.State == 0x1000 && (m.Protect & 0x100) == 0 && (m.Protect & 0x01) == 0 && (m.Protect & 0x66) != 0; // committed, readable, no guard
      if (ok && sz < 0x10000000) {
        var b = new byte[sz]; if (ReadProcessMemory(ph, (IntPtr)a, b, (int)sz, out r)) {
          int n = (int)r;
          for (int i = 0; i + 4 <= n; i += 4) {
            if (BitConverter.ToUInt32(b, i) != 0x44BB8000) continue; // 1500.0f
            int j0 = Math.Max(0, i - 32), j1 = Math.Min(n - 4, i + 32); int f = -1;
            for (int j = j0; j <= j1; j += 4) if (BitConverter.ToUInt32(b, j) == 0x3DCCCCCD) { f = j; break; } // 0.1f
            if (f < 0) continue;
            uint at = (uint)(a + i); Hits.Add(at); Hits.Add((uint)(a + f));
            sb.AppendFormat("1500.0 at {0:X8}, 0.1 at {1:X8} ({2:+0;-0}), region {3:X8} type {4:X} prot {5:X}{6}\r\n   ", at, (uint)(a + f), f - i,
              (uint)(long)m.AllocBase, m.Type, m.Protect, (at >= pg && at < pg + 0x1000) ? "  <- PlaneGlobals singleton" : "");
            for (int k = Math.Max(0, i - 16); k < Math.Min(n, i + 48); k += 4) sb.AppendFormat("{0} ", BitConverter.ToSingle(b, k).ToString("G5"));
            sb.Append("\r\n");
          } } }
      a += sz; }
    CloseHandle(ph); if (Hits.Count == 0) sb.Append("no 1500.0 + 0.1 pair found\r\n"); return sb.ToString();
  }
}
'@
if (-not ('CeilScan' -as [type])) { Add-Type -TypeDefinition $src }
$p = Get-Process | Where-Object { $_.Name -like 'battlestation*' } | Select-Object -First 1
if (-not $p) { throw 'game is not running' }
$res = [CeilScan]::Run($p.Id)
$stamp = Get-Date -Format 'yyyy-MM-dd HH:mm:ss'
"[$stamp] pid $($p.Id) scan`r`n$res" | Out-File -FilePath $Out -Append -Encoding utf8
$res
if ($Trace -and [CeilScan]::Hits.Count) {
    $pg = 0; $addrs = @([CeilScan]::Hits | Select-Object -Skip ($Skip * 2) -First 4 | ForEach-Object { '0x{0:X}' -f $_ })
    "tracing $($addrs -join ' ') for $Seconds s - keep flying above 1600 m"
    & "$PSScriptRoot\hwbp_trace.ps1" -Seconds $Seconds -BasePtr '0' -Offsets $addrs -Out $Out
}
