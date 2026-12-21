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
extern Fn s_00908A30;
extern Fn s_00A48F00;
extern Fn s_00A4CA40;
extern Fn s_00BF6713;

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
        {0x90CB40, "islands", "Function_90CB40_Island", &x32::Function_90CB40_Island},
        {0xA43030, "islands", "XLiveTaskStubPair_ResetToBase_Island", &x32::XLiveTaskStubPair_ResetToBase_Island},
        {0xA4C800, "islands", "MovieDecoder_Open_VtordispThunk_Island", &x32::MovieDecoder_Open_VtordispThunk_Island},
    };
    for (auto& r : rows) x32::rep_own(&r);
    return true;
}();
extern "C" int x64_keep_islands() { return g_reg; }
extern "C" const x32::Fn k3a_0090CB40 = &::x32::Function_90CB40_Island; extern "C" void k3_0090CB40(x32::Cpu& c) { k3a_0090CB40(c); }   // K3 direct target (batch 6: adapter of this module)
