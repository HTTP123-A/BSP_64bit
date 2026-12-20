# 2026-12-03 RUDDER_LAG: the rudder takes time to swing (big ships slowly, like World of Warships), plus a second HUD needle
# that shows where the rudder really is (the white ship_dir_Icon keeps showing the ordered rudder).
# Engine facts (read from the machine code):
#   [ship+984h] = ordered rudder -1..1 (player / AI write it; set-and-hold). The turn physics gets it through 0x811890
#     (thiscall ship, float rudder -> turn factor; callers 0x811953, 0x811B69/84, 0x811BAA, 0x811BC6, 0x8120F8, 0x826C75, 0x92E950).
#   0x834E90 (ship, dt), called each tick from the ship update 0x8255B0 (vtable method of every ship class): the visual rudder
#     angle [ship+1088h] approaches ordered*0.785398 rad by at most maxStep per tick (0x42AC60), maxStep = dt (1 rad/s);
#     when byte [ship+61h] is set it follows [ship+FDCh] instead (a value decoded from a network message: remote ships).
#   HUD 0x64AAD0 (hud): ship_dir_Icon ([hud+50h], found by name at 0x64C250) rotation from -[[hud+184h]+984h] (vtable+44h).
# Patch (new section .ultra at VA 0x122F000, RWX, 4 KB; data at +0, code at +100h; the signature overlay moves behind it):
#   A  0x834ED7 (fld [esp+120h] = dt, 7 B) -> call A: maxStep = dt * 0.785398 / T, T = clamp(C * sqrt(mass t), TMin, TMax)
#      (mass = [[ship+538h]+0B0h], VehicleClass Mass in tonnes). So [ship+1088h] is the real rudder for every ship.
#   P  0x811890 (entry, 10 B) -> jmp P: when [ship+61h] = 0 and the argument equals the ordered rudder [ship+984h], use the real
#      rudder [ship+1088h] / 0.785398 instead. Other arguments (what-if queries, 0 for a jammed helm) pass unchanged.
#   U  0x64AAD0 (entry, 9 B) -> jmp U: original needle; then, if gui_ship.lua has "ship_rudder_Icon" (looked up by name with
#      0xAA7E00 once per ship_dir_Icon pointer), run the same needle code again with that icon and the real rudder (both values
#      put back right after). The returned float is the original one.
# Usage: rudder_patch.ps1 [-Test] [-Off] [-C 0.06] [-TMin 1.0] [-TMax 15]   (T = seconds from centre to full rudder). Close the game first.
param([switch]$Off, [switch]$Test, [double]$C = 0.06, [double]$TMin = 1.0, [double]$TMax = 15.0,
      [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
$GameDir = Split-Path $Exe
$BK = "$GameDir\_ultra_tools\backup\pre_RUDDER_LAG_20261203"
$ML = 'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.16.27023\bin\HostX86\x86\ml.exe'
[uint32]$HP = 0x811890; [uint32]$HA = 0x834ED7; [uint32]$HU = 0x64AAD0
$origP = '51-56-8B-F1-8B-0D-30-8C-F8-00'; $origA = 'D9-84-24-20-01-00-00'; $origU = '83-EC-08-8B-81-84-01-00-00'
[uint32]$SECVA = 0x122F000; [uint32]$SECRVA = 0xE2F000; $SECNAME = '.ultra'
# .ultra layout (shared with later patches): +000..0FF RUDDER_LAG data, +100..2FF RUDDER_LAG code, +300.. free
$KINV_K = [single](1.0 / 0.785398185253143); $KMAX_K = [single]0.785398185253143

function Get-AsmText([hashtable]$A, [bool]$Stubs) {
    $h = { param($v) ('0{0:X}h' -f [uint32]$v) }
    $s = @"
.686
.xmm
.model flat
KINV    EQU $(& $h ($A.D + 0))
KC      EQU $(& $h ($A.D + 4))
KTMIN   EQU $(& $h ($A.D + 8))
KTMAX   EQU $(& $h ($A.D + 12))
KMAX    EQU $(& $h ($A.D + 16))
GDIR    EQU $(& $h ($A.D + 32))
GICON   EQU $(& $h ($A.D + 36))
GTMP    EQU $(& $h ($A.D + 40))
KSTR    EQU $(& $h ($A.D + 64))
RETP    EQU $(& $h $A.RETP)
GLOBP   EQU $(& $h $A.GLOBP)
RETU    EQU $(& $h $A.RETU)
FINDE   EQU $(& $h $A.FIND)
.code
; ---- 0x811890 entry: ecx = ship, [esp+4] = rudder argument
PP:
    cmp     byte ptr [ecx+61h], 0
    jne     p_go
    mov     eax, dword ptr [esp+4]
    cmp     eax, dword ptr [ecx+984h]
    jne     p_go
    fld     dword ptr [ecx+1088h]
    fmul    dword ptr ds:[KINV]
    fstp    dword ptr [esp+4]
p_go:
    push    ecx
    push    esi
    mov     esi, ecx
    mov     ecx, dword ptr ds:[GLOBP]
    push    RETP
    ret
; ---- called from 0x834ED7 instead of fld [esp+120h]: ebp = ship; returns st0 = maxStep
AA:
    fld     dword ptr [esp+124h]
    mov     eax, dword ptr [ebp+538h]
    fld     dword ptr [eax+0B0h]
    fsqrt
    fmul    dword ptr ds:[KC]
    fld     dword ptr ds:[KTMIN]
    fcomi   st, st(1)
    fcmovbe st, st(1)
    fstp    st(1)
    fld     dword ptr ds:[KTMAX]
    fcomi   st, st(1)
    fcmovnb st, st(1)
    fstp    st(1)
    fdivr   dword ptr ds:[KMAX]
    fmulp   st(1), st
    ret
; ---- 0x64AAD0 entry: ecx = hud; returns st0 like the original
UU:
    push    esi
    mov     esi, ecx
    call    ORIGU
    fstp    dword ptr ds:[GTMP]
    mov     edx, dword ptr [esi+184h]
    test    edx, edx
    jz      u_out
    mov     eax, dword ptr [esi+50h]
    cmp     eax, dword ptr ds:[GDIR]
    je      u_have
    mov     dword ptr ds:[GDIR], eax
    xor     eax, eax
    mov     ecx, dword ptr [esi+34h]
    test    ecx, ecx
    jz      u_set
    push    edx
    push    KSTR
    push    16
    mov     eax, esp
    push    1
    push    eax
    mov     eax, FINDE
    call    eax
    add     esp, 8
    pop     edx
u_set:
    mov     dword ptr ds:[GICON], eax
u_have:
    mov     eax, dword ptr ds:[GICON]
    test    eax, eax
    jz      u_out
    push    dword ptr [edx+984h]
    push    dword ptr [esi+50h]
    fld     dword ptr [edx+1088h]
    fmul    dword ptr ds:[KINV]
    fstp    dword ptr [edx+984h]
    mov     dword ptr [esi+50h], eax
    mov     ecx, esi
    call    ORIGU
    fstp    st(0)
    mov     edx, dword ptr [esi+184h]
    pop     dword ptr [esi+50h]
    pop     dword ptr [edx+984h]
u_out:
    fld     dword ptr ds:[GTMP]
    pop     esi
    ret
ORIGU:
    sub     esp, 8
    mov     eax, dword ptr [ecx+184h]
    push    RETU
    ret
"@
    if ($Stubs) { $s += @"

; ---- test-only stubs
TREC    EQU $(& $h ($A.T + 0))
FINDS:
    ; thiscall (strobj*, 1), ret 8: count, check {16, "ship_rudder_Icon"} and ecx, return the configured icon
    inc     dword ptr ds:[TREC+0]
    mov     dword ptr ds:[TREC+4], ecx
    mov     eax, dword ptr [esp+4]
    mov     edx, dword ptr [eax]
    mov     dword ptr ds:[TREC+8], edx
    mov     edx, dword ptr [eax+4]
    mov     dword ptr ds:[TREC+12], edx
    mov     edx, dword ptr [esp+8]
    mov     dword ptr ds:[TREC+16], edx
    mov     eax, dword ptr ds:[TREC+20]
    ret     8
CONTP:
    ; continuation of 0x811890: record esi, ecx, pushed regs and the argument, then pop and ret 4
    mov     dword ptr ds:[TREC+32], esi
    mov     dword ptr ds:[TREC+36], ecx
    mov     eax, dword ptr [esp]
    mov     dword ptr ds:[TREC+40], eax
    mov     eax, dword ptr [esp+4]
    mov     dword ptr ds:[TREC+44], eax
    mov     eax, dword ptr [esp+12]
    mov     dword ptr ds:[TREC+48], eax
    pop     esi
    pop     ecx
    ret     4
CONTU:
    ; continuation of 0x64AAD0 after sub esp,8 / mov eax,[ecx+184h]: log (call n, [eax+984h], [ecx+50h]), return n+100
    mov     edx, dword ptr ds:[TREC+64]
    shl     edx, 3
    add     edx, TREC+72
    push    dword ptr [eax+984h]
    pop     dword ptr [edx]
    push    dword ptr [ecx+50h]
    pop     dword ptr [edx+4]
    inc     dword ptr ds:[TREC+64]
    fild    dword ptr ds:[TREC+64]
    fadd    dword ptr ds:[TREC+68]
    add     esp, 8
    ret
DRVP:
    ; ecx = ship (TREC+96), arg (TREC+100); result esp check
    push    ebx
    push    esi
    push    edi
    mov     dword ptr ds:[TREC+104], esp
    mov     esi, 5A5A5A5Ah
    push    dword ptr ds:[TREC+100]
    mov     ecx, dword ptr ds:[TREC+96]
    call    PP
    mov     dword ptr ds:[TREC+108], esi
    mov     dword ptr ds:[TREC+112], esp
    pop     edi
    pop     esi
    pop     ebx
    ret
DRVA:
    push    ebp
    mov     dword ptr ds:[TREC+104], esp
    sub     esp, 200h
    mov     eax, dword ptr ds:[TREC+100]
    mov     dword ptr [esp+120h], eax
    mov     ebp, dword ptr ds:[TREC+96]
    call    AA
    fstp    dword ptr ds:[TREC+116]
    add     esp, 200h
    mov     dword ptr ds:[TREC+112], esp
    pop     ebp
    ret
DRVU:
    push    ebx
    push    esi
    push    edi
    mov     dword ptr ds:[TREC+104], esp
    mov     esi, 6B6B6B6Bh
    mov     ecx, dword ptr ds:[TREC+96]
    call    UU
    fstp    dword ptr ds:[TREC+116]
    mov     dword ptr ds:[TREC+108], esi
    mov     dword ptr ds:[TREC+112], esp
    pop     edi
    pop     esi
    pop     ebx
    ret
"@ }
    $s + "`r`nEND`r`n"
}

function Get-Code([string]$asm, [string]$tag) {
    $wd = Join-Path $env:TEMP "rudder_patch_$tag"; [void](New-Item -ItemType Directory -Force $wd)
    [IO.File]::WriteAllText("$wd\r.asm", $asm, [Text.Encoding]::ASCII)
    Push-Location $wd; try { $out = & $ML /nologo /c /coff /Fl"r.lst" /Sa r.asm; if ($LASTEXITCODE) { throw "ml failed:`n$($out -join "`n")" } } finally { Pop-Location }
    $o = [IO.File]::ReadAllBytes("$wd\r.obj"); $ns = [BitConverter]::ToUInt16($o, 2); $opt = [BitConverter]::ToUInt16($o, 16)
    for ($i = 0; $i -lt $ns; $i++) { $p = 20 + $opt + 40 * $i; $nm = [Text.Encoding]::ASCII.GetString($o, $p, 8).Trim([char]0)
        if ($nm -like '.text*') { $sz = [BitConverter]::ToInt32($o, $p + 16); $ptr = [BitConverter]::ToInt32($o, $p + 20); $nrel = [BitConverter]::ToUInt16($o, $p + 32)
            if ($nrel -ne 0) { throw "code has $nrel relocations (must be position independent)" }
            $c = New-Object byte[] $sz; [Array]::Copy($o, $ptr, $c, 0, $sz)
            $lst = Get-Content "$wd\r.lst"; $lab = @{}; foreach ($l in $lst) { if ($l -match '^\s*([0-9A-F]{8})\s+(?:[0-9A-F]{2,}\s+)*\s*(\w+):') { $lab[$Matches[2]] = [Convert]::ToInt32($Matches[1], 16) } }
            return @{ Code = $c; Lab = $lab } } }
    throw 'no .text section'
}
function Get-Data {
    $k = New-Object byte[] 0x100
    foreach ($q in @(@(0, $KINV_K), @(4, [single]$C), @(8, [single]$TMin), @(12, [single]$TMax), @(16, $KMAX_K))) { [Array]::Copy([BitConverter]::GetBytes([single]$q[1]), 0, $k, $q[0], 4) }
    $a = [Text.Encoding]::ASCII.GetBytes('ship_rudder_Icon'); [Array]::Copy($a, 0, $k, 64, $a.Length); , $k
}
function Get-Jmp([uint32]$from, [uint32]$to, [byte]$op) { [byte[]](@($op) + [BitConverter]::GetBytes([int]([int64]$to - [int64]($from + 5)))) }
if ($C -le 0 -or $TMin -le 0 -or $TMax -lt $TMin) { throw 'need C > 0 and 0 < TMin <= TMax' }

if ($Test) {
    if ([IntPtr]::Size -ne 4) { & "$env:windir\SysWOW64\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Test -C $C -TMin $TMin -TMax $TMax -Exe $Exe; return }
    $src = @'
using System; using System.Runtime.InteropServices;
public static class RuTest {
    [DllImport("kernel32")] public static extern IntPtr VirtualAlloc(IntPtr a, UIntPtr n, uint t, uint p);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)] public delegate void H();
    public static int R(uint a) { return Marshal.ReadInt32(new IntPtr((int)a)); }
    public static float F(uint a) { return BitConverter.ToSingle(BitConverter.GetBytes(R(a)), 0); }
    public static void W(uint a, int v) { Marshal.WriteInt32(new IntPtr((int)a), v); }
    public static void WF(uint a, float v) { W(a, BitConverter.ToInt32(BitConverter.GetBytes(v), 0)); }
    public static void B(uint a, byte v) { Marshal.WriteByte(new IntPtr((int)a), v); }
    public static void Put(uint a, byte[] b) { Marshal.Copy(b, 0, new IntPtr((int)a), b.Length); }
    public static void Call(uint a) { ((H)Marshal.GetDelegateForFunctionPointer(new IntPtr((int)a), typeof(H)))(); }
    public static int I(float f) { return BitConverter.ToInt32(BitConverter.GetBytes(f), 0); }
}
'@
    Add-Type -TypeDefinition $src -Language CSharp
    $base = [uint32][RuTest]::VirtualAlloc([IntPtr]0x31000000, [UIntPtr][uint32]0x100000, 0x3000, 0x40).ToInt32(); if ($base -ne 0x31000000) { throw "alloc failed ($base)" }
    $D = [uint32]0x31000000; $T = [uint32]0x31000400; $GLOB = [uint32]0x31000800; $code = [uint32]0x31001000
    $A = @{ D = $D; RETP = 0x31009000; GLOBP = $GLOB; RETU = 0x31009000; FIND = 0x31009000; T = $T }   # pass 1: large dummies keep imm32 encodings
    $p1 = Get-Code (Get-AsmText $A $true) 'test1'
    $A.RETP = $code + $p1.Lab.CONTP; $A.RETU = $code + $p1.Lab.CONTU; $A.FIND = $code + $p1.Lab.FINDS
    $p = Get-Code (Get-AsmText $A $true) 'test2'; if ($p.Code.Length -ne $p1.Code.Length) { throw 'size changed between passes' }
    [RuTest]::Put($code, $p.Code); [RuTest]::Put($D, (Get-Data)); [RuTest]::W($GLOB, 0x0C0FFEE0)
    "test: production code $($p.Lab.FINDS) bytes (PP +$($p.Lab.PP), AA +$($p.Lab.AA), UU +$($p.Lab.UU))"
    $bad = 0; function Test-It([string]$n, [bool]$ok) { if ($ok) { "ok    $n" } else { "WRONG $n"; $script:bad++ } }
    $S = [uint32]0x31010000; $CL = [uint32]0x31018000; $HUD = [uint32]0x31020000; $ICON1 = 0x7110000; $ICON2 = 0x7220000
    [RuTest]::W($S + 0x538, [int]$CL)
    # ---- P
    function Invoke-P([single]$arg) { [RuTest]::W($T + 96, [int]$S); [RuTest]::WF($T + 100, $arg); [RuTest]::Call($code + $p.Lab.DRVP) }
    $real = [single]0.3; [RuTest]::WF($S + 0x1088, $real); [RuTest]::WF($S + 0x984, [single]1.0); [RuTest]::B($S + 0x61, 0)
    Invoke-P 1.0
    $got = [RuTest]::F($T + 48); $want = [single]($real / 0.785398185253143)
    Test-It ("P: arg = ordered rudder -> real rudder {0:F5} (want {1:F5}); esi = ship, ecx = [global], pushed ecx/esi, stack balanced, esi restored" -f $got, $want) ([Math]::Abs($got - $want) -lt 1e-5 -and [RuTest]::R($T + 32) -eq [int]$S -and [RuTest]::R($T + 36) -eq 0x0C0FFEE0 -and [RuTest]::R($T + 40) -eq 0x5A5A5A5A -and [RuTest]::R($T + 44) -eq [int]$S -and [RuTest]::R($T + 108) -eq 0x5A5A5A5A -and [RuTest]::R($T + 112) -eq [RuTest]::R($T + 104))
    Invoke-P -1.0; Test-It 'P: other argument (-1) passes unchanged' ([RuTest]::F($T + 48) -eq -1.0)
    Invoke-P 0.0; Test-It 'P: argument 0 with ordered 1 passes unchanged' ([RuTest]::F($T + 48) -eq 0.0)
    [RuTest]::B($S + 0x61, 1); Invoke-P 1.0; Test-It 'P: remote ship ([+61h] set) unchanged' ([RuTest]::F($T + 48) -eq 1.0); [RuTest]::B($S + 0x61, 0)
    [RuTest]::WF($S + 0x984, [single]-0.4); [RuTest]::WF($S + 0x1088, [single]-0.1); Invoke-P -0.4
    Test-It ("P: negative: {0:F5}" -f [RuTest]::F($T + 48)) ([Math]::Abs([RuTest]::F($T + 48) - (-0.1 / 0.785398185253143)) -lt 1e-5)
    # ---- A
    foreach ($case in @(@(50, 0.02), @(2500, 0.02), @(10000, 0.0333), @(45000, 0.02), @(72000, 0.25), @(0, 0.02))) {
        [RuTest]::WF($CL + 0xB0, [single]$case[0]); [RuTest]::W($T + 96, [int]$S); [RuTest]::WF($T + 100, [single]$case[1]); [RuTest]::Call($code + $p.Lab.DRVA)
        $Tt = [Math]::Min($TMax, [Math]::Max($TMin, $C * [Math]::Sqrt($case[0]))); $w = $case[1] * 0.785398185253143 / $Tt; $g = [RuTest]::F($T + 116)
        Test-It ("A: mass {0,6} t dt {1}: step {2:F6} (want {3:F6}, full rudder in {4:F1} s), stack balanced" -f $case[0], $case[1], $g, $w, $Tt) ([Math]::Abs($g - $w) -lt 1e-6 * [Math]::Max(1, $w * 1000) -and [RuTest]::R($T + 112) -eq [RuTest]::R($T + 104)) }
    # ---- U
    [RuTest]::W($HUD + 0x184, [int]$S); [RuTest]::W($HUD + 0x50, $ICON1); [RuTest]::W($HUD + 0x34, 0x5C5C0000); [RuTest]::WF($T + 68, [single]100)
    [RuTest]::WF($S + 0x984, [single]0.9); [RuTest]::WF($S + 0x1088, [single]0.2)
    function Invoke-U { [RuTest]::W($T + 64, 0); [RuTest]::W($T + 96, [int]$HUD); [RuTest]::Call($code + $p.Lab.DRVU) }
    [RuTest]::W($T + 20, $ICON2); [RuTest]::W($T, 0); Invoke-U
    $n = [RuTest]::R($T + 64); $s1 = [RuTest]::F($T + 72); $i1 = [RuTest]::R($T + 76); $s2 = [RuTest]::F($T + 80); $i2 = [RuTest]::R($T + 84)
    $sa = [Text.Encoding]::ASCII.GetString([byte[]](0..15 | % { [Runtime.InteropServices.Marshal]::ReadByte([IntPtr]([int]([RuTest]::R($T + 12)) + $_)) }))
    Test-It ("U: lookup once (n {0}, screen ecx, len {1}, '{2}', flag {3})" -f [RuTest]::R($T), [RuTest]::R($T + 8), $sa, [RuTest]::R($T + 16)) ([RuTest]::R($T) -eq 1 -and [RuTest]::R($T + 4) -eq 0x5C5C0000 -and [RuTest]::R($T + 8) -eq 16 -and $sa -eq 'ship_rudder_Icon' -and [RuTest]::R($T + 16) -eq 1)
    Test-It ("U: 2 needle calls: ordered {0} on dir icon, then real {1:F4} on rudder icon" -f $s1, $s2) ($n -eq 2 -and $s1 -eq [single]0.9 -and $i1 -eq $ICON1 -and [Math]::Abs($s2 - 0.2 / 0.785398185253143) -lt 1e-5 -and $i2 -eq $ICON2)
    Test-It ("U: returns the first call's value ({0}), ordered rudder and icon put back, esi kept, stack balanced" -f [RuTest]::F($T + 116)) ([RuTest]::F($T + 116) -eq 101 -and [RuTest]::F($S + 0x984) -eq [single]0.9 -and [RuTest]::R($HUD + 0x50) -eq $ICON1 -and [RuTest]::R($T + 108) -eq 0x6B6B6B6B -and [RuTest]::R($T + 112) -eq [RuTest]::R($T + 104))
    Invoke-U; Test-It 'U: second frame: no new lookup, still 2 calls' ([RuTest]::R($T) -eq 1 -and [RuTest]::R($T + 64) -eq 2)
    [RuTest]::W($HUD + 0x50, 0x7330000); [RuTest]::W($T + 20, 0); Invoke-U
    Test-It 'U: new HUD (other dir icon), rudder icon missing: looked up again, only the original call' ([RuTest]::R($T) -eq 2 -and [RuTest]::R($T + 64) -eq 1 -and [RuTest]::F($T + 116) -eq 101)
    Invoke-U; Test-It 'U: missing icon remembered (no lookup every frame)' ([RuTest]::R($T) -eq 2 -and [RuTest]::R($T + 64) -eq 1)
    # (no "ship = null" case: the original needle code itself reads [ship+984h] without a check, so the game never calls it so)
    [RuTest]::W($HUD + 0x50, $ICON1); [RuTest]::W($T + 20, $ICON2); [RuTest]::WF($S + 0x1088, [single]-0.5); Invoke-U
    Test-It 'U: back to the first HUD: looked up again, real rudder -0.5 rad shown' ([RuTest]::R($T) -eq 3 -and [RuTest]::R($T + 64) -eq 2 -and [Math]::Abs([RuTest]::F($T + 80) + 0.5 / 0.785398185253143) -lt 1e-5 -and [RuTest]::R($T + 112) -eq [RuTest]::R($T + 104))
    if ($bad) { "FAILURES $bad" } else { 'ALL OK' }
    return
}

if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$b = [IO.File]::ReadAllBytes($Exe)
function Get-At([uint32]$va, [int]$n) { [BitConverter]::ToString($b, [int]($va - 0x400000), $n) }
$pe = [BitConverter]::ToInt32($b, 0x3C); $oh = $pe + 24; $sec = $oh + [BitConverter]::ToUInt16($b, $pe + 20); $ns = [BitConverter]::ToUInt16($b, $pe + 6)
function Find-Sec { for ($k = 0; $k -lt $ns; $k++) { $o = $sec + 40 * $k; if ([Text.Encoding]::ASCII.GetString($b, $o, 8).Trim([char]0) -eq $SECNAME) { return $o } }; -1 }
if ($Off) {
    if (-not (Test-Path "$BK\battlestationspacific.exe")) { throw 'no backup' }
    $o = [IO.File]::ReadAllBytes("$BK\battlestationspacific.exe")
    foreach ($r in @(@($HP, 10), @($HA, 7), @($HU, 9))) { [Array]::Copy($o, $r[0] - 0x400000, $b, $r[0] - 0x400000, $r[1]) }
    $so = Find-Sec; if ($so -ge 0) { $ra = [BitConverter]::ToUInt32($b, $so + 20); for ($i = 0; $i -lt 0x300; $i++) { $b[$ra + $i] = 0 } }   # section stays (other patches may use it), our part cleared
    [IO.File]::WriteAllBytes($Exe, $b); "RUDDER_LAG off, exe MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return
}
$installed = (Get-At $HP 1) -eq 'E9' -and (Get-At $HA 1) -eq 'E8' -and (Get-At $HU 1) -eq 'E9'
if (-not $installed) {
    if ((Get-At $HP 10) -ne $origP -or (Get-At $HA 7) -ne $origA -or (Get-At $HU 9) -ne $origU) { throw "hook bytes not as expected: $(Get-At $HP 10) / $(Get-At $HA 7) / $(Get-At $HU 9)" }
    [void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
}
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
# ---- section .ultra (add once): raw at the old end of the sections, signature overlay (security directory) moved behind it
$so = Find-Sec
if ($so -lt 0) {
    if ($ns -ne 4) { throw "expected 4 sections, found $ns" }
    $h5 = $sec + 40 * $ns; for ($i = $h5; $i -lt $h5 + 40; $i++) { if ($b[$i]) { throw 'no room for a 5th section header' } }
    $last = $sec + 40 * 3; $rEnd = [BitConverter]::ToUInt32($b, $last + 20) + [BitConverter]::ToUInt32($b, $last + 16)
    $vEnd = [BitConverter]::ToUInt32($b, $last + 12) + [BitConverter]::ToUInt32($b, $last + 8); $vEnd = [uint32]([Math]::Ceiling($vEnd / 0x1000) * 0x1000)
    if ($vEnd -ne $SECRVA) { throw ('next RVA 0x{0:X}, expected 0x{1:X}' -f $vEnd, $SECRVA) }
    $secDir = $oh + 96 + 8 * 4; $certOff = [BitConverter]::ToUInt32($b, $secDir); $certLen = [BitConverter]::ToUInt32($b, $secDir + 4)
    if ($b.Length -ne [Math]::Max($rEnd, $certOff + $certLen)) { throw "unexpected data after the sections (file $($b.Length), sections end $rEnd, cert $certOff+$certLen)" }
    $nb = New-Object byte[] ($rEnd + 0x1000 + $(if ($certLen) { $certLen } else { 0 }))
    [Array]::Copy($b, 0, $nb, 0, $rEnd)
    if ($certLen) { if ($certOff -ne $rEnd) { throw 'certificate not right after the sections' }; [Array]::Copy($b, $certOff, $nb, $rEnd + 0x1000, $certLen); [Array]::Copy([BitConverter]::GetBytes([uint32]($rEnd + 0x1000)), 0, $nb, $secDir, 4) }
    $hdr = New-Object byte[] 40; $nm = [Text.Encoding]::ASCII.GetBytes($SECNAME); [Array]::Copy($nm, 0, $hdr, 0, $nm.Length)
    foreach ($q in @(@(8, 0x1000), @(12, $SECRVA), @(16, 0x1000), @(20, $rEnd), @(36, [uint32]3758096480))) { [Array]::Copy([BitConverter]::GetBytes([uint32]$q[1]), 0, $hdr, $q[0], 4) }
    [Array]::Copy($hdr, 0, $nb, $h5, 40)
    [Array]::Copy([BitConverter]::GetBytes([uint16]($ns + 1)), 0, $nb, $pe + 6, 2)
    [Array]::Copy([BitConverter]::GetBytes([uint32]($SECRVA + 0x1000)), 0, $nb, $oh + 56, 4)
    $b = $nb; $ns++; $so = $h5; "section $SECNAME added: RVA 0x{0:X}, raw 0x{1:X}, certificate moved to 0x{2:X}" -f $SECRVA, $rEnd, ($rEnd + 0x1000)
}
$raw = [BitConverter]::ToUInt32($b, $so + 20); if ([BitConverter]::ToUInt32($b, $so + 12) -ne $SECRVA) { throw 'section .ultra at another RVA' }
if (-not $installed) { for ($i = 0; $i -lt 0x300; $i++) { if ($b[$raw + $i]) { throw ('.ultra +0x{0:X} not empty' -f $i) } } }
$A = @{ D = $SECVA; RETP = $HP + 10; GLOBP = 0xF88C30; RETU = $HU + 9; FIND = 0xAA7E00; T = 0 }
$cbase = $SECVA + 0x100
$p = Get-Code (Get-AsmText $A $false) 'prod'; if ($p.Code.Length -gt 0x200) { throw "code too long ($($p.Code.Length))" }
$d = Get-Data; [Array]::Copy($d, 0, $b, $raw, $d.Length); [Array]::Copy($p.Code, 0, $b, $raw + 0x100, $p.Code.Length)
$jP = (Get-Jmp $HP ($cbase + $p.Lab.PP) 0xE9) + [byte[]](0x90, 0x90, 0x90, 0x90, 0x90)
$jA = (Get-Jmp $HA ($cbase + $p.Lab.AA) 0xE8) + [byte[]](0x90, 0x90)
$jU = (Get-Jmp $HU ($cbase + $p.Lab.UU) 0xE9) + [byte[]](0x90, 0x90, 0x90, 0x90)
[Array]::Copy($jP, 0, $b, $HP - 0x400000, 10); [Array]::Copy($jA, 0, $b, $HA - 0x400000, 7); [Array]::Copy($jU, 0, $b, $HU - 0x400000, 9)
[IO.File]::WriteAllBytes($Exe, $b)
"RUDDER_LAG $(if ($installed) { 'updated' } else { 'installed' }): $($p.Code.Length) B code at 0x{0:X}, T = clamp({1} * sqrt(mass t), {2}, {3}) s; exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)" -f $cbase, $C, $TMin, $TMax
