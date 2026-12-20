# 2026-11-30 CACHEGUARD: the profile of 30/11 07:02 (training range, 31501 main-thread samples) put 21.9 % of the main thread in
# VirtualQuery called by the INSTGUARD checker (return 0xCE17A2) and 1.7 % by RAYGUARD (0xCE169E): one system call per
# instance write. New checker W2 at 0xCE1C00 (stdcall ptr, size -> eax 1 ok / 0 skip) keeps the last 4 writable regions that
# VirtualQuery returned (base, end, time) at 0x109FF40..0x109FF73 (.data slack, after the WAVEROLL variables 0x109FF00..0B).
# A region is trusted for 1 ms (InterruptTime 0x7FFE0008, 10000 x 100 ns) and then queried again; a device reset takes far
# longer than 1 ms, so a write after a reset is always checked again.
#  - INSTGUARD stubs (calls at 0xCE17E7 / 0xCE1806) call W2 instead of W 0xCE1780;
#  - RAYGUARD cave 0xCE1680 rewritten to compute (ptr, size) as before and call W2.
# -Test runs W2 in a 32-bit PowerShell on real memory (writable / read-only / released / crossing / null / overflow) and times
# it against the old W. -Off restores the bytes from the backup exe. Close the game first.
param([switch]$Off, [switch]$Test, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
$G = Split-Path $Exe
$BK = "$G\_ultra_tools\backup\pre_CACHEGUARD_20261130"
[uint32]$W2 = 0xCE1C00; [uint32]$VQ = 0xCE2070; [uint32]$TAB = 0x109FF40; [uint32]$IDX = 0x109FF70; [uint32]$OLDW = 0xCE1780
[uint32]$RAY = 0xCE1680; $RAYLEN = 0x6F
function U32([uint32]$v) { [BitConverter]::GetBytes($v) }
function Rel([uint32]$next, [uint32]$to) { [BitConverter]::GetBytes([int]([int64]$to - [int64]$next)) }

function Build-W2([uint32]$at, [uint32]$vq, [uint32]$tab, [uint32]$idx) {
    $c = New-Object Collections.Generic.List[byte]
    $toOut = New-Object Collections.Generic.List[int]; $nearOut = New-Object Collections.Generic.List[int]; $toNext = New-Object Collections.Generic.List[int]
    function E([byte[]]$x) { $c.AddRange($x) }
    E 0x60; E (0x83, 0xEC, 0x20); E (0xC7, 0x44, 0x24, 0x3C, 0, 0, 0, 0)
    E (0x8B, 0x44, 0x24, 0x44); E (0x85, 0xC0); E (0x0F, 0x84, 0, 0, 0, 0); $nearOut.Add($c.Count - 4)   # ptr == 0 -> out
    E (0x8B, 0x54, 0x24, 0x48); E (0x01, 0xC2); E (0x0F, 0x82, 0, 0, 0, 0); $nearOut.Add($c.Count - 4)   # edx = end, carry -> out
    E (0x8B, 0x0D, 0x08, 0x00, 0xFE, 0x7F)                                                      # ecx = now
    E 0xBE; E (U32 $tab); E (0xBF, 4, 0, 0, 0)
    $L = $c.Count
    E (0x8B, 0xD9); E (0x2B, 0x5E, 0x08); E (0x81, 0xFB, 0x10, 0x27, 0, 0); E (0x73, 0); $toNext.Add($c.Count - 1)
    E (0x3B, 0x06); E (0x72, 0); $toNext.Add($c.Count - 1)
    E (0x3B, 0x56, 0x04); E (0x77, 0); $toNext.Add($c.Count - 1)
    E (0xEB, 0); $jOk = $c.Count - 1
    $next = $c.Count; foreach ($s in $toNext) { $c[$s] = [byte]($next - ($s + 1)) }
    E (0x83, 0xC6, 0x0C); E 0x4F; E (0x75, [byte](256 - ($c.Count + 2 - $L)))
    E (0x6A, 0x1C, 0x8D, 0x4C, 0x24, 0x04, 0x51, 0x50); E (0xFF, 0x15); E (U32 $vq)               # VirtualQuery(ptr, &mbi, 1Ch)
    E (0x85, 0xC0); E (0x74, 0); $toOut.Add($c.Count - 1)
    E (0x81, 0x7C, 0x24, 0x10, 0x00, 0x10, 0x00, 0x00); E (0x75, 0); $toOut.Add($c.Count - 1)  # MEM_COMMIT
    E (0x8B, 0x44, 0x24, 0x14); E (0xA9, 0x00, 0x01, 0x00, 0x00); E (0x75, 0); $toOut.Add($c.Count - 1)   # no PAGE_GUARD
    E (0xA8, 0xCC); E (0x74, 0); $toOut.Add($c.Count - 1)                                       # writable
    E (0x8B, 0x0C, 0x24); E (0x8B, 0xD9); E (0x03, 0x5C, 0x24, 0x0C)                            # ecx = base, ebx = region end
    E (0x8B, 0x44, 0x24, 0x44); E (0x8B, 0x54, 0x24, 0x48); E (0x01, 0xC2); E (0x3B, 0xD3); E (0x77, 0); $toOut.Add($c.Count - 1)
    E 0xA1; E (U32 $idx); E 0x40; E (0x83, 0xE0, 0x03); E 0xA3; E (U32 $idx)                    # idx = (idx + 1) & 3
    E (0x6B, 0xC0, 0x0C); E 0x05; E (U32 $tab)                                                  # eax = &tab[idx]
    E (0x89, 0x08); E (0x89, 0x58, 0x04); E (0x8B, 0x0D, 0x08, 0x00, 0xFE, 0x7F); E (0x89, 0x48, 0x08)
    $ok = $c.Count; $c[$jOk] = [byte]($ok - ($jOk + 1))
    E (0xC7, 0x44, 0x24, 0x3C, 1, 0, 0, 0)
    $out = $c.Count; foreach ($s in $toOut) { $d = $out - ($s + 1); if ($d -gt 127) { throw 'short jump too far' }; $c[$s] = [byte]$d }; foreach ($s in $nearOut) { $r = [BitConverter]::GetBytes([int]($out - ($s + 4))); for ($k = 0; $k -lt 4; $k++) { $c[$s + $k] = $r[$k] } }
    E (0x83, 0xC4, 0x20, 0x61, 0xC2, 0x08, 0x00)
    , $c.ToArray()
}

function Build-Ray([uint32]$at, [uint32]$w2) {
    $c = New-Object Collections.Generic.List[byte]; function E([byte[]]$x) { $c.AddRange($x) }
    $sk = New-Object Collections.Generic.List[int]
    E (0x8B, 0x46, 0x78); E (0x8B, 0x50, 0x08); E (0x85, 0xD2); E (0x74, 0); $sk.Add($c.Count - 1)
    E (0x8B, 0x48, 0x0C); E (0x0F, 0xAF, 0x4E, 0x04); E (0x01, 0xC9); E (0x03, 0x50, 0x10)   # ecx = [eax+C]*[esi+4]*2, edx = ptr
    E (0x51, 0x52); E 0xE8; E (Rel ($at + $c.Count + 4) $w2)
    E (0x85, 0xC0); E (0x74, 0); $sk.Add($c.Count - 1)
    E (0x8B, 0x7E, 0x08); E (0x33, 0xC9); E 0xE9; E (Rel ($at + $c.Count + 4) 0x70A77C)        # original continuation
    $s0 = $c.Count; foreach ($s in $sk) { $c[$s] = [byte]($s0 - ($s + 1)) }
    E 0xE9; E (Rel ($at + $c.Count + 4) 0x70AA16)
    , $c.ToArray()
}

if ($Test) {
    if ([IntPtr]::Size -ne 4) {
        & "$env:windir\SysWOW64\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Test -Exe $Exe
        return
    }
    $src = @'
using System; using System.Diagnostics; using System.Runtime.InteropServices; using System.Text;
public static class CgTest {
    [DllImport("kernel32")] static extern IntPtr VirtualAlloc(IntPtr a, UIntPtr n, uint t, uint p);
    [DllImport("kernel32")] static extern bool VirtualFree(IntPtr a, UIntPtr n, uint t);
    [DllImport("kernel32")] static extern bool VirtualProtect(IntPtr a, UIntPtr n, uint p, out uint o);
    [DllImport("kernel32")] static extern IntPtr GetModuleHandle(string n);
    [DllImport("kernel32")] static extern IntPtr GetProcAddress(IntPtr m, string n);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate int W(IntPtr p, int size);
    public static uint Alloc() { return (uint)VirtualAlloc(IntPtr.Zero, (UIntPtr)0x10000, 0x3000, 0x40).ToInt32(); }
    public static string Run(byte[] w2, byte[] oldW, uint caveBase, uint w2At, uint oldAt, uint vqSlot) {
        if (IntPtr.Size != 4) return "needs 32-bit";
        Marshal.WriteIntPtr(new IntPtr((int)vqSlot), GetProcAddress(GetModuleHandle("kernel32.dll"), "VirtualQuery"));
        Marshal.Copy(w2, 0, new IntPtr((int)w2At), w2.Length); Marshal.Copy(oldW, 0, new IntPtr((int)oldAt), oldW.Length);
        var f = (W)Marshal.GetDelegateForFunctionPointer(new IntPtr((int)w2At), typeof(W));
        var g = (W)Marshal.GetDelegateForFunctionPointer(new IntPtr((int)oldAt), typeof(W));
        var s = new StringBuilder(); int bad = 0;
        Action<string, int, int> chk = (n, got, want) => { s.AppendFormat("{0,-44} {1} (want {2}){3}\n", n, got, want, got == want ? "" : "  <-- WRONG"); if (got != want) bad++; };
        IntPtr[] buf = new IntPtr[6]; for (int i = 0; i < 6; i++) buf[i] = VirtualAlloc(IntPtr.Zero, (UIntPtr)0x10000, 0x3000, 0x04);
        IntPtr ro = VirtualAlloc(IntPtr.Zero, (UIntPtr)0x10000, 0x3000, 0x02);
        chk("writable 0x90", f(buf[0], 0x90), 1); chk("writable again (cache)", f(buf[0], 0x90), 1);
        chk("writable end of region", f(new IntPtr(buf[0].ToInt32() + 0x10000 - 0x90), 0x90), 1);
        chk("crossing region end", f(new IntPtr(buf[0].ToInt32() + 0x10000 - 0x40), 0x90), 0);
        chk("read-only", f(ro, 0x30), 0); chk("read-only again", f(ro, 0x30), 0);
        chk("null", f(IntPtr.Zero, 0x30), 0); chk("overflow", f(new IntPtr(-0x10), 0x90), 0);
        for (int k = 0; k < 3; k++) for (int i = 0; i < 6; i++) if (f(new IntPtr(buf[i].ToInt32() + 0x100 * i), 0x90) != 1) { bad++; s.AppendLine("6 buffers round " + k + " buf " + i + " WRONG"); }
        s.AppendLine("6 buffers x 3 rounds checked");
        uint o; f(buf[1], 0x30); VirtualProtect(buf[1], (UIntPtr)0x10000, 0x02, out o); System.Threading.Thread.Sleep(3);
        chk("made read-only, after 3 ms", f(buf[1], 0x30), 0);
        f(buf[2], 0x30); VirtualFree(buf[2], UIntPtr.Zero, 0x8000); System.Threading.Thread.Sleep(3);
        chk("released, after 3 ms", f(buf[2], 0x30), 0);
        chk("old W writable", g(buf[0], 0x90), 1); chk("old W read-only", g(ro, 0x30), 0);
        const int N = 2000000; var sw = Stopwatch.StartNew(); for (int i = 0; i < N; i++) f(new IntPtr(buf[3].ToInt32() + (i & 0xFF) * 0x90), 0x90); double tNew = sw.Elapsed.TotalMilliseconds;
        sw.Restart(); for (int i = 0; i < N; i++) g(new IntPtr(buf[3].ToInt32() + (i & 0xFF) * 0x90), 0x90); double tOld = sw.Elapsed.TotalMilliseconds;
        s.AppendFormat("timing {0} calls: new {1:F0} ms ({2:F0} ns/call), old {3:F0} ms ({4:F0} ns/call)\n", N, tNew, tNew * 1e6 / N, tOld, tOld * 1e6 / N);
        s.AppendLine(bad == 0 ? "ALL OK" : ("FAILURES " + bad));
        return s.ToString();
    }
}
'@
    Add-Type -TypeDefinition $src -Language CSharp
    $b = [IO.File]::ReadAllBytes($Exe)
    $base = [CgTest]::Alloc(); if (-not $base) { throw 'alloc' }
    $vqT = $base + 0x2070
    $old = New-Object byte[] 0x61; [Array]::Copy($b, $OLDW - 0x400000, $old, 0, 0x61)
    $k = [BitConverter]::ToString($old).IndexOf('FF-15-70-20-CE-00'); if ($k -lt 0) { throw 'old W slot' }; [BitConverter]::GetBytes([uint32]$vqT).CopyTo($old, $k / 3 + 2)
    $w = Build-W2 ($base + 0x1C00) $vqT ($base + 0x8000) ($base + 0x8040)
    "test cave at 0x{0:X8}, W2 {1} bytes" -f $base, $w.Length
    [CgTest]::Run($w, $old, $base, $base + 0x1C00, $base + 0x1780, $vqT)
    return
}

if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
if ($Off) {
    if (-not (Test-Path "$BK\battlestationspacific.exe")) { throw 'no backup' }
    $o = [IO.File]::ReadAllBytes("$BK\battlestationspacific.exe"); $b = [IO.File]::ReadAllBytes($Exe)
    foreach ($r in @(@($RAY, 0x70), @(0xCE17E7, 5), @(0xCE1806, 5), @($W2, 0x100))) { [Array]::Copy($o, $r[0] - 0x400000, $b, $r[0] - 0x400000, $r[1]) }
    [IO.File]::WriteAllBytes($Exe, $b); "CACHEGUARD off, exe MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return
}
$b = [IO.File]::ReadAllBytes($Exe)
function At([uint32]$va, [int]$n) { [BitConverter]::ToString($b, [int]($va - 0x400000), $n) }
$callA = [byte[]](@(0xE8) + (Rel (0xCE17E7 + 5) $OLDW)); $callB = [byte[]](@(0xE8) + (Rel (0xCE1806 + 5) $OLDW))
$newA = [byte[]](@(0xE8) + (Rel (0xCE17E7 + 5) $W2)); $newB = [byte[]](@(0xE8) + (Rel (0xCE1806 + 5) $W2))
if ((At 0xCE17E7 5) -eq [BitConverter]::ToString($newA)) { 'CACHEGUARD already installed'; return }
if ((At 0xCE17E7 5) -ne [BitConverter]::ToString($callA) -or (At 0xCE1806 5) -ne [BitConverter]::ToString($callB)) { throw 'INSTGUARD stubs not as expected' }
if ((At $RAY 3) -ne '83-EC-20' -or (At 0xCE1698 6) -ne 'FF-15-70-20-CE-00') { throw 'RAYGUARD cave not as expected' }
for ($i = 0; $i -lt 0x100; $i++) { if ($b[$W2 - 0x400000 + $i]) { throw 'W2 cave not empty' } }
$w = Build-W2 $W2 $VQ $TAB $IDX; if ($w.Length -gt 0x100) { throw 'W2 too long' }
$rayCode = Build-Ray $RAY $W2; if ($rayCode.Length -gt $RAYLEN) { throw 'RAYGUARD code too long' }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
[Array]::Copy($w, 0, $b, $W2 - 0x400000, $w.Length)
$pad = New-Object byte[] $RAYLEN; for ($i = 0; $i -lt $RAYLEN; $i++) { $pad[$i] = 0xCC }; [Array]::Copy($rayCode, 0, $pad, 0, $rayCode.Length); [Array]::Copy($pad, 0, $b, $RAY - 0x400000, $RAYLEN)
[Array]::Copy($newA, 0, $b, 0xCE17E7 - 0x400000, 5); [Array]::Copy($newB, 0, $b, 0xCE1806 - 0x400000, 5)
[IO.File]::WriteAllBytes($Exe, $b)
"CACHEGUARD: W2 $($w.Length) bytes at 0xCE1C00, RAYGUARD $($rayCode.Length) bytes; exe MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"
