# 2026-12-03 TRACER_RAM: tracer / smoke-trail vertex build (function 0xAF26A0) without reading back from the GPU buffer.
# Profile 20261202_2259_long (CPU-bound 00:01:26-00:04:50): ~11 % of main-thread samples in AF26A0 were loads from the locked
# vertex buffer (write-combined / uncached on the Radeon 780M through DXVK): the 48-byte copy AF1C20 (called 6x per trail for
# the 10 end-cap vertices, 2,9+1,9+1,8 % on its movups loads) and the fld/fsub [ebx]/[esi] right after those copies.
# Fix: after Lock (call [edx+10h] at 0xAF2769) the function gets a pointer to a RAM scratch buffer instead; just before
# Unlock (0xAF30FE) the scratch is copied to the real buffer once (rep movsd, write only). The function writes every byte of
# its count*0x30 range (2 full vertices per trail point in the loop, 10 full cap vertices whose copy sources are written first),
# so the GPU buffer receives exactly the same bytes as before.
#   hook A 0xAF276B (mov ebp,[edi+18Ch]) -> S1 0xCE1D40: VB = eax; grow scratch (malloc 0xBF681B / free 0xBF65AC) to 2x need;
#          eax = scratch. Lock returned 0 or malloc failed -> old behaviour (eax = buffer, VB = 0).
#   hook B 0xAF30FE (mov ecx,[esp+64h]; push 0) -> S2 0xCE1DC0: if VB: copy count*12 dwords scratch -> VB, VB = 0.
#   globals in .data slack: BUF 0x109FF80, CAP 0x109FF84, VB 0x109FF88 (WAVEROLL 0x109FF00.., CACHEGUARD 0x109FF40..73).
#   count = [esp+54h] at both hooks (stored at 0xAF2740 as [esp+4Ch] before the 2 pushes; also read there at 0xAF3109).
# Usage: tracer_patch.ps1 [-Test | -Off]. Close the game first.
param([switch]$Off, [switch]$Test, [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
$G = Split-Path $Exe
$BK = "$G\_ultra_tools\backup\pre_TRACER_RAM_20261203"
[uint32]$HA = 0xAF276B; [uint32]$HB = 0xAF30FE; [uint32]$S1 = 0xCE1D40; [uint32]$S2 = 0xCE1DC0
[uint32]$BUF = 0x109FF80; [uint32]$CAP = 0x109FF84; [uint32]$VBG = 0x109FF88; [uint32]$MALLOC = 0xBF681B; [uint32]$FREE = 0xBF65AC
$origA = '8B-AF-8C-01-00-00'; $origB = '8B-4C-24-64-6A-00'
function U32([uint32]$v) { [BitConverter]::GetBytes($v) }
function Rel([uint32]$next, [uint32]$to) { [BitConverter]::GetBytes([int]([int64]$to - [int64]$next)) }

function Build-S1([uint32]$at, [uint32]$cont, [uint32]$buf, [uint32]$cap, [uint32]$vb, [uint32]$mal, [uint32]$fre) {
    $c = New-Object Collections.Generic.List[byte]; function E([byte[]]$x) { $c.AddRange($x) }
    function Fix8([int]$pos) { $c[$pos] = [byte]($c.Count - $pos - 1) }
    function Fix32([int]$pos, [int]$target) { $r = [BitConverter]::GetBytes([int]($target - ($pos + 4))); for ($i = 0; $i -lt 4; $i++) { $c[$pos + $i] = $r[$i] } }
    E (0x85, 0xC0); E (0x0F, 0x84, 0, 0, 0, 0); $jzBypass = $c.Count - 4             # test eax,eax; jz bypass
    E 0xA3; E (U32 $vb)                                                              # mov [VB],eax
    E (0x8B, 0x4C, 0x24, 0x54); E (0x6B, 0xC9, 0x30)                                 # ecx = count*30h
    E (0x3B, 0x0D); E (U32 $cap); E (0x0F, 0x86, 0, 0, 0, 0); $jbeHave = $c.Count - 4 # cmp ecx,[CAP]; jbe have
    E (0x8D, 0x14, 0x09); E 0x52                                                     # edx = 2*need; push edx
    E 0xA1; E (U32 $buf); E (0x85, 0xC0); E (0x74, 0); $jzL1 = $c.Count - 1          # eax = [BUF]; jz L1
    E 0x50; E 0xE8; E (Rel ($at + $c.Count + 4) $fre); E (0x83, 0xC4, 0x04)          # free(old)
    Fix8 $jzL1
    E (0xFF, 0x34, 0x24); E 0xE8; E (Rel ($at + $c.Count + 4) $mal); E (0x83, 0xC4, 0x04); E 0x5A   # eax = malloc(2*need); pop edx
    E 0xA3; E (U32 $buf); E (0x85, 0xC0); E (0x74, 0); $jzFail = $c.Count - 1         # [BUF] = eax; jz fail
    E (0x89, 0x15); E (U32 $cap)                                                     # [CAP] = edx
    $have = $c.Count; Fix32 $jbeHave $have
    E 0xA1; E (U32 $buf)                                                             # have: eax = [BUF]
    $cnt = $c.Count
    E (0x8B, 0xAF, 0x8C, 0x01, 0x00, 0x00); E 0xE9; E (Rel ($at + $c.Count + 4) $cont)   # cont: original mov ebp,[edi+18Ch]; jmp back
    Fix8 $jzFail
    E (0xC7, 0x05); E (U32 $cap); E (U32 0); E 0xA1; E (U32 $vb)                     # fail: [CAP] = 0; eax = [VB] (the real buffer)
    $bypass = $c.Count; Fix32 $jzBypass $bypass
    E (0xC7, 0x05); E (U32 $vb); E (U32 0)                                           # bypass: [VB] = 0
    E 0xEB; E ([byte](($cnt - ($c.Count + 1)) -band 0xFF))                           # jmp cont
    , $c.ToArray()
}
function Build-S2([uint32]$at, [uint32]$cont, [uint32]$buf, [uint32]$vb) {
    $c = New-Object Collections.Generic.List[byte]; function E([byte[]]$x) { $c.AddRange($x) }
    E (0x8B, 0x15); E (U32 $vb); E (0x85, 0xD2); E (0x74, 0); $jz = $c.Count - 1     # edx = [VB]; jz skip
    E (0x56, 0x57); E (0x8B, 0x4C, 0x24, 0x5C); E (0x6B, 0xC9, 0x0C)                 # push esi/edi; ecx = count*12 dwords
    E (0x8B, 0x35); E (U32 $buf); E (0x8B, 0xFA); E (0xF3, 0xA5); E (0x5F, 0x5E)     # rep movsd scratch -> VB
    E (0xC7, 0x05); E (U32 $vb); E (U32 0)                                           # [VB] = 0
    $c[$jz] = [byte]($c.Count - $jz - 1)
    E (0x8B, 0x4C, 0x24, 0x64); E (0x6A, 0x00); E 0xE9; E (Rel ($at + $c.Count + 4) $cont)   # original 2 instructions; jmp 0xAF3104
    , $c.ToArray()
}

if ($Test) {
    if ([IntPtr]::Size -ne 4) { & "$env:windir\SysWOW64\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Test -Exe $Exe; return }
    $src = @'
using System; using System.Runtime.InteropServices; using System.Text;
public static class TrTest {
    [DllImport("kernel32")] static extern IntPtr VirtualAlloc(IntPtr a, UIntPtr n, uint t, uint p);
    [DllImport("kernel32")] static extern IntPtr LoadLibrary(string n);
    [DllImport("kernel32")] static extern IntPtr GetProcAddress(IntPtr m, string n);
    [UnmanagedFunctionPointer(CallingConvention.StdCall)] delegate void H();
    public static uint Cave; public static uint Mal, Fre;
    public static void Init() { Cave = (uint)VirtualAlloc(IntPtr.Zero, (UIntPtr)0x10000, 0x3000, 0x40).ToInt32(); var m = LoadLibrary("msvcrt.dll"); Mal = (uint)GetProcAddress(m, "malloc").ToInt32(); Fre = (uint)GetProcAddress(m, "free").ToInt32(); }
    static int R(uint a) { return Marshal.ReadInt32(new IntPtr((int)a)); } static void W(uint a, int v) { Marshal.WriteInt32(new IntPtr((int)a), v); }
    public static string Run(byte[] s1, byte[] s2, byte[] h1, byte[] h2, uint aS1, uint aS2, uint aH1, uint aH2, uint buf, uint cap, uint vb, uint tc, uint tvb, uint tthis, uint tres) {
        Marshal.Copy(s1, 0, new IntPtr((int)aS1), s1.Length); Marshal.Copy(s2, 0, new IntPtr((int)aS2), s2.Length);
        Marshal.Copy(h1, 0, new IntPtr((int)aH1), h1.Length); Marshal.Copy(h2, 0, new IntPtr((int)aH2), h2.Length);
        var f1 = (H)Marshal.GetDelegateForFunctionPointer(new IntPtr((int)aH1), typeof(H)); var f2 = (H)Marshal.GetDelegateForFunctionPointer(new IntPtr((int)aH2), typeof(H));
        var s = new StringBuilder(); int bad = 0; var rnd = new Random(7);
        Action<string, bool> chk = (n, ok) => { s.AppendLine((ok ? "ok    " : "WRONG ") + n); if (!ok) bad++; };
        IntPtr vbMem = Marshal.AllocHGlobal(0x40000); W(tthis + 0x18C, 0x5EED); int lastBuf = 0;
        foreach (int count in new[] { 10, 5, 30, 1000, 2, 1000, 3000 }) {
            int n = count * 0x30; byte[] sent = new byte[0x40000]; rnd.NextBytes(sent); Marshal.Copy(sent, 0, vbMem, 0x40000);
            W(tc, count); W(tvb, vbMem.ToInt32()); W(tres, 0); W(tres + 4, 0); f1();
            int b = R(buf); chk(string.Format("count {0}: eax = scratch 0x{1:X8} (cap {2})", count, b, R(cap)), R(tres) == b && b != 0 && b != vbMem.ToInt32());
            chk("  VB saved, ebp = [edi+18Ch]", R(vb) == vbMem.ToInt32() && R(tres + 4) == 0x5EED);
            chk("  capacity >= need", R(cap) >= n); if (lastBuf != 0) s.AppendLine("  scratch " + (b == lastBuf ? "reused" : "reallocated")); lastBuf = b;
            byte[] pat = new byte[n]; rnd.NextBytes(pat); Marshal.Copy(pat, 0, new IntPtr(b), n);
            W(tres + 8, 99); W(tres + 12, 0); f2();
            byte[] got = new byte[0x40000]; Marshal.Copy(vbMem, got, 0, 0x40000); bool same = true, tail = true;
            for (int i = 0; i < n; i++) if (got[i] != pat[i]) { same = false; break; }
            for (int i = n; i < 0x40000; i++) if (got[i] != sent[i]) { tail = false; break; }
            chk("  buffer = scratch bytes, nothing past count*0x30 touched", same && tail);
            chk("  VB cleared, pushed 0, ecx = [esp+64h]", R(vb) == 0 && R(tres + 8) == 0 && R(tres + 12) == 0x1234567);
        }
        W(tc, 50); W(tvb, 0); W(tres, 77); f1(); chk("Lock returned 0: eax stays 0, VB 0", R(tres) == 0 && R(vb) == 0);
        byte[] sent2 = new byte[256]; rnd.NextBytes(sent2); Marshal.Copy(sent2, 0, vbMem, 256); f2(); byte[] g2 = new byte[256]; Marshal.Copy(vbMem, g2, 0, 256);
        bool un = true; for (int i = 0; i < 256; i++) if (g2[i] != sent2[i]) un = false; chk("VB 0: hook B copies nothing", un && R(tres + 12) == 0x1234567);
        s.AppendLine(bad == 0 ? "ALL OK" : "FAILURES " + bad); return s.ToString();
    }
}
'@
    Add-Type -TypeDefinition $src -Language CSharp
    [TrTest]::Init(); $cv = [TrTest]::Cave; if (-not $cv) { throw 'alloc' }
    $aS1 = $cv + 0x100; $aS2 = $cv + 0x200; $aH1 = $cv + 0x300; $aH2 = $cv + 0x400; $g = $cv + 0x8000
    $buf = $g; $cap = $g + 4; $vb = $g + 8; $tc = $g + 0x10; $tvb = $g + 0x14; $tres = $g + 0x20; $tthis = $g + 0x100
    $c1 = $aH1 + 28; $c2 = $aH2 + 29   # continuation labels inside the harness thunks (checked below)
    $h1 = [byte[]](@(0x60, 0x83, 0xEC, 0x60, 0xA1) + (U32 $tc) + @(0x89, 0x44, 0x24, 0x54, 0xBF) + (U32 $tthis) + @(0xA1) + (U32 $tvb) + @(0xE9) + (Rel ($aH1 + 28) $aS1) +
                   @(0xA3) + (U32 $tres) + @(0x89, 0x2D) + (U32 ($tres + 4)) + @(0x83, 0xC4, 0x60, 0x61, 0xC3))
    if ($h1[28] -ne 0xA3) { throw 'h1 layout' }
    $h2 = [byte[]](@(0x60, 0x83, 0xEC, 0x70, 0xA1) + (U32 $tc) + @(0x89, 0x44, 0x24, 0x54, 0xC7, 0x44, 0x24, 0x64) + (U32 0x1234567) + @(0xE9) + (Rel ($aH2 + 26) $aS2) +
                   @(0x90, 0x90, 0x90) + @(0x58, 0xA3) + (U32 ($tres + 8)) + @(0x89, 0x0D) + (U32 ($tres + 12)) + @(0x83, 0xC4, 0x70, 0x61, 0xC3))
    if ($h2[29] -ne 0x58) { throw 'h2 layout' }
    $code1 = Build-S1 $aS1 $c1 $buf $cap $vb ([TrTest]::Mal) ([TrTest]::Fre); $code2 = Build-S2 $aS2 $c2 $buf $vb
    "test cave 0x{0:X8}: S1 {1} bytes, S2 {2} bytes" -f $cv, $code1.Length, $code2.Length
    [TrTest]::Run($code1, $code2, $h1, $h2, $aS1, $aS2, $aH1, $aH2, $buf, $cap, $vb, $tc, $tvb, $tthis, $tres)
    return
}

if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$b = [IO.File]::ReadAllBytes($Exe)
function At([uint32]$va, [int]$n) { [BitConverter]::ToString($b, [int]($va - 0x400000), $n) }
if ($Off) {
    if (-not (Test-Path "$BK\battlestationspacific.exe")) { throw 'no backup' }
    $o = [IO.File]::ReadAllBytes("$BK\battlestationspacific.exe")
    foreach ($r in @(@($HA, 6), @($HB, 6), @($S1, 0x80), @($S2, 0x40))) { [Array]::Copy($o, $r[0] - 0x400000, $b, $r[0] - 0x400000, $r[1]) }
    [IO.File]::WriteAllBytes($Exe, $b); "TRACER_RAM off, exe MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return
}
$jA = [byte[]](@(0xE9) + (Rel ($HA + 5) $S1) + @(0x90)); $jB = [byte[]](@(0xE9) + (Rel ($HB + 5) $S2) + @(0x90))
if ((At $HA 6) -eq [BitConverter]::ToString($jA)) { 'TRACER_RAM already installed'; return }
if ((At $HA 6) -ne $origA -or (At $HB 6) -ne $origB) { throw "hook bytes not as expected: $(At $HA 6) / $(At $HB 6)" }
if ((At 0xAF2763 8) -ne '51-8B-C8-8B-42-10-FF-D0' -or (At 0xAF3104 5) -ne 'E8-B7-01-08-00') { throw 'surrounding code not as expected' }
for ($i = 0; $i -lt 0xC0; $i++) { if ($b[$S1 - 0x400000 + $i]) { throw 'code cave not empty' } }
$code1 = Build-S1 $S1 ($HA + 6) $BUF $CAP $VBG $MALLOC $FREE; $code2 = Build-S2 $S2 ($HB + 6) $BUF $VBG
if ($code1.Length -gt 0x80 -or $code2.Length -gt 0x40) { throw 'stub too long' }
[void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
[Array]::Copy($code1, 0, $b, $S1 - 0x400000, $code1.Length); [Array]::Copy($code2, 0, $b, $S2 - 0x400000, $code2.Length)
[Array]::Copy($jA, 0, $b, $HA - 0x400000, 6); [Array]::Copy($jB, 0, $b, $HB - 0x400000, 6)
[IO.File]::WriteAllBytes($Exe, $b)
"TRACER_RAM: S1 $($code1.Length) B at 0x{0:X}, S2 $($code2.Length) B at 0x{1:X}; exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)" -f $S1, $S2
