# 2026-12-03 RADAR_SPIN: ship hierarchy items whose Note is "radar_1" / "radar_2" turn at a constant speed about the vertical axis.
# The engine only animates csavar_1..4 (propellers, follow the throttle) and rudder / rudder_1 / rudder_2 (follow the helm):
#   registration 0x8346E0 (called once per ship from 0x823BCF): item = FindItem([[ship+360h]+160h], name) at 0x71AD50 (thiscall,
#     ret 4, 0 if missing), pointers kept at ship+106Ch..1084h.
#   per-frame part update 0x834E90 (ship, dt) from 0x825D7E: for each rudder: pos = item+E0h..E8h (0xB6E0A0), rotation matrix
#     from 0x467050(ecx = 4x4 matrix, a, yaw, c; ret 0Ch), translation = pos, item->vtable[38h](&matrix) (ret 4).
# Patch:
#   hook R 0x834816 (mov al,1; pop esi; ret; int3) -> REG: FindItem radar_1 / radar_2, keep {ship, [ship+360h], item1, item2,
#     angle1, angle2} in a hash table (2048 x 32 B, malloc'd once, pointer in .data slack TAB 0x109FF90). Entries are never
#     removed: a ship without radar overwrites its old entry with null items, so a new ship at a reused address never finds stale
#     items; the update also checks [ship+360h] against the stored value.
#   hook U 0x8350BD (mov al,[ebp+61h]; test al,al) -> UPD, after the rudders: angle += omega * dt (dt 0..0.5 s, so a paused game
#     stops the radar), wrapped to 0..2pi, same matrix building as the rudders (yaw = angle), then the two original instructions
#     and jmp 0x8350C2 (flags kept for its je).
# The radar item must have no rotation of its own in the model (the engine replaces the item's local matrix, as for rudders).
# Code assembled with MASM (Visual Studio ml.exe) from this script; REGP in cave 0xCE1400 (<= 0x200 B), UPDP + SPIN in 0xCE1E00, constants at 0xCE1FC0.
# Usage: radar_patch.ps1 [-Test] [-Off] [-Rpm1 12] [-Rpm2 24]   (negative rpm = other direction). Close the game first.
param([switch]$Off, [switch]$Test, [double]$Rpm1 = 12, [double]$Rpm2 = 24,
      [string]$Exe = 'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\battlestationspacific.exe')
$ErrorActionPreference = 'Stop'
$GameDir = Split-Path $Exe
$BK = "$GameDir\_ultra_tools\backup\pre_RADAR_SPIN_20261203"
$ML = 'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.16.27023\bin\HostX86\x86\ml.exe'
[uint32]$HR = 0x834816; [uint32]$HU = 0x8350BD; [uint32]$CAVE_R = 0xCE1400; [uint32]$CAVE = 0xCE1E00; [uint32]$KONST = 0xCE1FC0
$origR = 'B0-01-5E-C3-CC'; $origU = '8A-45-61-84-C0'

function Get-AsmText([hashtable]$A, [bool]$Stubs) {
    $h = { param($v) ('0{0:X}h' -f [uint32]$v) }
    $s = @"
.686
.xmm
.model flat
NMASK   EQU 2047
TAB     EQU $(& $h $A.TAB)
FINDI   EQU $(& $h $A.FIND)
ITEMPOS EQU $(& $h $A.POS)
ROTM    EQU $(& $h $A.ROT)
MALLOCF EQU $(& $h $A.MALLOC)
KOMEGA1 EQU $(& $h ($A.K + 0))
KOMEGA2 EQU $(& $h ($A.K + 4))
KTWOPI  EQU $(& $h ($A.K + 8))
KPHASE  EQU $(& $h ($A.K + 12))
KDTMAX  EQU $(& $h ($A.K + 16))
KRETU   EQU $(& $h ($A.K + 20))
KSTR1   EQU $(& $h ($A.K + 32))
KSTR2   EQU $(& $h ($A.K + 40))
.code
; ---- after the propeller / rudder registration: esi = ship, [esp] = saved esi
REGP:
    pushad
    mov     edi, dword ptr ds:[TAB]
    test    edi, edi
    jnz     r_have
    push    65536
    mov     eax, MALLOCF
    call    eax
    add     esp, 4
    test    eax, eax
    jz      r_done
    mov     edi, eax
    mov     ecx, 16384
    xor     eax, eax
    rep     stosd
    sub     edi, 65536
    mov     dword ptr ds:[TAB], edi
r_have:
    xor     ebx, ebx
    xor     ebp, ebp
    mov     eax, dword ptr [esi+360h]
    test    eax, eax
    jz      r_items
    mov     ecx, dword ptr [eax+160h]
    test    ecx, ecx
    jz      r_items
    push    ecx
    push    KSTR1
    mov     eax, FINDI
    call    eax
    mov     ebx, eax
    mov     ecx, dword ptr [esp]
    push    KSTR2
    mov     eax, FINDI
    call    eax
    mov     ebp, eax
    pop     ecx
r_items:
    push    ebp
    push    ebx
    mov     eax, esi
    shr     eax, 4
    and     eax, NMASK
    mov     ecx, 32
    xor     edx, edx
r_lp:
    mov     ebx, eax
    shl     ebx, 5
    add     ebx, edi
    cmp     dword ptr [ebx], esi
    je      r_store
    cmp     dword ptr [ebx], 0
    jne     r_next
    mov     edx, ebx
    jmp     r_nf
r_next:
    inc     eax
    and     eax, NMASK
    dec     ecx
    jnz     r_lp
r_nf:
    mov     ebx, edx
    test    ebx, ebx
    jnz     r_slot
    mov     eax, esi
    shr     eax, 4
    and     eax, NMASK
    shl     eax, 5
    lea     ebx, [edi+eax]
r_slot:
    mov     eax, dword ptr [esp]
    or      eax, dword ptr [esp+4]
    jz      r_clean
r_store:
    mov     dword ptr [ebx], esi
    mov     eax, dword ptr [esi+360h]
    mov     dword ptr [ebx+4], eax
    pop     eax
    mov     dword ptr [ebx+8], eax
    pop     eax
    mov     dword ptr [ebx+12], eax
    mov     eax, esi
    shr     eax, 4
    and     eax, 255
    cvtsi2ss xmm0, eax
    mulss   xmm0, dword ptr ds:[KPHASE]
    movss   dword ptr [ebx+16], xmm0
    movss   dword ptr [ebx+20], xmm0
    jmp     r_done
r_clean:
    add     esp, 8
r_done:
    popad
    mov     al, 1
    pop     esi
    ret

; ---- after the rudders in the per-frame part update: ebp = ship, dt at [esp+120h] (0x42AC60 pops its 8 bytes; 0x83553E reads dt there too)
UPDP:
    mov     eax, dword ptr ds:[TAB]
    test    eax, eax
    jz      u_out0
    pushad
    mov     edi, eax
    mov     eax, ebp
    shr     eax, 4
    and     eax, NMASK
    mov     ecx, 32
u_lp:
    mov     ebx, eax
    shl     ebx, 5
    add     ebx, edi
    mov     edx, dword ptr [ebx]
    cmp     edx, ebp
    je      u_found
    test    edx, edx
    jz      u_out
    inc     eax
    and     eax, NMASK
    dec     ecx
    jnz     u_lp
    jmp     u_out
u_found:
    mov     eax, dword ptr [ebp+360h]
    cmp     dword ptr [ebx+4], eax
    jne     u_out
    mov     esi, dword ptr [ebx+8]
    test    esi, esi
    jz      u_two
    lea     edx, [ebx+16]
    movss   xmm0, dword ptr [esp+140h]
    movss   xmm1, dword ptr ds:[KOMEGA1]
    call    SPIN
u_two:
    mov     esi, dword ptr [ebx+12]
    test    esi, esi
    jz      u_out
    lea     edx, [ebx+20]
    movss   xmm0, dword ptr [esp+140h]
    movss   xmm1, dword ptr ds:[KOMEGA2]
    call    SPIN
u_out:
    popad
u_out0:
    mov     al, byte ptr [ebp+61h]
    test    al, al
    jmp     dword ptr ds:[KRETU]

; xmm0 = dt, xmm1 = omega, edx = angle slot, esi = item.  Keeps ebx / ebp (callees are MSVC: ebx esi edi ebp kept).
SPIN:
    xorps   xmm2, xmm2
    comiss  xmm0, xmm2
    jbe     s_dt0
    comiss  xmm0, dword ptr ds:[KDTMAX]
    jbe     s_dtok
s_dt0:
    xorps   xmm0, xmm0
s_dtok:
    mulss   xmm0, xmm1
    addss   xmm0, dword ptr [edx]
    comiss  xmm0, dword ptr ds:[KTWOPI]
    jb      s_w1
    subss   xmm0, dword ptr ds:[KTWOPI]
s_w1:
    comiss  xmm0, xmm2
    jae     s_w2
    addss   xmm0, dword ptr ds:[KTWOPI]
s_w2:
    movss   dword ptr [edx], xmm0
    sub     esp, 80
    movss   dword ptr [esp+12], xmm0
    lea     eax, [esp]
    push    eax
    mov     ecx, esi
    mov     eax, ITEMPOS
    call    eax
    lea     edi, [esp+16]
    xor     eax, eax
    mov     ecx, 16
    rep     stosd
    mov     eax, 3F800000h
    mov     dword ptr [esp+16], eax
    mov     dword ptr [esp+36], eax
    mov     dword ptr [esp+56], eax
    mov     dword ptr [esp+76], eax
    push    0
    push    dword ptr [esp+16]
    push    0
    lea     ecx, [esp+28]
    mov     eax, ROTM
    call    eax
    mov     eax, dword ptr [esp]
    mov     dword ptr [esp+64], eax
    mov     eax, dword ptr [esp+4]
    mov     dword ptr [esp+68], eax
    mov     eax, dword ptr [esp+8]
    mov     dword ptr [esp+72], eax
    lea     eax, [esp+16]
    push    eax
    mov     ecx, esi
    mov     eax, dword ptr [esi]
    call    dword ptr [eax+38h]
    add     esp, 80
    ret
"@
    if ($Stubs) { $s += @"

; ---- test-only stubs (harness)
CFGI1   EQU $(& $h ($A.T + 0))
CFGI2   EQU $(& $h ($A.T + 4))
ROTCNT  EQU $(& $h ($A.T + 8))
ROTARG  EQU $(& $h ($A.T + 12))
SAVEB   EQU $(& $h ($A.T + 32))
SAVES   EQU $(& $h ($A.T + 36))
SAVED   EQU $(& $h ($A.T + 40))
RESZF   EQU $(& $h ($A.T + 44))
RESAL   EQU $(& $h ($A.T + 48))
RESB    EQU $(& $h ($A.T + 52))
RESS    EQU $(& $h ($A.T + 56))
RESD    EQU $(& $h ($A.T + 60))
RESAL1  EQU $(& $h ($A.T + 64))
RESESI  EQU $(& $h ($A.T + 68))
TSHIP   EQU $(& $h ($A.T + 72))
TDT     EQU $(& $h ($A.T + 76))
RESESP  EQU $(& $h ($A.T + 80))
SAVESP  EQU $(& $h ($A.T + 84))
FINDSTUB:
    mov     eax, dword ptr [esp+4]
    cmp     byte ptr [eax+6], 31h
    je      f1
    mov     eax, dword ptr ds:[CFGI2]
    ret     4
f1: mov     eax, dword ptr ds:[CFGI1]
    ret     4
POSSTUB:
    mov     eax, dword ptr [esp+4]
    mov     edx, dword ptr [ecx+0E0h]
    mov     dword ptr [eax], edx
    mov     edx, dword ptr [ecx+0E4h]
    mov     dword ptr [eax+4], edx
    mov     edx, dword ptr [ecx+0E8h]
    mov     dword ptr [eax+8], edx
    ret     4
ROTSTUB:
    inc     dword ptr ds:[ROTCNT]
    mov     eax, dword ptr [esp+4]
    mov     dword ptr ds:[ROTARG], eax
    mov     eax, dword ptr [esp+8]
    mov     dword ptr ds:[ROTARG+4], eax
    mov     dword ptr [ecx+4], eax
    mov     eax, dword ptr [esp+12]
    mov     dword ptr ds:[ROTARG+8], eax
    mov     edx, 0BADh
    ret     12
SETSTUB:
    push    esi
    push    edi
    mov     esi, dword ptr [esp+12]
    lea     edi, [ecx+100h]
    push    ecx
    mov     ecx, 16
    rep     movsd
    pop     ecx
    inc     dword ptr [ecx+140h]
    pop     edi
    pop     esi
    ret     4
DRVREG:
    pushad
    mov     dword ptr ds:[SAVESP], esp
    mov     ebx, 11111111h
    mov     edi, 22222222h
    mov     ebp, 33333333h
    call    d1call
    jmp     d1back
d1call:
    push    44444444h
    mov     esi, dword ptr ds:[TSHIP]
    jmp     REGP
d1back:
    mov     byte ptr ds:[RESAL1], al
    mov     dword ptr ds:[RESESI], esi
    mov     dword ptr ds:[RESB], ebx
    mov     dword ptr ds:[RESD], edi
    mov     dword ptr ds:[RESS], ebp
    mov     dword ptr ds:[RESESP], esp
    popad
    ret
DRVUPD:
    pushad
    mov     dword ptr ds:[SAVESP], esp
    sub     esp, 200h
    mov     eax, dword ptr ds:[TDT]
    mov     dword ptr [esp+120h], eax
    mov     ebp, dword ptr ds:[TSHIP]
    mov     ebx, 55555555h
    mov     esi, 66666666h
    mov     edi, 77777777h
    jmp     UPDP
LANDING:
    setz    byte ptr ds:[RESZF]
    mov     byte ptr ds:[RESAL], al
    mov     dword ptr ds:[RESB], ebx
    mov     dword ptr ds:[RESS], esi
    mov     dword ptr ds:[RESD], edi
    add     esp, 200h
    mov     dword ptr ds:[RESESP], esp
    popad
    ret
"@ }
    $s + "`r`nEND`r`n"
}

function Get-Code([string]$asm, [string]$tag) {
    $wd = Join-Path $env:TEMP "radar_patch_$tag"; [void](New-Item -ItemType Directory -Force $wd)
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
function Get-Konst([uint32]$retU) {
    $k = New-Object byte[] 64; $tp = [single](2 * [Math]::PI)
    [Array]::Copy([BitConverter]::GetBytes([single]($Rpm1 * 2 * [Math]::PI / 60)), 0, $k, 0, 4)
    [Array]::Copy([BitConverter]::GetBytes([single]($Rpm2 * 2 * [Math]::PI / 60)), 0, $k, 4, 4)
    [Array]::Copy([BitConverter]::GetBytes($tp), 0, $k, 8, 4)
    [Array]::Copy([BitConverter]::GetBytes([single]($tp / 256)), 0, $k, 12, 4)
    [Array]::Copy([BitConverter]::GetBytes([single]0.5), 0, $k, 16, 4)
    [Array]::Copy([BitConverter]::GetBytes($retU), 0, $k, 20, 4)
    $a = [Text.Encoding]::ASCII.GetBytes("radar_1"); [Array]::Copy($a, 0, $k, 32, 7)
    $a = [Text.Encoding]::ASCII.GetBytes("radar_2"); [Array]::Copy($a, 0, $k, 40, 7); , $k
}
function Get-Jmp([uint32]$from, [uint32]$to) { [byte[]](@(0xE9) + [BitConverter]::GetBytes([int]([int64]$to - [int64]($from + 5)))) }

if ($Test) {
    if ([IntPtr]::Size -ne 4) { & "$env:windir\SysWOW64\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Test -Rpm1 $Rpm1 -Rpm2 $Rpm2 -Exe $Exe; return }
    $src = @'
using System; using System.Runtime.InteropServices; using System.Text;
public static class RdTest {
    [DllImport("kernel32")] public static extern IntPtr VirtualAlloc(IntPtr a, UIntPtr n, uint t, uint p);
    [DllImport("kernel32")] static extern IntPtr LoadLibrary(string n);
    [DllImport("kernel32")] static extern IntPtr GetProcAddress(IntPtr m, string n);
    [UnmanagedFunctionPointer(CallingConvention.Cdecl)] public delegate void H();
    public static uint Malloc() { return (uint)GetProcAddress(LoadLibrary("msvcrt.dll"), "malloc").ToInt32(); }
    public static int R(uint a) { return Marshal.ReadInt32(new IntPtr((int)a)); }
    public static float F(uint a) { return BitConverter.ToSingle(BitConverter.GetBytes(R(a)), 0); }
    public static void W(uint a, int v) { Marshal.WriteInt32(new IntPtr((int)a), v); }
    public static void WF(uint a, float v) { W(a, BitConverter.ToInt32(BitConverter.GetBytes(v), 0)); }
    public static void Put(uint a, byte[] b) { Marshal.Copy(b, 0, new IntPtr((int)a), b.Length); }
    public static void Call(uint a) { ((H)Marshal.GetDelegateForFunctionPointer(new IntPtr((int)a), typeof(H)))(); }
}
'@
    Add-Type -TypeDefinition $src -Language CSharp
    $base = [uint32][RdTest]::VirtualAlloc([IntPtr]0x30000000, [UIntPtr][uint32]0x200000, 0x3000, 0x40).ToInt32(); if ($base -ne 0x30000000) { throw "alloc at 0x30000000 failed ($base)" }
    $code = [uint32]0x30001000; $K = [uint32]0x30000F00; $T = [uint32]0x30000E00; $TABA = [uint32]0x30000D00
    # pass 1 with dummy stub addresses to learn the label offsets, pass 2 with the real ones
    $A = @{ TAB = $TABA; FIND = 0; POS = 0; ROT = 0; MALLOC = [RdTest]::Malloc(); K = $K; T = $T }
    $p1 = Get-Code (Get-AsmText $A $true) 'test1'
    foreach ($n in 'FINDSTUB', 'POSSTUB', 'ROTSTUB', 'SETSTUB', 'DRVREG', 'DRVUPD', 'LANDING', 'REGP', 'UPDP') { if (-not $p1.Lab.ContainsKey($n)) { throw "label $n missing in listing" } }
    $A.FIND = $code + $p1.Lab.FINDSTUB; $A.POS = $code + $p1.Lab.POSSTUB; $A.ROT = $code + $p1.Lab.ROTSTUB
    $p = Get-Code (Get-AsmText $A $true) 'test2'; if ($p.Code.Length -ne $p1.Code.Length) { throw 'size changed between passes' }
    [RdTest]::Put($code, $p.Code); [RdTest]::Put($K, (Get-Konst ($code + $p.Lab.LANDING)))
    "test: production part $($p.Lab.FINDSTUB) bytes, labels REGP +$($p.Lab.REGP) UPDP +$($p.Lab.UPDP)"
    $bad = 0; function Test-It([string]$n, [bool]$ok) { if ($ok) { "ok    $n" } else { "WRONG $n"; $script:bad++ } }
    # fake objects: ship S (+360h -> model M, [M+160h] -> holder), items I1 I2 (vtable V with SETSTUB at +38h), positions at +E0h
    $S = [uint32]0x30100000; $M = [uint32]0x30108000; $HO = [uint32]0x3010A000; $I1 = [uint32]0x3010C000; $I2 = [uint32]0x3010D000; $V = [uint32]0x3010E000
    [RdTest]::W($S + 0x360, [int]$M); [RdTest]::W($M + 0x160, [int]$HO); [RdTest]::W($V + 0x38, [int]($code + $p.Lab.SETSTUB))
    foreach ($it in $I1, $I2) { [RdTest]::W($it, [int]$V) }; [RdTest]::WF($I1 + 0xE0, 1.5); [RdTest]::WF($I1 + 0xE4, 12.25); [RdTest]::WF($I1 + 0xE8, -3.0)
    [RdTest]::WF($I2 + 0xE0, -0.5); [RdTest]::WF($I2 + 0xE4, 9.0); [RdTest]::WF($I2 + 0xE8, 20.0)
    $w1 = [single]($Rpm1 * 2 * [Math]::PI / 60); $w2 = [single]($Rpm2 * 2 * [Math]::PI / 60); $tp = 2 * [Math]::PI
    function Invoke-Upd([single]$dt, [byte]$flag) { [RdTest]::W($T + 76, [BitConverter]::ToInt32([BitConverter]::GetBytes($dt), 0)); [RdTest]::W($T + 44, 0x77); [RdTest]::Put($S + 0x61, [byte[]]@($flag)); [RdTest]::Call($code + $p.Lab.DRVUPD) }
    function Invoke-Reg([uint32]$ship, [uint32]$i1, [uint32]$i2) { [RdTest]::W($T + 72, [int]$ship); [RdTest]::W($T, [int]$i1); [RdTest]::W($T + 4, [int]$i2); [RdTest]::Call($code + $p.Lab.DRVREG) }
    [RdTest]::W($T + 72, [int]$S); Invoke-Upd 0.1 1
    Test-It 'update before any registration: no table, flags from [ebp+61h] (al 1, ZF 0), registers kept' (([RdTest]::R($T + 48) -band 0xFF) -eq 1 -and ([RdTest]::R($T + 44) -band 0xFF) -eq 0 -and [RdTest]::R($T + 52) -eq 0x55555555 -and [RdTest]::R($T + 56) -eq 0x66666666 -and [RdTest]::R($T + 60) -eq 0x77777777 -and [RdTest]::R($T + 80) -eq [RdTest]::R($T + 84))
    Invoke-Reg $S $I1 $I2
    $tb = [uint32][RdTest]::R($TABA)
    Test-It "registration: al 1, esi restored, ebx/edi/ebp kept, stack balanced, table 0x$('{0:X}' -f $tb)" (([RdTest]::R($T + 64) -band 0xFF) -eq 1 -and [RdTest]::R($T + 68) -eq 0x44444444 -and [RdTest]::R($T + 52) -eq 0x11111111 -and [RdTest]::R($T + 60) -eq 0x22222222 -and [RdTest]::R($T + 56) -eq 0x33333333 -and [RdTest]::R($T + 80) -eq [RdTest]::R($T + 84) + 0 -and $tb -ne 0)
    $slot = $tb + (([uint32]($S -shr 4) -band 2047) -shl 5)
    Test-It 'entry {ship, model, item1, item2}' ([RdTest]::R($slot) -eq [int]$S -and [RdTest]::R($slot + 4) -eq [int]$M -and [RdTest]::R($slot + 8) -eq [int]$I1 -and [RdTest]::R($slot + 12) -eq [int]$I2)
    $a1 = [RdTest]::F($slot + 16); $a2 = [RdTest]::F($slot + 20)
    Invoke-Upd 0.1 0
    $n1 = [RdTest]::F($slot + 16); $n2 = [RdTest]::F($slot + 20)
    function Get-AngErr([double]$x, [double]$e) { $d = ($x - $e) % $tp; if ($d -gt [Math]::PI) { $d -= $tp }; if ($d -lt -[Math]::PI) { $d += $tp }; [Math]::Abs($d) }
    Test-It ("angles +omega*dt (mod 2pi): {0:F4} -> {1:F4}, {2:F4} -> {3:F4}" -f $a1, $n1, $a2, $n2) ((Get-AngErr $n1 ($a1 + 0.1 * $w1)) -lt 1e-5 -and (Get-AngErr $n2 ($a2 + 0.1 * $w2)) -lt 1e-5 -and $n1 -ge 0 -and $n2 -ge 0)
    Test-It 'flags from [ebp+61h] = 0: ZF 1, al 0; registers kept, stack balanced' (([RdTest]::R($T + 44) -band 0xFF) -eq 1 -and ([RdTest]::R($T + 48) -band 0xFF) -eq 0 -and [RdTest]::R($T + 52) -eq 0x55555555 -and [RdTest]::R($T + 56) -eq 0x66666666 -and [RdTest]::R($T + 60) -eq 0x77777777 -and [RdTest]::R($T + 80) -eq [RdTest]::R($T + 84))
    $m1 = $I1 + 0x100; $m2 = $I2 + 0x100
    Test-It ("item1 matrix: yaw arg {0:F4}, rotation args (0, yaw, 0), translation (1.5, 12.25, -3), m33 1" -f [RdTest]::F($m1 + 4)) ([Math]::Abs([RdTest]::F($m1 + 4) - $n1) -lt 1e-6 -and [RdTest]::F($m1 + 48) -eq 1.5 -and [RdTest]::F($m1 + 52) -eq 12.25 -and [RdTest]::F($m1 + 56) -eq -3.0 -and [RdTest]::F($m1 + 60) -eq 1.0 -and [RdTest]::F($m1) -eq 1.0 -and [RdTest]::F($m1 + 20) -eq 1.0 -and [RdTest]::F($m1 + 40) -eq 1.0 -and [RdTest]::R($T + 12) -eq 0 -and [RdTest]::R($T + 20) -eq 0)
    Test-It 'item2 matrix: translation (-0.5, 9, 20), set once per item per update' ([RdTest]::F($m2 + 48) -eq -0.5 -and [RdTest]::F($m2 + 52) -eq 9.0 -and [RdTest]::F($m2 + 56) -eq 20.0 -and [RdTest]::R($I1 + 0x140) -eq 1 -and [RdTest]::R($I2 + 0x140) -eq 1)
    for ($i = 0; $i -lt 400; $i++) { Invoke-Upd 0.25 1 }
    $z1 = [RdTest]::F($slot + 16); $z2 = [RdTest]::F($slot + 20)
    $e1 = ($n1 + 400 * 0.25 * $w1) % $tp; $e2 = ($n2 + 400 * 0.25 * $w2) % $tp
    Test-It ("400 x 0.25 s: angles wrapped to 0..2pi ({0:F3} vs {1:F3}, {2:F3} vs {3:F3})" -f $z1, $e1, $z2, $e2) ($z1 -ge 0 -and $z1 -lt $tp -and $z2 -ge 0 -and $z2 -lt $tp -and (Get-AngErr $z1 $e1) -lt 2e-3 -and (Get-AngErr $z2 $e2) -lt 2e-3)
    foreach ($bd in @(0.0, -0.3, 2.0, [single]::NaN)) { $b0 = [RdTest]::F($slot + 16); Invoke-Upd ([single]$bd) 1; Test-It "dt $bd -> angle unchanged" ([RdTest]::F($slot + 16) -eq $b0) }
    $c1 = [RdTest]::R($I1 + 0x140); [RdTest]::W($S + 0x360, [int]($M + 4)); Invoke-Upd 0.1 1; [RdTest]::W($S + 0x360, [int]$M)
    Test-It 'model changed (reused address): no matrix set' ([RdTest]::R($I1 + 0x140) -eq $c1)
    Invoke-Reg $S 0 $I2; Invoke-Upd 0.1 1
    Test-It 're-registered with radar_2 only: item1 0, item2 still turns' ([RdTest]::R($slot + 8) -eq 0 -and [RdTest]::R($I1 + 0x140) -eq $c1 -and [RdTest]::R($I2 + 0x140) -gt $c1)
    Invoke-Reg $S 0 0; $c2 = [RdTest]::R($I2 + 0x140); Invoke-Upd 0.1 1
    Test-It 're-registered without radar: entry kept as tombstone, nothing set' ([RdTest]::R($slot) -eq [int]$S -and [RdTest]::R($slot + 8) -eq 0 -and [RdTest]::R($slot + 12) -eq 0 -and [RdTest]::R($I2 + 0x140) -eq $c2)
    $S2 = [uint32]0x30180000; [RdTest]::W($S2 + 0x360, [int]$M); Invoke-Reg $S2 0 0; [RdTest]::W($T + 72, [int]$S2)
    $hit = 0; for ($q = 0; $q -lt 2048; $q++) { if ([RdTest]::R($tb + $q * 32) -eq [int]$S2) { $hit++ } }; Test-It 'ship without radar, never seen: no entry written (whole table scanned)' ($hit -eq 0)
    $cA = [RdTest]::R($I1 + 0x140); Invoke-Upd 0.1 1; Test-It 'update of that ship: nothing set, registers kept' ([RdTest]::R($I1 + 0x140) -eq $cA -and [RdTest]::R($T + 52) -eq 0x55555555 -and [RdTest]::R($T + 80) -eq [RdTest]::R($T + 84))
    # collisions: ships 0x8000 apart share a home slot (2048 x 16 B); 40 of them overflow the 32-slot window
    # slot 0 already holds S (tombstone); ships 0..30 take slots 1..31 (24 is S itself), 32..39 overwrite slot 0 in turn
    $found = @(); $ships = @(); for ($i = 0; $i -lt 40; $i++) { $sx = [uint32](0x30040000 + $i * 0x8000); $ships += $sx; if ($sx -ne $S) { [RdTest]::W($sx + 0x360, [int]$M) }; Invoke-Reg $sx $I1 0 }
    for ($i = 0; $i -lt 40; $i++) { $c0 = [RdTest]::R($I1 + 0x140); [RdTest]::W($T + 72, [int]$ships[$i]); Invoke-Upd 0.1 1; if ([RdTest]::R($I1 + 0x140) -eq $c0 + 1) { $found += $i } }
    $want = @(0..23) + @(25..31) + @(39)   # S (24) lost its slot 0 to the overflow writes, 32..38 overwritten by later ones
    Test-It "collisions: 40 ships on one home slot -> found $($found.Count) ($(($found | % { $_ }) -join ','))" ((Compare-Object $found $want) -eq $null)
    Test-It 'stack balanced after all calls' ([RdTest]::R($T + 80) -eq [RdTest]::R($T + 84))
    if ($bad) { "FAILURES $bad" } else { 'ALL OK' }
    return
}

if (Get-Process | Where-Object { $_.ProcessName -match 'battlestations' }) { throw 'close the game first' }
$b = [IO.File]::ReadAllBytes($Exe)
function Get-At([uint32]$va, [int]$n) { [BitConverter]::ToString($b, [int]($va - 0x400000), $n) }
if ($Off) {
    if (-not (Test-Path "$BK\battlestationspacific.exe")) { throw 'no backup' }
    $o = [IO.File]::ReadAllBytes("$BK\battlestationspacific.exe")
    foreach ($r in @(@($HR, 5), @($HU, 5), @($CAVE_R, 0x200), @($CAVE, 0x200))) { [Array]::Copy($o, $r[0] - 0x400000, $b, $r[0] - 0x400000, $r[1]) }
    [IO.File]::WriteAllBytes($Exe, $b); "RADAR_SPIN off, exe MD5 $((Get-FileHash $Exe -Algorithm MD5).Hash)"; return
}
# The blob is REGP (offset 0 .. UPDP) then UPDP + SPIN; no branch crosses that boundary (REGP calls nothing of its own), so the
# two parts go to two caves: REGP -> 0xCE1400 (free, between the HEEL limit 0xCE1400 and GUNAIM 0xCE1600), UPDP+SPIN -> 0xCE1E00.
$A = @{ TAB = 0x109FF90; FIND = 0x71AD50; POS = 0xB6E0A0; ROT = 0x467050; MALLOC = 0xBF681B; K = $KONST; T = 0 }
$p = Get-Code (Get-AsmText $A $false) 'prod'
if ($p.Lab.REGP -ne 0) { throw 'REGP not at offset 0' }
$cR = New-Object byte[] $p.Lab.UPDP; [Array]::Copy($p.Code, 0, $cR, 0, $cR.Length)
$cU = New-Object byte[] ($p.Code.Length - $p.Lab.UPDP); [Array]::Copy($p.Code, $p.Lab.UPDP, $cU, 0, $cU.Length)
if ($cR.Length -gt 0x200 -or $cU.Length -gt ($KONST - $CAVE)) { throw "parts too long ($($cR.Length) / $($cU.Length))" }
$k = Get-Konst ($HU + 5)
$jR = Get-Jmp $HR $CAVE_R; $jU = Get-Jmp $HU $CAVE
$installed = (Get-At $HR 1) -eq 'E9' -and (Get-At $HU 1) -eq 'E9'
if (-not $installed) {
    if ((Get-At $HR 5) -ne $origR -or (Get-At $HU 5) -ne $origU) { throw "hook bytes not as expected: $(Get-At $HR 5) / $(Get-At $HU 5)" }
    foreach ($cv in $CAVE_R, $CAVE) { for ($i = 0; $i -lt 0x200; $i++) { if ($b[$cv - 0x400000 + $i]) { throw ('code cave 0x{0:X} not empty' -f $cv) } } }
    [void][IO.Directory]::CreateDirectory($BK); if (-not (Test-Path "$BK\battlestationspacific.exe")) { Copy-Item $Exe "$BK\battlestationspacific.exe" }
}
$md5Old = (Get-FileHash $Exe -Algorithm MD5).Hash
[Array]::Copy($cR, 0, $b, $CAVE_R - 0x400000, $cR.Length); [Array]::Copy($cU, 0, $b, $CAVE - 0x400000, $cU.Length); [Array]::Copy($k, 0, $b, $KONST - 0x400000, $k.Length)
[Array]::Copy($jR, 0, $b, $HR - 0x400000, 5); [Array]::Copy($jU, 0, $b, $HU - 0x400000, 5)
[IO.File]::WriteAllBytes($Exe, $b)
"RADAR_SPIN $(if ($installed) { 'updated' } else { 'installed' }): REG $($cR.Length) B at 0x{0:X}, UPD $($cU.Length) B at 0x{1:X}, rpm $Rpm1 / $Rpm2; exe MD5 $md5Old -> $((Get-FileHash $Exe -Algorithm MD5).Hash)" -f $CAVE_R, $CAVE
