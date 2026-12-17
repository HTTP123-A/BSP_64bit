// islands.cpp - the last pieces that do not become clean C++: the lifter body as a named C++ function, the x86 as a comment.
// Wired through replace.ini (owner "islands"); with the line =0 the plain lifter body runs, which is the same code.
// Written by autocpp from fn_tools/ora/gen (the lifter output of bsp_hybrid.exe).
// Only real function entries are islands (class 46): a piece from the middle of a function (793560, 865284, 8657A3, BF3ACC)
// stays inside its parent's lifter body, which already jumps to it with the parent's own frame.
// x32lift.h: types come with reg_common.inc (clean.h) in this tree, the body macros from lift_macros.h
#include "x64/reg_common.inc"   // include path clean\ (B10.7)
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "lift_macros.h"

namespace x32 {
extern Fn s_004FBD20;
extern Fn s_00581290;
extern Fn s_006E3F90;
extern Fn s_007BCCF0;
extern Fn s_007EEF30;
extern Fn s_00908A30;
extern Fn s_00A48F00;
extern Fn s_00A4CA40;
extern Fn s_00BD2F10;
extern Fn s_00BF6713;
extern Fn s_0125162A;

// ---- 007C0D90 Weapons_FireGroupLoop_Island
// Range: 7C0D90..12516B8 (the instructions reachable from the entry; the code of a tail-jump target and patch asm included). Who jumps in: 007CE040 (call).
// Why it stays low level: our weapon patch WPNCYCLE6 is part of bsp_hybrid.exe. At 7C0DC9 and 7C0E19 it puts jmp instructions to
// its own asm at 01251657 / 0125167D, and the lifter took that asm into this body (labels L_01251657, L_01251670, L_0125167D,
// L_012516B2). A clean C++ text would follow the original game bytes and lose the patch. The judge cannot compare it either.
// How the wpn patch keeps working: this island IS the lifted hybrid body, so it runs exactly what runs today with the =0 line
// (the lifter body). The jumps into the patch asm stay, and nothing else is in between. When the C++ wpn feature (game/features/wpn.h,
// still open in the 64-bit build) is finished, it takes over at those two places: at L_01251657 (filt: esi = device,
// ebp = plane; skip the device or go on with mov eax,[esi]; mov edx,[eax+210h]) and at L_0125167D (after: stock path
// mov eax,[ebp]; mov edx,[eax+5Ch]; or next device / loop end). Those are the only two lines to change here.
// x86:
//   7C0D90  sub esp, 0x20
//   7C0D93  xorps xmm0, xmm0
//   7C0D96  push ebp
//   7C0D97  mov ebp, ecx
//   7C0D99  push esi
//   7C0D9A  mov esi, dword ptr [ebp + 0x48]
//   7C0D9D  test esi, esi
//   7C0D9F  mov byte ptr [esp + 0xb], 0
//   7C0DA4  movss dword ptr [esp + 0xc], xmm0
//   7C0DAA  je 0x7c0f08
//   7C0DB0  push edi
//   7C0DB1  mov edi, dword ptr [esp + 0x10]
//   7C0DB5  push ebx
//   7C0DB6  mov eax, dword ptr [esi]
//   7C0DB8  mov edx, dword ptr [eax + 0x5c]
//   7C0DBB  push 0x25
//   7C0DBD  mov ecx, esi
//   7C0DBF  call edx
//   7C0DC1  test al, al
//   7C0DC3  je 0x7c0ece
//   7C0DC9  jmp 0x1251657
//   7C0DD1  push 0
//   7C0DD3  push 0x2a
//   7C0DD5  mov ecx, esi
//   7C0DD7  call edx
//   7C0DD9  test al, al
//   7C0DDB  je 0x7c0ece
//   7C0DE1  mov eax, dword ptr [esi]
//   7C0DE3  mov edx, dword ptr [eax + 0x1fc]
//   7C0DE9  mov ecx, esi
//   7C0DEB  call edx
//   7C0DED  test al, al
//   7C0DEF  jne 0x7c0ece
//   7C0DF5  mov eax, dword ptr [esi]
//   7C0DF7  mov edx, dword ptr [eax + 0x220]
//   7C0DFD  push 0
//   7C0DFF  mov ecx, esi
//   7C0E01  call edx
//   7C0E03  fld dword ptr [esp + 0x14]
//   7C0E07  mov edi, eax
//   7C0E09  mov eax, dword ptr [esi]
//   7C0E0B  mov edx, dword ptr [eax + 0x1f0]
//   7C0E11  push ecx
//   7C0E12  mov ecx, esi
//   7C0E14  fstp dword ptr [esp]
//   7C0E17  call edx
//   7C0E19  jmp 0x125167d
//   7C0E1F  push 0x10
//   7C0E21  mov ecx, ebp
//   7C0E23  mov byte ptr [esp + 0x17], 1
//   7C0E28  call edx
//   7C0E2A  test al, al
//   7C0E2C  je 0x7c0ee0
//   7C0E32  mov eax, dword ptr [edi]
//   7C0E34  mov edx, dword ptr [eax + 8]
//   7C0E37  push 0x2c
//   7C0E39  mov ecx, edi
//   7C0E3B  call edx
//   7C0E3D  test al, al
//   7C0E3F  jne 0x7c0ee0
//   7C0E45  mov eax, dword ptr [edi]
//   7C0E47  mov edx, dword ptr [eax + 8]
//   7C0E4A  push 0x2b
//   7C0E4C  mov ecx, edi
//   7C0E4E  call edx
//   7C0E50  test al, al
//   7C0E52  jne 0x7c0ee0
//   7C0E58  mov eax, dword ptr [edi]
//   7C0E5A  mov edx, dword ptr [eax + 8]
//   7C0E5D  push 0x33
//   7C0E5F  mov ecx, edi
//   7C0E61  call edx
//   7C0E63  test al, al
//   7C0E65  jne 0x7c0ee0
//   7C0E67  fld dword ptr [0xce6448]
//   7C0E6D  mov ebx, dword ptr [ebp + 0x538]
//   7C0E73  sub esp, 8
//   7C0E76  fstp dword ptr [esp + 4]
//   7C0E7A  mov ecx, 1
//   7C0E7F  fld dword ptr [0xce3860]
//   7C0E85  fstp dword ptr [esp]
//   7C0E88  call 0xbd2f10
//   7C0E8D  fmul dword ptr [ebx + 0x1f4]
//   7C0E93  mov eax, dword ptr [edi]
//   7C0E95  mov edx, dword ptr [eax + 8]
//   7C0E98  push 0x31
//   7C0E9A  fadd dword ptr [esp + 0x18]
//   7C0E9E  mov ecx, edi
//   7C0EA0  fstp dword ptr [esp + 0x18]
//   7C0EA4  call edx
//   7C0EA6  test al, al
//   7C0EA8  je 0x7c0ece
//   7C0EAA  mov eax, dword ptr [ebp]
//   7C0EAD  mov edx, dword ptr [eax + 0x34]
//   7C0EB0  lea ecx, [esp + 0x18]
//   7C0EB4  push ecx
//   7C0EB5  mov ecx, ebp
//   7C0EB7  call edx
//   7C0EB9  push eax
//   7C0EBA  lea eax, [esp + 0x28]
//   7C0EBE  push eax
//   7C0EBF  mov ecx, ebp
//   7C0EC1  call 0x7bccf0
//   7C0EC6  push eax
//   7C0EC7  mov ecx, esi
//   7C0EC9  call 0x6e3f90
//   7C0ECE  mov esi, dword ptr [esi + 0x44]
//   7C0ED1  test esi, esi
//   7C0ED3  jne 0x7c0db6
//   7C0ED9  cmp byte ptr [esp + 0x13], 0
//   7C0EDE  je 0x7c0f06
//   7C0EE0  test edi, edi
//   7C0EE2  mov byte ptr [ebp + 0xc25], 1
//   7C0EE9  je 0x7c0efa
//   7C0EEB  mov edx, dword ptr [edi]
//   7C0EED  mov eax, dword ptr [edx + 8]
//   7C0EF0  push 0x33
//   7C0EF2  mov ecx, edi
//   7C0EF4  call eax
//   7C0EF6  test al, al
//   7C0EF8  jne 0x7c0f06
//   7C0EFA  mov ecx, dword ptr [ebp + 0x9d4]
//   7C0F00  push ebp
//   7C0F01  call 0x7eef30
//   7C0F06  pop ebx
//   7C0F07  pop edi
//   7C0F08  pop esi
//   7C0F09  pop ebp
//   7C0F0A  add esp, 0x20
//   7C0F0D  ret 
//   1251657  call 0x125162a
//   125165C  jne 0x1251670
//   125165E  mov eax, dword ptr [esi + 0x3f4]
//   1251664  cmp eax, dword ptr [0x125500c]
//   125166A  jne 0x7c0ece
//   1251670  mov eax, dword ptr [esi]
//   1251672  mov edx, dword ptr [eax + 0x210]
//   1251678  jmp 0x7c0dd1
//   125167D  call 0x125162a
//   1251682  jne 0x12516b2
//   1251684  mov byte ptr [esp + 0x13], 1
//   1251689  mov eax, dword ptr [esi + 0x3f4]
//   125168F  cmp dword ptr [eax + 0xe0], 0x3f800000
//   1251699  jge 0x7c0ee0
//   125169F  fld dword ptr [esp + 0x14]
//   12516A3  fadd dword ptr [0x12516bd]
//   12516A9  fstp dword ptr [esp + 0x14]
//   12516AD  jmp 0x7c0ece
//   12516B2  mov eax, dword ptr [ebp]
//   12516B5  mov edx, dword ptr [eax + 0x5c]
//   12516B8  jmp 0x7c0e1f
void Weapons_FireGroupLoop_Island(Cpu& c) {
    REGS_ TK(0x007C0D90u);
    esp = esp - 0x20u;
    memset(&c.x[0], 0, 16);
    esp -= 4; m32(esp) = ebp;
    ebp = ecx;
    esp -= 4; m32(esp) = esi;
    esi = m32(ebp + 0x48u);
    { u32 r_ = (u32)(esi); zf = r_ == 0; }
    m8(esp + 0xbu) = (u8)(0x0u);
    m32(esp + 0xcu) = c.x[0].u[0];
    if (zf) goto L_007C0F08;
    esp -= 4; m32(esp) = edi;
    edi = m32(esp + 0x10u);
    esp -= 4; m32(esp) = ebx;
L_007C0DB6:; TK(0x007C0DB6u);
    eax = m32(esi);
    edx = m32(eax + 0x5cu);
    esp -= 4; m32(esp) = 0x25u;
    ecx = esi;
    CALLI(0x007C0DC1u, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (zf) goto L_007C0ECE;
    goto L_01251657;
L_007C0DD1:; TK(0x007C0DD1u);
    esp -= 4; m32(esp) = 0x0u;
    esp -= 4; m32(esp) = 0x2au;
    ecx = esi;
    CALLI(0x007C0DD9u, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (zf) goto L_007C0ECE;
    eax = m32(esi);
    edx = m32(eax + 0x1fcu);
    ecx = esi;
    CALLI(0x007C0DEDu, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (!zf) goto L_007C0ECE;
    eax = m32(esi);
    edx = m32(eax + 0x220u);
    esp -= 4; m32(esp) = 0x0u;
    ecx = esi;
    CALLI(0x007C0E03u, edx, 0, 0);
    FPUSH((double)mf(esp + 0x14u));
    edi = eax;
    eax = m32(esi);
    edx = m32(eax + 0x1f0u);
    esp -= 4; m32(esp) = ecx;
    ecx = esi;
    mf(esp) = (float)ST(0); FPOP();
    CALLI(0x007C0E19u, edx, 0, 0);
    goto L_0125167D;
L_007C0E1F:; TK(0x007C0E1Fu);
    esp -= 4; m32(esp) = 0x10u;
    ecx = ebp;
    m8(esp + 0x17u) = (u8)(0x1u);
    CALLI(0x007C0E2Au, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (zf) goto L_007C0EE0;
    eax = m32(edi);
    edx = m32(eax + 0x8u);
    esp -= 4; m32(esp) = 0x2cu;
    ecx = edi;
    CALLI(0x007C0E3Du, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (!zf) goto L_007C0EE0;
    eax = m32(edi);
    edx = m32(eax + 0x8u);
    esp -= 4; m32(esp) = 0x2bu;
    ecx = edi;
    CALLI(0x007C0E50u, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (!zf) goto L_007C0EE0;
    eax = m32(edi);
    edx = m32(eax + 0x8u);
    esp -= 4; m32(esp) = 0x33u;
    ecx = edi;
    CALLI(0x007C0E63u, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (!zf) goto L_007C0EE0;
    FPUSH((double)mf(0xce6448u));
    ebx = m32(ebp + 0x538u);
    esp = esp - 0x8u;
    mf(esp + 0x4u) = (float)ST(0); FPOP();
    ecx = 0x1u;
    FPUSH((double)mf(0xce3860u));
    mf(esp) = (float)ST(0); FPOP();
    CALLF(0x007C0E8Du, s_00BD2F10, 0x00BD2F10u, 0, 0);
    ST(0) = x32::xmul(c.cw, ST(0), (double)mf(ebx + 0x1f4u));
    eax = m32(edi);
    edx = m32(eax + 0x8u);
    esp -= 4; m32(esp) = 0x31u;
    ST(0) = x32::xadd(c.cw, ST(0), (double)mf(esp + 0x18u));
    ecx = edi;
    mf(esp + 0x18u) = (float)ST(0); FPOP();
    CALLI(0x007C0EA6u, edx, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (zf) goto L_007C0ECE;
    eax = m32(ebp);
    edx = m32(eax + 0x34u);
    ecx = esp + 0x18u;
    esp -= 4; m32(esp) = ecx;
    ecx = ebp;
    CALLI(0x007C0EB9u, edx, 0, 0);
    esp -= 4; m32(esp) = eax;
    eax = esp + 0x28u;
    esp -= 4; m32(esp) = eax;
    ecx = ebp;
    CALLF(0x007C0EC6u, s_007BCCF0, 0x007BCCF0u, 0, 0);
    esp -= 4; m32(esp) = eax;
    ecx = esi;
    CALLF(0x007C0ECEu, s_006E3F90, 0x006E3F90u, 0, 0);
L_007C0ECE:; TK(0x007C0ECEu);
    esi = m32(esi + 0x44u);
    { u32 r_ = (u32)(esi); zf = r_ == 0; }
    if (!zf) goto L_007C0DB6;
    { u8 a_ = (u8)(m8(esp + 0x13u)), b_ = (u8)(0x0u); zf = a_ == b_; }
    if (zf) goto L_007C0F06;
L_007C0EE0:; TK(0x007C0EE0u);
    { u32 r_ = (u32)(edi); zf = r_ == 0; }
    m8(ebp + 0xc25u) = (u8)(0x1u);
    if (zf) goto L_007C0EFA;
    edx = m32(edi);
    eax = m32(edx + 0x8u);
    esp -= 4; m32(esp) = 0x33u;
    ecx = edi;
    CALLI(0x007C0EF6u, eax, 0, 0);
    { u8 r_ = (u8)((u8)eax); zf = r_ == 0; }
    if (!zf) goto L_007C0F06;
L_007C0EFA:; TK(0x007C0EFAu);
    ecx = m32(ebp + 0x9d4u);
    esp -= 4; m32(esp) = ebp;
    CALLF(0x007C0F06u, s_007EEF30, 0x007EEF30u, 0, 0);
L_007C0F06:; TK(0x007C0F06u);
    ebx = m32(esp); esp += 4;
    edi = m32(esp); esp += 4;
L_007C0F08:; TK(0x007C0F08u);
    esi = m32(esp); esp += 4;
    ebp = m32(esp); esp += 4;
    esp = esp + 0x20u;
    RET(0);
L_01251657:; TK(0x01251657u);
    CALLF(0x0125165Cu, s_0125162A, 0x0125162Au, 0, 0); cf = c.fl & 1u; zf = (c.fl >> 1) & 1u; sf = (c.fl >> 2) & 1u; of = (c.fl >> 3) & 1u; pf = (c.fl >> 4) & 1u; lt = (c.fl >> 5) & 1u;
    if (!zf) goto L_01251670;
    eax = m32(esi + 0x3f4u);
    { u32 a_ = (u32)(eax), b_ = (u32)(m32(0x125500cu)); zf = a_ == b_; }
    if (!zf) goto L_007C0ECE;
L_01251670:; TK(0x01251670u);
    eax = m32(esi);
    edx = m32(eax + 0x210u);
    goto L_007C0DD1;
L_0125167D:; TK(0x0125167Du);
    CALLF(0x01251682u, s_0125162A, 0x0125162Au, 0, 0); cf = c.fl & 1u; zf = (c.fl >> 1) & 1u; sf = (c.fl >> 2) & 1u; of = (c.fl >> 3) & 1u; pf = (c.fl >> 4) & 1u; lt = (c.fl >> 5) & 1u;
    if (!zf) goto L_012516B2;
    m8(esp + 0x13u) = (u8)(0x1u);
    eax = m32(esi + 0x3f4u);
    { u32 a_ = (u32)(m32(eax + 0xe0u)), b_ = (u32)(0x3f800000u); lt = (s32)a_ < (s32)b_; }
    if (!lt) goto L_007C0EE0;
    FPUSH((double)mf(esp + 0x14u));
    ST(0) = x32::xadd(c.cw, ST(0), (double)mf(0x12516bdu));
    mf(esp + 0x14u) = (float)ST(0); FPOP();
    goto L_007C0ECE;
L_012516B2:; TK(0x012516B2u);
    eax = m32(ebp);
    edx = m32(eax + 0x5cu);
    goto L_007C0E1F;
}

// ---- 0090CB40 Function_90CB40_Island
// Range: 90CB40..90CDCB (the instructions reachable from the entry; the code of a tail-jump target and patch asm included). Who jumps in: 007F78C0, 007F9540 (calls).
// Why it stays low level: the writer gives no text for it (autocpp rounds 9i2/9j: "not written"), and the judge sees no
// returning case (394 of 406 cases end in the CRT's _invalid_parameter at BF7A5F). It is not reached in any recording.
// x86:
//   90CB40  sub esp, 0x14
//   90CB43  push ebx
//   90CB44  push ebp
//   90CB45  push esi
//   90CB46  mov esi, dword ptr [esp + 0x24]
//   90CB4A  push edi
//   90CB4B  sub esp, 8
//   90CB4E  mov eax, esp
//   90CB50  mov dword ptr [eax], 0
//   90CB56  mov dword ptr [eax + 4], 0xd1876c
//   90CB5D  mov eax, dword ptr [esi]
//   90CB5F  mov edx, dword ptr [eax + 4]
//   90CB62  mov ebp, ecx
//   90CB64  mov ecx, esi
//   90CB66  mov dword ptr [esp + 0x18], ebp
//   90CB6A  call edx
//   90CB6C  mov eax, dword ptr [ebp + 0x10]
//   90CB6F  mov edi, dword ptr [eax]
//   90CB71  add ebp, 0xc
//   90CB74  mov ebx, ebp
//   90CB76  mov dword ptr [esp + 0x18], edi
//   90CB7A  mov dword ptr [esp + 0x14], ebx
//   90CB7E  mov edi, edi
//   90CB80  test ebx, ebx
//   90CB82  mov eax, dword ptr [ebp + 4]
//   90CB85  mov dword ptr [esp + 0x20], eax
//   90CB89  je 0x90cb8f
//   90CB8B  cmp ebx, ebp
//   90CB8D  je 0x90cb94
//   90CB8F  call 0xbf6713
//   90CB94  cmp edi, dword ptr [esp + 0x20]
//   90CB98  je 0x90cbfe
//   90CB9A  test ebx, ebx
//   90CB9C  jne 0x90cba3
//   90CB9E  call 0xbf6713
//   90CBA3  cmp edi, dword ptr [ebx + 4]
//   90CBA6  jne 0x90cbad
//   90CBA8  call 0xbf6713
//   90CBAD  mov ecx, dword ptr [edi + 0x14]
//   90CBB0  sub esp, 8
//   90CBB3  mov eax, esp
//   90CBB5  mov dword ptr [eax], 1
//   90CBBB  mov dword ptr [eax + 4], ecx
//   90CBBE  cmp edi, dword ptr [ebx + 4]
//   90CBC1  jne 0x90cbc8
//   90CBC3  call 0xbf6713
//   90CBC8  sub esp, 8
//   90CBCB  mov eax, esp
//   90CBCD  mov dword ptr [eax], 0
//   90CBD3  mov edi, dword ptr [edi + 0x10]
//   90CBD6  test edi, edi
//   90CBD8  jne 0x90cbdf
//   90CBDA  mov edi, 0xf899a0
//   90CBDF  mov dword ptr [eax + 4], edi
//   90CBE2  mov edx, dword ptr [esi]
//   90CBE4  mov eax, dword ptr [edx + 0xc]
//   90CBE7  mov ecx, esi
//   90CBE9  call eax
//   90CBEB  lea ecx, [esp + 0x14]
//   90CBEF  call 0x4fbd20
//   90CBF4  mov edi, dword ptr [esp + 0x18]
//   90CBF8  mov ebx, dword ptr [esp + 0x14]
//   90CBFC  jmp 0x90cb80
//   90CBFE  mov edx, dword ptr [esi]
//   90CC00  mov eax, dword ptr [edx + 8]
//   90CC03  mov ecx, esi
//   90CC05  call eax
//   90CC07  sub esp, 8
//   90CC0A  mov eax, esp
//   90CC0C  mov dword ptr [eax], 0
//   90CC12  mov dword ptr [eax + 4], 0xd18760
//   90CC19  mov edx, dword ptr [esi]
//   90CC1B  mov eax, dword ptr [edx + 4]
//   90CC1E  mov ecx, esi
//   90CC20  call eax
//   90CC22  mov ebp, dword ptr [esp + 0x10]
//   90CC26  mov eax, dword ptr [ebp + 0x1c]
//   90CC29  mov edi, dword ptr [eax]
//   90CC2B  add ebp, 0x18
//   90CC2E  mov ebx, ebp
//   90CC30  mov dword ptr [esp + 0x18], edi
//   90CC34  mov dword ptr [esp + 0x14], ebx
//   90CC38  jmp 0x90cc40
//   90CC40  test ebx, ebx
//   90CC42  mov ecx, dword ptr [ebp + 4]
//   90CC45  mov dword ptr [esp + 0x20], ecx
//   90CC49  je 0x90cc4f
//   90CC4B  cmp ebx, ebp
//   90CC4D  je 0x90cc54
//   90CC4F  call 0xbf6713
//   90CC54  cmp edi, dword ptr [esp + 0x20]
//   90CC58  je 0x90ccbe
//   90CC5A  test ebx, ebx
//   90CC5C  jne 0x90cc63
//   90CC5E  call 0xbf6713
//   90CC63  cmp edi, dword ptr [ebx + 4]
//   90CC66  jne 0x90cc6d
//   90CC68  call 0xbf6713
//   90CC6D  mov ecx, dword ptr [edi + 0x14]
//   90CC70  sub esp, 8
//   90CC73  mov eax, esp
//   90CC75  mov dword ptr [eax], 1
//   90CC7B  mov dword ptr [eax + 4], ecx
//   90CC7E  cmp edi, dword ptr [ebx + 4]
//   90CC81  jne 0x90cc88
//   90CC83  call 0xbf6713
//   90CC88  sub esp, 8
//   90CC8B  mov eax, esp
//   90CC8D  mov dword ptr [eax], 0
//   90CC93  mov edi, dword ptr [edi + 0x10]
//   90CC96  test edi, edi
//   90CC98  jne 0x90cc9f
//   90CC9A  mov edi, 0xf899a0
//   90CC9F  mov dword ptr [eax + 4], edi
//   90CCA2  mov edx, dword ptr [esi]
//   90CCA4  mov eax, dword ptr [edx + 0xc]
//   90CCA7  mov ecx, esi
//   90CCA9  call eax
//   90CCAB  lea ecx, [esp + 0x14]
//   90CCAF  call 0x4fbd20
//   90CCB4  mov edi, dword ptr [esp + 0x18]
//   90CCB8  mov ebx, dword ptr [esp + 0x14]
//   90CCBC  jmp 0x90cc40
//   90CCBE  mov edx, dword ptr [esi]
//   90CCC0  mov eax, dword ptr [edx + 8]
//   90CCC3  mov ecx, esi
//   90CCC5  call eax
//   90CCC7  sub esp, 8
//   90CCCA  mov eax, esp
//   90CCCC  mov dword ptr [eax], 0
//   90CCD2  mov dword ptr [eax + 4], 0xd18750
//   90CCD9  mov edx, dword ptr [esi]
//   90CCDB  mov eax, dword ptr [edx + 4]
//   90CCDE  mov ecx, esi
//   90CCE0  call eax
//   90CCE2  mov ecx, dword ptr [esp + 0x10]
//   90CCE6  mov eax, dword ptr [ecx + 4]
//   90CCE9  mov edi, dword ptr [eax]
//   90CCEB  mov ebx, ecx
//   90CCED  mov dword ptr [esp + 0x18], edi
//   90CCF1  mov dword ptr [esp + 0x14], ebx
//   90CCF5  test ebx, ebx
//   90CCF7  mov ebp, dword ptr [ecx + 4]
//   90CCFA  je 0x90cd00
//   90CCFC  cmp ebx, ecx
//   90CCFE  je 0x90cd05
//   90CD00  call 0xbf6713
//   90CD05  cmp edi, ebp
//   90CD07  je 0x90cdbb
//   90CD0D  test ebx, ebx
//   90CD0F  jne 0x90cd16
//   90CD11  call 0xbf6713
//   90CD16  cmp edi, dword ptr [ebx + 4]
//   90CD19  jne 0x90cd2a
//   90CD1B  call 0xbf6713
//   90CD20  cmp edi, dword ptr [ebx + 4]
//   90CD23  jne 0x90cd2a
//   90CD25  call 0xbf6713
//   90CD2A  mov eax, dword ptr [edi + 0x10]
//   90CD2D  xor ecx, ecx
//   90CD2F  test eax, eax
//   90CD31  jne 0x90cd38
//   90CD33  mov eax, 0xf899a0
//   90CD38  mov edx, dword ptr [esi]
//   90CD3A  push eax
//   90CD3B  mov eax, dword ptr [edx + 4]
//   90CD3E  push ecx
//   90CD3F  mov ecx, esi
//   90CD41  add edi, 0x14
//   90CD44  call eax
//   90CD46  mov edx, dword ptr [esi]
//   90CD48  mov ecx, 0xd18730
//   90CD4D  xor eax, eax
//   90CD4F  push ecx
//   90CD50  push eax
//   90CD51  mov eax, dword ptr [edx + 4]
//   90CD54  mov ecx, esi
//   90CD56  call eax
//   90CD58  push esi
//   90CD59  mov ecx, edi
//   90CD5B  call 0x908a30
//   90CD60  mov edx, dword ptr [esi]
//   90CD62  mov eax, dword ptr [edx + 8]
//   90CD65  mov ecx, esi
//   90CD67  call eax
//   90CD69  mov edi, dword ptr [edi + 0x284]
//   90CD6F  sub esp, 8
//   90CD72  mov eax, esp
//   90CD74  mov dword ptr [eax], 1
//   90CD7A  mov dword ptr [eax + 4], edi
//   90CD7D  sub esp, 8
//   90CD80  mov eax, esp
//   90CD82  mov dword ptr [eax], 0
//   90CD88  mov dword ptr [eax + 4], 0xcf86d8
//   90CD8F  mov edx, dword ptr [esi]
//   90CD91  mov eax, dword ptr [edx + 0xc]
//   90CD94  mov ecx, esi
//   90CD96  call eax
//   90CD98  mov edx, dword ptr [esi]
//   90CD9A  mov eax, dword ptr [edx + 8]
//   90CD9D  mov ecx, esi
//   90CD9F  call eax
//   90CDA1  lea ecx, [esp + 0x14]
//   90CDA5  call 0x581290
//   90CDAA  mov edi, dword ptr [esp + 0x18]
//   90CDAE  mov ebx, dword ptr [esp + 0x14]
//   90CDB2  mov ecx, dword ptr [esp + 0x10]
//   90CDB6  jmp 0x90ccf5
//   90CDBB  mov edx, dword ptr [esi]
//   90CDBD  mov eax, dword ptr [edx + 8]
//   90CDC0  mov ecx, esi
//   90CDC2  call eax
//   90CDC4  pop edi
//   90CDC5  pop esi
//   90CDC6  pop ebp
//   90CDC7  pop ebx
//   90CDC8  add esp, 0x14
//   90CDCB  ret 4
void Function_90CB40_Island(Cpu& c) {
    REGS_ TK(0x0090CB40u);
    esp = esp - 0x14u;
    esp -= 4; m32(esp) = ebx;
    esp -= 4; m32(esp) = ebp;
    esp -= 4; m32(esp) = esi;
    esi = m32(esp + 0x24u);
    esp -= 4; m32(esp) = edi;
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x0u);
    m32(eax + 0x4u) = (u32)(0xd1876cu);
    eax = m32(esi);
    edx = m32(eax + 0x4u);
    ebp = ecx;
    ecx = esi;
    m32(esp + 0x18u) = (u32)(ebp);
    CALLI(0x0090CB6Cu, edx, 0, 0);
    eax = m32(ebp + 0x10u);
    edi = m32(eax);
    ebp = ebp + 0xcu;
    ebx = ebp;
    m32(esp + 0x18u) = (u32)(edi);
    m32(esp + 0x14u) = (u32)(ebx);
    edi = edi;
L_0090CB80:; TK(0x0090CB80u);
    { u32 r_ = (u32)(ebx); zf = r_ == 0; }
    eax = m32(ebp + 0x4u);
    m32(esp + 0x20u) = (u32)(eax);
    if (zf) goto L_0090CB8F;
    { u32 a_ = (u32)(ebx), b_ = (u32)(ebp); zf = a_ == b_; }
    if (zf) goto L_0090CB94;
L_0090CB8F:; TK(0x0090CB8Fu);
    CALLF(0x0090CB94u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CB94:; TK(0x0090CB94u);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(esp + 0x20u)); zf = a_ == b_; }
    if (zf) goto L_0090CBFE;
    { u32 r_ = (u32)(ebx); zf = r_ == 0; }
    if (!zf) goto L_0090CBA3;
    CALLF(0x0090CBA3u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CBA3:; TK(0x0090CBA3u);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(ebx + 0x4u)); zf = a_ == b_; }
    if (!zf) goto L_0090CBAD;
    CALLF(0x0090CBADu, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CBAD:; TK(0x0090CBADu);
    ecx = m32(edi + 0x14u);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x1u);
    m32(eax + 0x4u) = (u32)(ecx);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(ebx + 0x4u)); zf = a_ == b_; }
    if (!zf) goto L_0090CBC8;
    CALLF(0x0090CBC8u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CBC8:; TK(0x0090CBC8u);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x0u);
    edi = m32(edi + 0x10u);
    { u32 r_ = (u32)(edi); zf = r_ == 0; }
    if (!zf) goto L_0090CBDF;
    edi = 0xf899a0u;
L_0090CBDF:; TK(0x0090CBDFu);
    m32(eax + 0x4u) = (u32)(edi);
    edx = m32(esi);
    eax = m32(edx + 0xcu);
    ecx = esi;
    CALLI(0x0090CBEBu, eax, 0, 0);
    ecx = esp + 0x14u;
    CALLF(0x0090CBF4u, s_004FBD20, 0x004FBD20u, 0, 0);
    edi = m32(esp + 0x18u);
    ebx = m32(esp + 0x14u);
    goto L_0090CB80;
L_0090CBFE:; TK(0x0090CBFEu);
    edx = m32(esi);
    eax = m32(edx + 0x8u);
    ecx = esi;
    CALLI(0x0090CC07u, eax, 0, 0);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x0u);
    m32(eax + 0x4u) = (u32)(0xd18760u);
    edx = m32(esi);
    eax = m32(edx + 0x4u);
    ecx = esi;
    CALLI(0x0090CC22u, eax, 0, 0);
    ebp = m32(esp + 0x10u);
    eax = m32(ebp + 0x1cu);
    edi = m32(eax);
    ebp = ebp + 0x18u;
    ebx = ebp;
    m32(esp + 0x18u) = (u32)(edi);
    m32(esp + 0x14u) = (u32)(ebx);
    goto L_0090CC40;
L_0090CC40:; TK(0x0090CC40u);
    { u32 r_ = (u32)(ebx); zf = r_ == 0; }
    ecx = m32(ebp + 0x4u);
    m32(esp + 0x20u) = (u32)(ecx);
    if (zf) goto L_0090CC4F;
    { u32 a_ = (u32)(ebx), b_ = (u32)(ebp); zf = a_ == b_; }
    if (zf) goto L_0090CC54;
L_0090CC4F:; TK(0x0090CC4Fu);
    CALLF(0x0090CC54u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CC54:; TK(0x0090CC54u);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(esp + 0x20u)); zf = a_ == b_; }
    if (zf) goto L_0090CCBE;
    { u32 r_ = (u32)(ebx); zf = r_ == 0; }
    if (!zf) goto L_0090CC63;
    CALLF(0x0090CC63u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CC63:; TK(0x0090CC63u);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(ebx + 0x4u)); zf = a_ == b_; }
    if (!zf) goto L_0090CC6D;
    CALLF(0x0090CC6Du, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CC6D:; TK(0x0090CC6Du);
    ecx = m32(edi + 0x14u);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x1u);
    m32(eax + 0x4u) = (u32)(ecx);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(ebx + 0x4u)); zf = a_ == b_; }
    if (!zf) goto L_0090CC88;
    CALLF(0x0090CC88u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CC88:; TK(0x0090CC88u);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x0u);
    edi = m32(edi + 0x10u);
    { u32 r_ = (u32)(edi); zf = r_ == 0; }
    if (!zf) goto L_0090CC9F;
    edi = 0xf899a0u;
L_0090CC9F:; TK(0x0090CC9Fu);
    m32(eax + 0x4u) = (u32)(edi);
    edx = m32(esi);
    eax = m32(edx + 0xcu);
    ecx = esi;
    CALLI(0x0090CCABu, eax, 0, 0);
    ecx = esp + 0x14u;
    CALLF(0x0090CCB4u, s_004FBD20, 0x004FBD20u, 0, 0);
    edi = m32(esp + 0x18u);
    ebx = m32(esp + 0x14u);
    goto L_0090CC40;
L_0090CCBE:; TK(0x0090CCBEu);
    edx = m32(esi);
    eax = m32(edx + 0x8u);
    ecx = esi;
    CALLI(0x0090CCC7u, eax, 0, 0);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x0u);
    m32(eax + 0x4u) = (u32)(0xd18750u);
    edx = m32(esi);
    eax = m32(edx + 0x4u);
    ecx = esi;
    CALLI(0x0090CCE2u, eax, 0, 0);
    ecx = m32(esp + 0x10u);
    eax = m32(ecx + 0x4u);
    edi = m32(eax);
    ebx = ecx;
    m32(esp + 0x18u) = (u32)(edi);
    m32(esp + 0x14u) = (u32)(ebx);
L_0090CCF5:; TK(0x0090CCF5u);
    { u32 r_ = (u32)(ebx); zf = r_ == 0; }
    ebp = m32(ecx + 0x4u);
    if (zf) goto L_0090CD00;
    { u32 a_ = (u32)(ebx), b_ = (u32)(ecx); zf = a_ == b_; }
    if (zf) goto L_0090CD05;
L_0090CD00:; TK(0x0090CD00u);
    CALLF(0x0090CD05u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CD05:; TK(0x0090CD05u);
    { u32 a_ = (u32)(edi), b_ = (u32)(ebp); zf = a_ == b_; }
    if (zf) goto L_0090CDBB;
    { u32 r_ = (u32)(ebx); zf = r_ == 0; }
    if (!zf) goto L_0090CD16;
    CALLF(0x0090CD16u, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CD16:; TK(0x0090CD16u);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(ebx + 0x4u)); zf = a_ == b_; }
    if (!zf) goto L_0090CD2A;
    CALLF(0x0090CD20u, s_00BF6713, 0x00BF6713u, 0, 0);
    { u32 a_ = (u32)(edi), b_ = (u32)(m32(ebx + 0x4u)); zf = a_ == b_; }
    if (!zf) goto L_0090CD2A;
    CALLF(0x0090CD2Au, s_00BF6713, 0x00BF6713u, 0, 0);
L_0090CD2A:; TK(0x0090CD2Au);
    eax = m32(edi + 0x10u);
    ecx = 0;
    { u32 r_ = (u32)(eax); zf = r_ == 0; }
    if (!zf) goto L_0090CD38;
    eax = 0xf899a0u;
L_0090CD38:; TK(0x0090CD38u);
    edx = m32(esi);
    esp -= 4; m32(esp) = eax;
    eax = m32(edx + 0x4u);
    esp -= 4; m32(esp) = ecx;
    ecx = esi;
    edi = edi + 0x14u;
    CALLI(0x0090CD46u, eax, 0, 0);
    edx = m32(esi);
    ecx = 0xd18730u;
    eax = 0;
    esp -= 4; m32(esp) = ecx;
    esp -= 4; m32(esp) = eax;
    eax = m32(edx + 0x4u);
    ecx = esi;
    CALLI(0x0090CD58u, eax, 0, 0);
    esp -= 4; m32(esp) = esi;
    ecx = edi;
    CALLF(0x0090CD60u, s_00908A30, 0x00908A30u, 0, 0);
    edx = m32(esi);
    eax = m32(edx + 0x8u);
    ecx = esi;
    CALLI(0x0090CD69u, eax, 0, 0);
    edi = m32(edi + 0x284u);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x1u);
    m32(eax + 0x4u) = (u32)(edi);
    esp = esp - 0x8u;
    eax = esp;
    m32(eax) = (u32)(0x0u);
    m32(eax + 0x4u) = (u32)(0xcf86d8u);
    edx = m32(esi);
    eax = m32(edx + 0xcu);
    ecx = esi;
    CALLI(0x0090CD98u, eax, 0, 0);
    edx = m32(esi);
    eax = m32(edx + 0x8u);
    ecx = esi;
    CALLI(0x0090CDA1u, eax, 0, 0);
    ecx = esp + 0x14u;
    CALLF(0x0090CDAAu, s_00581290, 0x00581290u, 0, 0);
    edi = m32(esp + 0x18u);
    ebx = m32(esp + 0x14u);
    ecx = m32(esp + 0x10u);
    goto L_0090CCF5;
L_0090CDBB:; TK(0x0090CDBBu);
    edx = m32(esi);
    eax = m32(edx + 0x8u);
    ecx = esi;
    CALLI(0x0090CDC4u, eax, 0, 0);
    edi = m32(esp); esp += 4;
    esi = m32(esp); esp += 4;
    ebp = m32(esp); esp += 4;
    ebx = m32(esp); esp += 4;
    esp = esp + 0x14u;
    RET(4);
}

// ---- 00A43030 XLiveTaskStubPair_ResetToBase_Island
// Range: A43030..A48F02 (the instructions reachable from the entry; the code of a tail-jump target and patch asm included). Who jumps in: CB43C0, CB46A0, CB4890 (CRT destructor chain).
// Why it stays low level for now: the clean text (vtable D24764, then a tail jump to A48F00; autocpp hand_m/A43030) is read line by
// line only, because the judge has no exe function starting here and no recording reaches it. It replaces this island once a replay proves it.
// x86:
//   A43030  mov dword ptr [ecx], 0xd24764
//   A43036  jmp 0xa48f00
//   A48F00  mov al, 1
//   A48F02  ret 
void XLiveTaskStubPair_ResetToBase_Island(Cpu& c) {
    REGS_
    m32(ecx) = (u32)(0xd24764u);
    TAILF(0x00A43036u, s_00A48F00, 0x00A48F00u);
}

// ---- 00A4C800 MovieDecoder_Open_VtordispThunk_Island
// Range: A4C800..A4CB3D (the instructions reachable from the entry; the code of a tail-jump target and patch asm included). Who jumps in: vtable slot of the MovieDecoder interface (vtordisp thunk).
// Why it stays low level for now: the first clean text called MovieDecoder_Open and so moved its frame 16 bytes down, and with it
// the local that A4CA40 passes to BinkSetSoundTrack (a1d8, p5). The repaired text (tail jump to A4CA40, autocpp hand_m/A4C800)
// waits for a1d8's replay. Until then this island, the exe's own code, runs.
// x86:
//   A4C800  sub ecx, dword ptr [ecx - 4]
//   A4C803  sub ecx, 8
//   A4C806  jmp 0xa4ca40
//   A4CA40  push -1
//   A4CA42  push 0xcb4c88
//   A4CA47  mov eax, dword ptr fs:[0]
//   A4CA4D  push eax
//   A4CA4E  mov dword ptr fs:[0], esp
//   A4CA55  sub esp, 8
//   A4CA58  push ebx
//   A4CA59  push ebp
//   A4CA5A  push esi
//   A4CA5B  push edi
//   A4CA5C  mov edi, dword ptr [esp + 0x28]
//   A4CA60  mov esi, ecx
//   A4CA62  mov eax, dword ptr [esi - 8]
//   A4CA65  mov ecx, dword ptr [eax + 4]
//   A4CA68  xor ebp, ebp
//   A4CA6A  push ebp
//   A4CA6B  push 1
//   A4CA6D  push edi
//   A4CA6E  lea ecx, [ecx + esi - 8]
//   A4CA72  call 0xa4cfb0
//   A4CA77  lea edx, [esp + 0x10]
//   A4CA7B  cmp edx, edi
//   A4CA7D  mov dword ptr [esp + 0x10], ebp
//   A4CA81  mov dword ptr [esp + 0x14], ebp
//   A4CA85  je 0xa4caad
//   A4CA87  mov eax, dword ptr [edi]
//   A4CA89  push 1
//   A4CA8B  push eax
//   A4CA8C  mov ecx, edx
//   A4CA8E  call 0x41dd40
//   A4CA93  cmp dword ptr [edi], ebp
//   A4CA95  je 0xa4caad
//   A4CA97  mov eax, dword ptr [esp + 0x10]
//   A4CA9B  mov ecx, dword ptr [edi + 4]
//   A4CA9E  mov edx, dword ptr [esp + 0x14]
//   A4CAA2  push eax
//   A4CAA3  push ecx
//   A4CAA4  push edx
//   A4CAA5  call 0xbf7680
//   A4CAAA  add esp, 0xc
//   A4CAAD  mov ecx, dword ptr [0x109ceec]
//   A4CAB3  lea eax, [esp + 0x10]
//   A4CAB7  push eax
//   A4CAB8  mov dword ptr [esp + 0x24], ebp
//   A4CABC  call 0xbdd600
//   A4CAC1  lea ecx, [esp + 0x28]
//   A4CAC5  push ecx
//   A4CAC6  push 1
//   A4CAC8  mov dword ptr [esp + 0x30], ebp
//   A4CACC  call dword ptr [0xce23c0]
//   A4CAD2  mov eax, dword ptr [esp + 0x14]
//   A4CAD6  cmp eax, ebp
//   A4CAD8  jne 0xa4cadf
//   A4CADA  mov eax, 0xf8af00
//   A4CADF  push 0x4000
//   A4CAE4  push eax
//   A4CAE5  call dword ptr [0xce23c4]
//   A4CAEB  mov edx, dword ptr [esi - 8]
//   A4CAEE  mov ecx, dword ptr [edx + 4]
//   A4CAF1  mov dword ptr [ecx + esi - 4], eax
//   A4CAF5  mov edx, dword ptr [esi - 8]
//   A4CAF8  mov eax, dword ptr [edx + 4]
//   A4CAFB  cmp dword ptr [eax + esi - 4], ebp
//   A4CAFF  mov ecx, dword ptr [esp + 0x14]
//   A4CB03  setne bl
//   A4CB06  cmp ecx, ebp
//   A4CB08  mov dword ptr [esp + 0x20], 0xffffffff
//   A4CB10  je 0xa4cb29
//   A4CB12  mov eax, dword ptr [esp + 0x10]
//   A4CB16  push 1
//   A4CB18  add eax, 1
//   A4CB1B  push eax
//   A4CB1C  push ecx
//   A4CB1D  call 0x419cc0
//   A4CB22  mov ecx, eax
//   A4CB24  call 0xbd1510
//   A4CB29  mov ecx, dword ptr [esp + 0x18]
//   A4CB2D  pop edi
//   A4CB2E  pop esi
//   A4CB2F  pop ebp
//   A4CB30  mov al, bl
//   A4CB32  pop ebx
//   A4CB33  mov dword ptr fs:[0], ecx
//   A4CB3A  add esp, 0x14
//   A4CB3D  ret 0xc
void MovieDecoder_Open_VtordispThunk_Island(Cpu& c) {
    REGS_ TK(0x00A4C800u);
    ecx = ecx - m32(ecx - 0x4u);
    ecx = ecx - 0x8u;
    TAILF(0x00A4C806u, s_00A4CA40, 0x00A4CA40u);
}
}  // namespace x32

static const bool g_reg = [] {
    static x32::Rep rows[] = {
        {0x7C0D90, "islands", "Weapons_FireGroupLoop_Island", &x32::Weapons_FireGroupLoop_Island},
        {0x90CB40, "islands", "Function_90CB40_Island", &x32::Function_90CB40_Island},
        {0xA43030, "islands", "XLiveTaskStubPair_ResetToBase_Island", &x32::XLiveTaskStubPair_ResetToBase_Island},
        {0xA4C800, "islands", "MovieDecoder_Open_VtordispThunk_Island", &x32::MovieDecoder_Open_VtordispThunk_Island},
    };
    for (auto& r : rows) x32::rep_own(&r);
    return true;
}();
extern "C" int x64_keep_islands() { return g_reg; }
extern "C" const x32::Fn k3a_0090CB40 = &::x32::Function_90CB40_Island; extern "C" void k3_0090CB40(x32::Cpu& c) { k3a_0090CB40(c); }   // K3 direct target (batch 6: adapter of this module)
