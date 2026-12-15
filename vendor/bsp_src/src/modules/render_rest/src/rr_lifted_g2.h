#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "rr_lift.h"
namespace rr {

// 0xb1c210 BSP_RenderEntries_RotatePointers: 65 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b1c210(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x10u);
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    esi = (u32)(esi - ecx);
    ebp = edx;
    { u32 A = esi; u32 R = (u32)((i32)A >> 2); esi = R; }
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esi;
    edi = ebp;
    if (zf) goto L_b1c23b;
L_b1c230:;
    edx = (u32)((i32)eax >> 31);
    if (!idiv32(eax, edx, edi)) return e.trap(0xb1c231u);
    eax = edi;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = edx;
    if (!zf) { e.tick(); goto L_b1c230; }
L_b1c23b:;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b1c29a;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_b1c29a;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx + eax * 4;
L_b1c247:;
    edx = e.r32(ebx);
    esi = ebx + ebp * 4;
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x18u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ebx;
    e.sw32(esp + 0x10u, edx);
    if (!zf) goto L_b1c25a;
    esi = ecx;
L_b1c25a:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1c289;
    edi = edi;
L_b1c260:;
    edx = e.r32(esi);
    e.w32(edi, edx);
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx - esi);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = ebp, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = esi;
    if ((sf==of)) goto L_b1c27e;
    edx = ebp * 4;
    esi = (u32)(esi + edx);
    goto L_b1c285;
L_b1c27e:;
    esi = ebp;
    esi = (u32)(esi - edx);
    esi = ecx + esi * 4;
L_b1c285:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b1c260; }
L_b1c289:;
    edx = e.sr32(esp + 0x10u);
    eax = (u32)(eax - 0x1u);
    ebx = (u32)(ebx - 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.w32(edi, edx);
    if ((!zf&&sf==of)) { e.tick(); goto L_b1c247; }
    ebx = e.sr32(esp); esp += 4;
L_b1c29a:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb18b60 BSP_Material_CloneConstruct: 126 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b18b60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc558u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    e.w32(ebp, 0xceb130u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, ebp);
    e.w32(ebp + 0x4u, 0x1u);
    e.w32(ebp, 0xd5e520u);
    eax = 0u;
    esi = 0u;
    e.w32(ebp + 0xcu, esi);
    e.w16(ebp + 0x34u, (u16)esi);
    e.w32(ebp + 0x10u, eax);
    e.w32(ebp + 0x14u, eax);
    e.w32(ebp + 0x18u, eax);
    e.w32(ebp + 0x1cu, eax);
    e.w32(ebp + 0x20u, eax);
    e.w32(ebp + 0x24u, eax);
    e.w32(ebp + 0x28u, eax);
    e.w32(ebp + 0x2cu, eax);
    ecx = ebp + 0x38u;
    e.sw32(esp + 0x18u, esi);
    e.w32(ebp + 0x30u, eax);
    { e.retslot(esp - 4, 0xb18bc6u); CallRet r = e.call(0xb17840u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb18bc6u, 0); eax = r.eax; edx = r.edx; }   // BSP_LightingRecord_Initialize
    ebx = e.sr32(esp + 0x20u);
    e.w32(ebp + 0x7cu, esi);
    e.w32(ebp + 0x100u, esi);
    e.w8(ebp + 0x10du, 0x0u);
    e.w8(ebp + 0x10cu, 0x0u);
    eax = e.r32(ebx + 0x8u);
    e.w32(ebp + 0x8u, eax);
    ecx = e.r32(ebx + 0xcu);
    e.w32(ebp + 0xcu, ecx);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ebx + 0x10du));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w8(ebp + 0x10du, (u8)eax);
    if (zf) goto L_b18c0d;
    eax = ecx;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b18c0d;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18c0du); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18c0du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b18c0d:;
    { u16 A = e.r16(ebx + 0x34u), B = (u16)((u16)esi); u16 R = (u16)(A - B); zf = R == 0; sf = ((R >> 15) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 15) & 1) != 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if ((zf||sf!=of)) goto L_b18c79;
    edx = ebx + 0x10u;
    e.sw32(esp + 0x24u, edx);
    goto L_b18c20;
L_b18c20:;
    ecx = (u32)(i32)(int16_t)e.r16(ebp + 0x34u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    eax = e.sr32(esp + 0x24u);
    eax = e.r32(eax);
    if (cf) goto L_b18c35;
    edx = esi + 0x1u;
    e.w16(ebp + 0x34u, (u16)edx);
L_b18c35:;
    edi = e.r32(ebp + esi * 4 + 0x10u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b18c69;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ebp + esi * 4 + 0x10u, eax);
    if (zf) goto L_b18c4f;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18c4fu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18c4fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b18c4f:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18c69;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18c5du); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18c5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b18c69;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb18c69u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb18c69u, 0); eax = r.eax; edx = r.edx; }   // 
L_b18c69:;
    ecx = (u32)(i32)(int16_t)e.r16(ebx + 0x34u);
    e.sw32(esp + 0x24u, (u32)(e.sr32(esp + 0x24u) + 0x4u));
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b18c20; }
L_b18c79:;
    e.w8(ebp + 0x10cu, 0x1u);
    esi = ebx + 0x38u;
    ecx = 0x11u;
    edi = ebp + 0x38u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    esi = e.r32(ebp + 0x7cu);
    eax = e.r32(ebx + 0x7cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if (zf) goto L_b18cc3;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ebp + 0x7cu, eax);
    if (zf) goto L_b18ca9;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18ca9u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18ca9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b18ca9:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18cc3;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18cb7u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18cb7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b18cc3;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0xb18cc3u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb18cc3u, 0); eax = r.eax; edx = r.edx; }   // 
L_b18cc3:;
    eax = e.r32(ebx + 0x104u);
    e.w32(ebp + 0x104u, eax);
    ecx = e.r32(ebx + 0x108u);
    e.w32(ebp + 0x108u, ecx);
    ecx = e.sr32(esp + 0x10u);
    esi = e.sr32(esp); esp += 4;
    eax = ebp;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1d420 BSP_RenderEntries_InsertionSort: 66 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b1d420(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, edx);
    e.sw32(esp + 0x4u, edi);
    if (zf) goto L_b1d4af;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = edi + 0x4u;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d4ae;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esi + 0x4u;
L_b1d440:;
    edx = e.r32(edi);
    ecx = e.r32(esi);
    ebx = e.sr32(esp + 0x1cu);
    { e.retslot(esp - 4, 0xb1d44au); CallRet r = e.call(ebx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d44au, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d466;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d4a0;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d4a0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1d464u); CallRet r = e.call(0xb1c210u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1d464u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_RenderEntries_RotatePointers
    goto L_b1d4a0;
L_b1d466:;
    edx = e.r32(ebp - 0x8u);
    ecx = e.r32(esi);
    edi = ebp - 0x8u;
    { e.retslot(esp - 4, 0xb1d470u); CallRet r = e.call(ebx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d470u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d49c;
L_b1d474:;
    edx = e.r32(edi - 0x4u);
    ecx = e.r32(esi);
    ebx = edi;
    edi = (u32)(edi - 0x4u);
    { e.retslot(esp - 4, 0xb1d482u); CallRet r = e.call(e.sr32(esp + 0x1cu), ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d482u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b1d474; }
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d49c;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d49c;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1d49cu); CallRet r = e.call(0xb1c210u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1d49cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_RenderEntries_RotatePointers
L_b1d49c:;
    edi = e.sr32(esp + 0x10u);
L_b1d4a0:;
    esi = (u32)(esi + 0x4u);
    ebp = (u32)(ebp + 0x4u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b1d440; }
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b1d4ae:;
    esi = e.sr32(esp); esp += 4;
L_b1d4af:;
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb17e10 BSP_Material_RegisterParameter: 92 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b17e10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { u32 A = e.r32(ebp + 0x7cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b17ee8;
    eax = e.r32(ebp + 0x100u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ebp + 0x80u;
    esi = edi;
    ecx = edi + eax * 4;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0x0u);
    if (zf) goto L_b17e8f;
L_b17e42:;
    edx = e.r32(esi);
    eax = e.r32(ebx);
    ecx = e.r32(edx);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b17e7a;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b17e56;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b17e71;
L_b17e56:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b17e61;
    eax = 0x1u;
    goto L_b17e71;
L_b17e61:;
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(edx + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb17e6eu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb17e6eu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b17e71:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b17eb4;
L_b17e7a:;
    edx = e.r32(edi + 0x80u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    esi = (u32)(esi + 0x4u);
    eax = edi + edx * 4;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b17e42; }
L_b17e8f:;
    edx = e.sr32(esp + 0x24u);
    ecx = e.r32(ebp + 0x7cu);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x24u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x24u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb17eacu); CallRet r = e.call(eax, ecx, A, 6, RET_EAX, edx); e.popchk(0xb17eacu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_b17eb4:;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_b17e8f; }
    esi = e.sr32(esp + 0x24u);
    ecx = e.r32(ebp + 0x7cu);
    eax = e.r32(ebp + eax * 4 + 0x80u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xb17ee0u); CallRet r = e.call(edx, ecx, A, 6, RET_EAX, edx); e.popchk(0xb17ee0u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_b17ee8:;
    eax = 0u;
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb1d280 BSP_RenderEntries_PartitionEqualPivot: 153 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b1d280(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ecx);
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    eax = ecx;
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    ecx = (u32)(ecx + 0xfffffffcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esi = edi + eax * 4;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = edi;
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1d2b6u); CallRet r = e.call(0xb1cf80u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1d2b6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_ChooseMedianPivot
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ebp = esi + 0x4u;
    if (!cf) goto L_b1d2dd;
    ecx = ecx;
L_b1d2c0:;
    edx = e.r32(esi);
    ecx = e.r32(esi - 0x4u);
    { e.retslot(esp - 4, 0xb1d2c7u); CallRet r = e.call(ebx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d2c7u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d2dd;
    edx = e.r32(esi - 0x4u);
    ecx = e.r32(esi);
    { e.retslot(esp - 4, 0xb1d2d2u); CallRet r = e.call(ebx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d2d2u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d2dd;
    esi = (u32)(esi + 0xfffffffcu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b1d2c0; }
L_b1d2dd:;
    edi = e.sr32(esp + 0x20u);
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b1d302;
L_b1d2e5:;
    edx = e.r32(esi);
    ecx = e.r32(ebp);
    { e.retslot(esp - 4, 0xb1d2ecu); CallRet r = e.call(ebx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d2ecu, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d302;
    edx = e.r32(ebp);
    ecx = e.r32(esi);
    { e.retslot(esp - 4, 0xb1d2f7u); CallRet r = e.call(ebx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d2f7u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d302;
    ebp = (u32)(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b1d2e5; }
L_b1d302:;
    edi = ebp;
    ebx = esi;
L_b1d306:;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b1d33e;
L_b1d310:;
    edx = e.r32(edi);
    ecx = e.r32(esi);
    { e.retslot(esp - 4, 0xb1d318u); CallRet r = e.call(e.sr32(esp + 0x24u), ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d318u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d335;
    edx = e.r32(esi);
    ecx = e.r32(edi);
    { e.retslot(esp - 4, 0xb1d324u); CallRet r = e.call(e.sr32(esp + 0x24u), ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d324u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d33e;
    edx = e.r32(edi);
    eax = ebp;
    ecx = e.r32(eax);
    e.w32(eax, edx);
    ebp = (u32)(ebp + 0x4u);
    e.w32(edi, ecx);
L_b1d335:;
    edi = (u32)(edi + 0x4u);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b1d310; }
L_b1d33e:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b1d379;
L_b1d344:;
    edx = e.r32(esi);
    ecx = e.r32(ebx - 0x4u);
    { e.retslot(esp - 4, 0xb1d34du); CallRet r = e.call(e.sr32(esp + 0x24u), ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d34du, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d36c;
    edx = e.r32(ebx - 0x4u);
    ecx = e.r32(esi);
    { e.retslot(esp - 4, 0xb1d35au); CallRet r = e.call(e.sr32(esp + 0x24u), ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d35au, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d375;
    ecx = e.r32(ebx - 0x4u);
    eax = e.r32(esi - 0x4u);
    esi = (u32)(esi - 0x4u);
    e.w32(esi, ecx);
    e.w32(ebx - 0x4u, eax);
L_b1d36c:;
    ebx = (u32)(ebx + 0xfffffffcu);
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b1d344; }
L_b1d375:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
L_b1d379:;
    if (!zf) goto L_b1d3b1;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d3eb;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d38f;
    edx = e.r32(ebp);
    eax = e.r32(esi);
    e.w32(esi, edx);
    e.w32(ebp, eax);
L_b1d38f:;
    ecx = esi;
    edx = e.r32(ecx);
    eax = edi;
    e.sw32(esp + 0x14u, edx);
    edx = e.r32(eax);
    e.w32(ecx, edx);
    ecx = e.sr32(esp + 0x14u);
    ebp = (u32)(ebp + 0x4u);
    esi = (u32)(esi + 0x4u);
    edi = (u32)(edi + 0x4u);
    e.w32(eax, ecx);
    e.tick(); goto L_b1d306;
L_b1d3b1:;
    ebx = (u32)(ebx - 0x4u);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d3db;
    esi = (u32)(esi - 0x4u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d3c9;
    edx = e.r32(esi);
    eax = e.r32(ebx);
    e.w32(ebx, edx);
    e.w32(esi, eax);
L_b1d3c9:;
    ecx = e.r32(ebp - 0x4u);
    eax = e.r32(esi);
    ebp = (u32)(ebp - 0x4u);
    e.w32(esi, ecx);
    e.w32(ebp, eax);
    e.tick(); goto L_b1d306;
L_b1d3db:;
    eax = e.r32(edi);
    edx = e.r32(ebx);
    e.w32(edi, edx);
    e.w32(ebx, eax);
    edi = (u32)(edi + 0x4u);
    e.tick(); goto L_b1d306;
L_b1d3eb:;
    eax = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    e.w32(eax, esi);
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ebp);
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb0ccb0 BSP_RenderFrameCounters_PublishAndClear: 11 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b0ccb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = eax + 0xa0u;
    ecx = 0x28u;
    esi = eax;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    edi = e.sr32(esp); esp += 4;
    ecx = eax;
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(0xb0cc10u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_RenderFrameCounters_ClearBank
}

// 0xb0cc10 BSP_RenderFrameCounters_ClearBank: 42 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b0cc10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    e.w32(ecx, eax);
    e.w32(ecx + 0x4u, eax);
    e.w32(ecx + 0x8u, eax);
    e.w32(ecx + 0xcu, eax);
    e.w32(ecx + 0x10u, eax);
    e.w32(ecx + 0x14u, eax);
    e.w32(ecx + 0x18u, eax);
    e.w32(ecx + 0x1cu, eax);
    e.w32(ecx + 0x20u, eax);
    e.w32(ecx + 0x24u, eax);
    e.w32(ecx + 0x28u, eax);
    e.w32(ecx + 0x2cu, eax);
    e.w32(ecx + 0x30u, eax);
    e.w32(ecx + 0x34u, eax);
    e.w32(ecx + 0x38u, eax);
    e.w32(ecx + 0x3cu, eax);
    e.w32(ecx + 0x40u, eax);
    e.w32(ecx + 0x4cu, eax);
    e.w32(ecx + 0x44u, eax);
    e.w32(ecx + 0x48u, eax);
    e.w32(ecx + 0x50u, eax);
    e.w32(ecx + 0x54u, eax);
    e.w32(ecx + 0x58u, eax);
    e.w32(ecx + 0x60u, eax);
    e.w32(ecx + 0x64u, eax);
    e.w32(ecx + 0x68u, eax);
    e.w32(ecx + 0x6cu, eax);
    e.w32(ecx + 0x5cu, eax);
    e.w32(ecx + 0x70u, eax);
    e.w32(ecx + 0x74u, eax);
    e.w32(ecx + 0x78u, eax);
    e.w32(ecx + 0x7cu, eax);
    e.w32(ecx + 0x80u, eax);
    e.w32(ecx + 0x84u, eax);
    e.w32(ecx + 0x88u, eax);
    e.w32(ecx + 0x8cu, eax);
    e.w32(ecx + 0x90u, eax);
    e.w32(ecx + 0x94u, eax);
    e.w32(ecx + 0x98u, eax);
    e.w32(ecx + 0x9cu, eax);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaf1c20 BSP_NativeTracelineVertex_Copy: 27 lenh exe, ret 0x4
template <int PC, class E> CallRet l_af1c20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx;
    ecx = e.sr32(esp + 0x4u);
    s0 = ld(e.rf(ecx));
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0xcu));
    e.wf(eax + 0xcu, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    e.wf(eax + 0x10u, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    e.wf(eax + 0x14u, st32(s0));
    edx = e.r32(ecx + 0x18u);
    e.w32(eax + 0x18u, edx);
    s0 = ld(e.rf(ecx + 0x1cu));
    e.wf(eax + 0x1cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.wf(eax + 0x20u, st32(s0));
    s0 = ld(e.rf(ecx + 0x24u));
    e.wf(eax + 0x24u, st32(s0));
    s0 = ld(e.rf(ecx + 0x28u));
    e.wf(eax + 0x28u, st32(s0));
    s0 = ld(e.rf(ecx + 0x2cu));
    e.wf(eax + 0x2cu, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb189f0 BSP_Material_SetTextureSlot: 30 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b189f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = (u32)(i32)(int16_t)e.r16(ecx + 0x34u);
    edx = e.sr32(esp + 0x4u);
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b18a03;
    eax = edx + 0x1u;
    e.w16(ecx + 0x34u, (u16)eax);
L_b18a03:;
    eax = e.sr32(esp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + edx * 4 + 0x10u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b18a3c;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + edx * 4 + 0x10u, eax);
    if (zf) goto L_b18a22;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18a22u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18a22u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b18a22:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18a3c;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18a30u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18a30u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b18a3c;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb18a3cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb18a3cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b18a3c:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xae9d80 BSP_TerrainQuadtree_WalkNode: 426 lenh exe, ret 0x18
template <int PC, class E> CallRet l_ae9d80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    x3 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x34u);
    { float A = fbits(x0.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!cf) goto L_aea28a;
    x2 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_aea28a;
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x40u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_ae9dbb;
    x1 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    goto L_ae9dc1;
L_ae9dbb:;
    x1 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
L_ae9dc1:;
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x8u, x1.u[0]);
    if ((cf||zf)) goto L_ae9dd2;
    e.sw32(esp + 0x8u, x0.u[0]);
L_ae9dd2:;
    s2 = ld(e.srf(esp + 0x48u));
    s3 = ld(e.srf(esp + 0x4cu));
    { double A = s3, B = s2; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_ae9de8;
    e.sw32(esp + 0x4u, x3.u[0]);
    goto L_ae9dee;
L_ae9de8:;
    e.sw32(esp + 0x4u, x2.u[0]);
L_ae9dee:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x54u);
    s2 = ld(e.rf(edi + 0x30u));
    e.swf(esp + 0x54u, st32(s2));
    s2 = ld(e.srf(esp + 0x54u));
    s3 = ld(e.srf(esp + 0x8u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if ((cf||zf)) goto L_ae9e1a;
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    s2 = ld(e.srf(esp + 0x8u));
L_ae9e1a:;
    s3 = ld(e.srf(esp + 0xcu));
    { double A = s3, B = s2; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_ae9e35;
    s2 = s3;
    edi = e.sr32(esp); esp += 4;
    eax = (u32)(eax | 0xffffffffu);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
L_ae9e35:;
    x0 = X{{e.r32(edi), 0u, 0u, 0u}};
    eax = e.r32(edi + 0x34u);
    { u8 A = (u8)eax, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x1 = X{{e.r32(edi + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.r32(edi + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x1.u[0]);
    if (zf) goto L_ae9ea0;
    s4 = ld(e.rf(esi + 0x10u));
    x2 = x0;
    s4 = xadd<PC>(s4, ld(e.rf(esi + 0x4u)));
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x24u, x2.u[0]);
    s4 = xsub<PC>(s4, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s4));
L_ae9ea0:;
    { u8 A = (u8)eax, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae9ebd;
    s4 = ld(e.rf(esi + 0x18u));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(edi + 0x20u)));
    s4 = xadd<PC>(s4, ld(e.rf(esi + 0xcu)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s4 = xsub<PC>(s4, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s4));
L_ae9ebd:;
    s4 = ld(e.srf(esp + 0x28u));
    s5 = s4;
    s5 = xmul<PC>(s5, s3);
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0x14u));
    s6 = ld(e.srf(esp + 0x1cu));
    s7 = s6;
    s5 = xadd<PC>(s5, s7);
    { double T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x8u, st32(s6));
    s6 = ld(e.srf(esp + 0x8u));
    e.swf(esp + 0x54u, st32(s6));
    s6 = s2;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.srf(esp + 0x10u));
    s6 = s5;
    s6 = xadd<PC>(s6, s4);
    e.swf(esp + 0x10u, st32(s6));
    s6 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0xcu, st32(s6));
    s6 = ld(e.srf(esp + 0x54u));
    s7 = ld(e.srf(esp + 0xcu));
    { double A = s7, B = s6; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ae9f17;
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    goto L_ae9f1d;
L_ae9f17:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
L_ae9f1d:;
    eax = e.sr32(esp + 0x40u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = eax + eax * 4;
    eax = e.r32(esi + 0x3cu);
    ebx = (u32)(ebx + ebx);
    ebx = (u32)(ebx + ebx);
    s6 = ld(e.rf(ebx + eax + 0x4u));
    ecx = ebx + eax;
    e.sw32(esp + 0x58u, x0.u[0]);
    s7 = ld(e.srf(esp + 0x58u));
    { double A = s7, B = s6; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_aea273;
    s6 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x58u, st32(s6));
    s6 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x44u, st32(s6));
    s6 = ld(e.srf(esp + 0x44u));
    s7 = ld(e.srf(esp + 0x58u));
    { double A = s7, B = s6; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ae9f6d;
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    goto L_ae9f73;
L_ae9f6d:;
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
L_ae9f73:;
    e.sw32(esp + 0x58u, x0.u[0]);
    s6 = ld(e.srf(esp + 0x58u));
    s7 = ld(e.rf(ecx));
    { double A = s7, B = s6; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_aea273;
    { u32 A = e.r32(ecx + 0x8u), B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_aea047;
    s1 = s5;
    edi = (u32)(edi + 0x24u);
    s0 = s4;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s4 = ld(e.srf(esp + 0x2cu));
    edx = esp + 0x2cu;
    s5 = s4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s5 = xmul<PC>(s5, s2);
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x40u, st32(s5));
    { double T = s4; s4 = s1; s1 = T; }
    e.swf(esp + 0x44u, st32(s4));
    s4 = ld(e.srf(esp + 0x3cu));
    s5 = s4;
    s2 = xmul<PC>(s2, s5);
    { double T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x48u, st32(s4));
    s4 = ld(e.srf(esp + 0x40u));
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x34u, st32(s5));
    s5 = ld(e.srf(esp + 0x44u));
    s5 = xadd<PC>(s5, s0);
    e.swf(esp + 0x38u, st32(s5));
    s5 = ld(e.srf(esp + 0x48u));
    s6 = ld(e.srf(esp + 0x30u));
    s7 = s6;
    s5 = xadd<PC>(s5, s7);
    { double T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x3cu, st32(s6));
    s6 = s3;
    s1 = xmul<PC>(s1, s6);
    { double T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x44u, st32(s5));
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xmul<PC>(s3, s4);
    e.swf(esp + 0x48u, st32(s3));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x28u, st32(s2));
    s2 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    edx = e.r32(ecx + 0x10u);
    eax = e.r32(ecx + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xaea038u); CallRet r = e.call(0xae9bd0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xaea038u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_TerrainQuadtree_WalkLeafTile
    { u8 A = (u8)eax; u8 R = (u8)(0u - A); cf = A != 0; eax = (eax & 0xFFFFFF00u) | (u8)(R); }
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
L_aea047:;
    s4 = s5;
    ecx = 0u;
    s2 = s4;
    s2 = s1;
    s3 = ld(e.srf(esp + 0x50u));
    s4 = s3;
    s2 = xadd<PC>(s2, s4);
    s4 = e.r64f(0xd7a280u);
    s2 = xmul<PC>(s2, s4);
    { double T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x58u, st32(s4));
    s4 = s0;
    s5 = ld(e.srf(esp + 0x54u));
    s6 = s5;
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    s2 = xmul<PC>(s2, s5);
    { double T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x44u, st32(s4));
    { double T = s3; s3 = s1; s1 = T; }
    { double A = s3, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s4 = ld(e.srf(esp + 0x44u));
    s5 = ld(e.srf(esp + 0x58u));
    if (cf) goto L_aea098;
    { double T = s5; s5 = s3; s3 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea0a7;
    ecx = 0x2u;
    goto L_aea0a7;
L_aea098:;
    { double T = s5; s5 = s0; s0 = T; }
    { double A = s5, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea0a3;
    ecx = 0x4u;
L_aea0a3:;
    { double T = s5; s5 = s0; s0 = T; }
    { double T = s5; s5 = s3; s3 = T; }
L_aea0a7:;
    { u32 A = ecx, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_aea201;
    switch (e.r32(ecx * 4 + 0xaea294u)) { case 0xaea0b7u: goto L_aea0b7; case 0xaea112u: goto L_aea112; case 0xaea16cu: goto L_aea16c; case 0xaea201u: goto L_aea201; case 0xaea207u: goto L_aea207; default: return e.trap(0xaea0b0u); }
L_aea0b7:;
    eax = e.r32(esi + 0x3cu);
    s1 = s5;
    ecx = e.r32(edi + 0x34u);
    s2 = s4;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s3; s3 = s2; s2 = T; }
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s3));
    { u32 A = ecx; u32 R = (u32)((i32)A >> 1); ecx = R; }
    ecx = (u32)(ecx + e.r32(eax + ebx + 0x8u));
    e.swf(esp + 0x8u, st32(s2));
    eax = (u32)(eax + ebx);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xaea0e8u); CallRet r = e.call(0xae9d80u, ecx, A, 6, RET_EAX, edx); e.popchk(0xaea0e8u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_TerrainQuadtree_WalkNode
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aea252;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aea246;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    goto L_aea1c7;
L_aea112:;
    edx = e.r32(edi + 0x34u);
    s1 = s5;
    eax = e.r32(esi + 0x3cu);
    s0 = s4;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s3; s3 = s2; s2 = T; }
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s3));
    edx = (u32)(edx ^ 0x2u);
    eax = (u32)(eax + ebx);
    e.swf(esp + 0x8u, st32(s2));
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    edx = (u32)(edx + e.r32(eax + 0x8u));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    ecx = esi;
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xaea145u); CallRet r = e.call(0xae9d80u, ecx, A, 6, RET_EAX, edx); e.popchk(0xaea145u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_TerrainQuadtree_WalkNode
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aea252;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aea246;
    s0 = ld(e.srf(esp + 0x54u));
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    goto L_aea1c7;
L_aea16c:;
    ecx = e.r32(edi + 0x34u);
    eax = e.r32(esi + 0x3cu);
    s2 = s4;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s3; s3 = s2; s2 = T; }
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s3));
    ecx = (u32)(ecx ^ 0x4u);
    { double T = s2; s2 = s1; s1 = T; }
    { u32 A = ecx; u32 R = (u32)((i32)A >> 1); ecx = R; }
    ecx = (u32)(ecx + e.r32(eax + ebx + 0x8u));
    e.swf(esp + 0x8u, st32(s2));
    eax = (u32)(eax + ebx);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xaea1a2u); CallRet r = e.call(0xae9d80u, ecx, A, 6, RET_EAX, edx); e.popchk(0xaea1a2u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_TerrainQuadtree_WalkNode
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aea252;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aea246;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
L_aea1c7:;
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xaea1d1u); CallRet r = e.call(0xae9a00u, ecx, A, 4, RET_EAX, edx); e.popchk(0xaea1d1u, 4); edx = r.edx; eax = r.eax; esp += 16; }   // BSP_TerrainQuadtree_NextChildSelect
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = ld(e.srf(esp + 0x48u));
    ecx = eax;
    s2 = ld(e.srf(esp + 0x58u));
    s3 = ld(e.srf(esp + 0x44u));
    { double T = s3; s3 = s2; s2 = T; }
L_aea1e5:;
    { u32 A = ecx, B = (u32)(0x8u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_aea260;
    s4 = ld(e.srf(esp + 0x50u));
    s5 = ld(e.srf(esp + 0x54u));
    { double T = s5; s5 = s4; s4 = T; }
    { double T = s5; s5 = s1; s1 = T; }
    { double T = s5; s5 = s4; s4 = T; }
    { double T = s5; s5 = s2; s2 = T; }
    { double T = s5; s5 = s4; s4 = T; }
    e.tick(); goto L_aea0a7;
L_aea201:;
    s1 = s5;
    s2 = s4;
    e.tick(); goto L_aea1e5;
L_aea207:;
    edx = e.r32(edi + 0x34u);
    eax = e.r32(esi + 0x3cu);
    s0 = s4;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s3; s3 = s2; s2 = T; }
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s3));
    edx = (u32)(edx ^ 0x6u);
    { double T = s2; s2 = s1; s1 = T; }
    eax = (u32)(eax + ebx);
    e.swf(esp + 0x8u, st32(s2));
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    edx = (u32)(edx + e.r32(eax + 0x8u));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    ecx = esi;
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xaea23cu); CallRet r = e.call(0xae9d80u, ecx, A, 6, RET_EAX, edx); e.popchk(0xaea23cu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_TerrainQuadtree_WalkNode
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aea252;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_aea268;
L_aea246:;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    eax = (u32)(eax | 0xffffffffu);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
L_aea252:;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
L_aea260:;
    s2 = s3;
L_aea268:;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
L_aea273:;
    s4 = s5;
    ebx = e.sr32(esp); esp += 4;
    s2 = s4;
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    s1 = s2;
    esi = e.sr32(esp); esp += 4;
    s0 = s1;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
L_aea28a:;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x34u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0xb192f0 BSP_Material_Destroy: 129 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b192f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc608u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, ebx);
    e.w32(ebx, 0xd5e520u);
    esi = e.r32(ebx + 0x7cu);
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, edi);
    if (zf) goto L_b1933e;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1932fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1932fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1933b;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb1933bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1933bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1933b:;
    e.w32(ebx + 0x7cu, edi);
L_b1933e:;
    ecx = (u32)(i32)(int16_t)e.r16(ebx + 0x34u);
    ebp = ebx + 0x10u;
    esi = ebp;
    edx = ebp + ecx * 4;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b19381;
L_b19350:;
    edi = e.r32(esi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b19372;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb19360u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb19360u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1936c;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1936cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1936cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1936c:;
    e.w32(esi, 0x0u);
L_b19372:;
    ecx = (u32)(i32)(int16_t)e.r16(ebp + 0x24u);
    esi = (u32)(esi + 0x4u);
    edx = ebp + ecx * 4;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b19350; }
L_b19381:;
    { u8 A = e.r8(ebx + 0x10du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b193ae;
    esi = e.r32(ebx + 0xcu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b193ae;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1939bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1939bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b193a7;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb193a7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb193a7u, 0); eax = r.eax; edx = r.edx; }   // 
L_b193a7:;
    e.w32(ebx + 0xcu, 0x0u);
L_b193ae:;
    { u32 A = e.r32(ebx + 0x100u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, 0x0u);
    if ((zf||sf!=of)) goto L_b1947f;
    ecx = ebx + 0x80u;
    e.sw32(esp + 0x10u, ecx);
    ebp = 0x1u;
L_b193d2:;
    edx = e.sr32(esp + 0x10u);
    esi = e.r32(edx);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b19464;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b193fa;
    ecx = e.r32(esi);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb193f3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb193f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb193fau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb193fau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b193fa:;
    { u32 V = 0xf8d3f0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb19405u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb19405u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(0xf8d408u, (u32)(e.r32(0xf8d408u) + ebp));
    edi = e.r32(esi + 0x84u);
    eax = e.r32(0xf8d40cu);
    ecx = e.r32(eax + edi * 4);
    esi = (u32)(esi - ecx);
    eax = 0x78787879u;
    { i64 P = (i64)(i32)eax * (i32)(esi); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    edx = (u32)e.r16(ecx + 0x4500u);
    eax = (u32)(u16)eax;
    e.w16(ecx + edx * 2 + 0x4400u, (u16)eax);
    e.w16(ecx + 0x4500u, (u16)(e.r16(ecx + 0x4500u) + (u16)ebp));
    { u32 A = edi, B = (u32)(e.r32(0xf8d418u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b19453;
    e.w32(0xf8d418u, edi);
L_b19453:;
    e.w32(0xf8d408u, (u32)(e.r32(0xf8d408u) - ebp));
    { u32 V = 0xf8d3f0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb19464u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb19464u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b19464:;
    eax = e.sr32(esp + 0x14u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x4u));
    eax = (u32)(eax + ebp);
    { u32 A = eax, B = (u32)(e.r32(ebx + 0x100u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if ((sf!=of)) { e.tick(); goto L_b193d2; }
L_b1947f:;
    ecx = ebx;
    e.sw32(esp + 0x24u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb1948eu); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1948eu, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb18200 BSP_NativeMaterialPool_AllocateSlot: 109 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b18200(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = esi + 0xcu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18210u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18210u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
    { u32 A = e.r32(esi + 0x34u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b182b2;
    eax = e.r32(esi + 0x2cu);
    { u32 V = 0x4584u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18230u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18230u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18246;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18242u); CallRet r = e.call(0xb17440u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18242u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeMaterialPool_InitializeSlab
    ebp = eax;
    goto L_b18248;
L_b18246:;
    ebp = 0u;
L_b18248:;
    eax = e.r32(esi + 0x30u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1829c;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18264u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18264u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b18289;
    ecx = edi;
L_b18272:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1827e;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b1827e:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b18272; }
L_b18289:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18299;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18296u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18296u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b18299:;
    e.w32(esi + 0x28u, edi);
L_b1829c:;
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x28u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b182ab;
    e.w32(eax, ebp);
L_b182ab:;
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
L_b182b2:;
    ecx = e.r32(esi + 0x28u);
    eax = e.r32(esi + 0x34u);
    eax = e.r32(ecx + eax * 4);
    e.w16(eax + 0x4580u, (u16)(e.r16(eax + 0x4580u) + 0xffffu));
    ecx = (u32)e.r16(eax + 0x4580u);
    edi = (u32)(u16)ecx;
    edi = (u32)e.r16(eax + edi * 2 + 0x4500u);
    edi = edi * 0x114u;
    edi = (u32)(edi + eax);
    { u16 A = (u16)ecx, B = (u16)((u16)ecx); u16 R = (u16)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1832b;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(esi + 0x34u, edx);
    if (!cf) goto L_b1832b;
    ecx = e.r32(esi + 0x28u);
    ecx = ecx + eax * 4;
    goto L_b18300;
L_b18300:;
    ebp = e.r32(ecx);
    { u16 A = e.r16(ebp + 0x4580u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b18328;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b18300; }
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18321u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18321u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b18328:;
    e.w32(esi + 0x34u, eax);
L_b1832b:;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18335u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18335u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1ddd0 BSP_RenderCommand_Destroy: 197 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1ddd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbcad1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0xcu, esi);
    e.w32(esi, 0xd5e5e0u);
    ebx = 0x2u;
    e.sw32(esp + 0x18u, ebx);
    ebp = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_b1de02:;
    edi = e.r32(ebp);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1de0fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1de0fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1de1b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1de1bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1de1bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1de1b:;
    ebp = (u32)(ebp + 0x4u);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    if (!zf) { e.tick(); goto L_b1de02; }
    edi = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x30u);
    edx = edi;
    eax = edx + ecx * 4;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1de5a;
L_b1de32:;
    ebp = e.r32(edi);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1de4a;
    ecx = ebp;
    { e.retslot(esp - 4, 0xb1de3fu); CallRet r = e.call(0xb1d760u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1de3fu, 0); eax = r.eax; edx = r.edx; }   // BSP_InstanceGroup_Destroy
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1de45u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1de45u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(edi, ebx);
L_b1de4a:;
    ecx = e.r32(esi + 0x30u);
    edx = e.r32(esi + 0x2cu);
    edi = (u32)(edi + 0x4u);
    eax = edx + ecx * 4;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b1de32; }
L_b1de5a:;
    edi = e.r32(esi + 0x4u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1de7a;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1de6bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1de6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1de77;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1de77u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1de77u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1de77:;
    e.w32(esi + 0x4u, ebx);
L_b1de7a:;
    edi = e.r32(esi + 0x28u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1de9a;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1de8bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1de8bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1de97;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1de97u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1de97u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1de97:;
    e.w32(esi + 0x28u, ebx);
L_b1de9a:;
    eax = e.r32(esi + 0x40u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x1u);
    if ((sf==of)) goto L_b1deed;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b1deed;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1deb2u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1deb2u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x3cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1ded7;
    ecx = edi;
L_b1dec0:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1decc;
    edx = e.r32(esi + 0x38u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b1decc:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x3cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b1dec0; }
L_b1ded7:;
    eax = e.r32(esi + 0x38u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1dee0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1dee0u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x38u, edi);
    e.w32(esi + 0x40u, 0x1u);
L_b1deed:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b1df0e;
    ecx = eax * 4;
    goto L_b1df00;
L_b1df00:;
    eax = e.r32(esi + 0x38u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b1df09;
    e.w32(eax, ebx);
L_b1df09:;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_b1df00; }
L_b1df0e:;
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = e.r32(esi + 0x3cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1df1e;
L_b1df16:;
    e.w32(esi + 0x3cu, (u32)(e.r32(esi + 0x3cu) + ebp));
    { u32 A = e.r32(esi + 0x3cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b1df16; }
L_b1df1e:;
    eax = e.r32(esi + 0x38u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x3cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1df2au); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1df2au, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    eax = e.r32(esi + 0x34u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw8(esp + 0x1cu, (u8)ebx);
    if ((sf==of)) goto L_b1df7f;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b1df7f;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1df44u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1df44u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x30u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1df69;
    ecx = edi;
L_b1df52:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1df5e;
    edx = e.r32(esi + 0x2cu);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b1df5e:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x30u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b1df52; }
L_b1df69:;
    eax = e.r32(esi + 0x2cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1df72u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1df72u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x2cu, edi);
    e.w32(esi + 0x34u, 0x1u);
L_b1df7f:;
    eax = e.r32(esi + 0x30u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if ((sf==of)) goto L_b1df9e;
    ecx = eax * 4;
    edi = edi;
L_b1df90:;
    eax = e.r32(esi + 0x2cu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b1df99;
    e.w32(eax, ebx);
L_b1df99:;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_b1df90; }
L_b1df9e:;
    { u32 A = e.r32(esi + 0x30u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1dfab;
L_b1dfa3:;
    e.w32(esi + 0x30u, (u32)(e.r32(esi + 0x30u) + ebp));
    { u32 A = e.r32(esi + 0x30u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b1dfa3; }
L_b1dfab:;
    eax = e.r32(esi + 0x2cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1dfb7u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1dfb7u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    eax = e.r32(esi + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebp);
    if (zf) goto L_b1dfdb;
    esi = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1dfd4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1dfd4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1dfdbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1dfdbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1dfdb:;
    ecx = e.sr32(esp + 0x10u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1c8c0 BSP_RenderEntries_OrderThreeSamples: 40 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b1c8c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    edi = ecx;
    edx = e.r32(edi);
    ecx = e.r32(esi);
    { e.retslot(esp - 4, 0xb1c8d2u); CallRet r = e.call(ebp, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1c8d2u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1c8de;
    ecx = e.r32(edi);
    eax = e.r32(esi);
    e.w32(esi, ecx);
    e.w32(edi, eax);
L_b1c8de:;
    ebx = e.sr32(esp + 0x14u);
    edx = e.r32(esi);
    ecx = e.r32(ebx);
    { e.retslot(esp - 4, 0xb1c8e8u); CallRet r = e.call(ebp, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1c8e8u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1c8f4;
    edx = e.r32(esi);
    eax = e.r32(ebx);
    e.w32(ebx, edx);
    e.w32(esi, eax);
L_b1c8f4:;
    edx = e.r32(edi);
    ecx = e.r32(esi);
    { e.retslot(esp - 4, 0xb1c8fau); CallRet r = e.call(ebp, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1c8fau, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1c906;
    ecx = e.r32(edi);
    eax = e.r32(esi);
    e.w32(esi, ecx);
    e.w32(edi, eax);
L_b1c906:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb1edc0 BSP_RenderCommand_InitializeContextAndBatches: 162 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b1edc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1edcau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1edcau, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ecx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1edf4;
    e.w32(eax, 0xceb130u);
    e.w32(eax + 0x4u, 0x1u);
    e.w32(eax, 0xd5e5c4u);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, ecx);
    e.w32(eax + 0x10u, ecx);
    e.w32(eax + 0x14u, ecx);
    goto L_b1edf6;
L_b1edf4:;
    eax = 0u;
L_b1edf6:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(0xce2220u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(0xce221cu);
    e.w32(esi + 0x28u, eax);
    eax = e.sr32(esp + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x4u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ee36;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x4u, eax);
    if (zf) goto L_b1ee20;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ee20u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ee20u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1ee20:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ee36;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ee2au); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ee2au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ee36;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1ee36u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ee36u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1ee36:;
    eax = e.r32(esi + 0x28u);
    edi = e.r32(eax + 0x8u);
    ecx = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x8u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ee69;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(eax, ecx);
    if (zf) goto L_b1ee53;
    ecx = (u32)(ecx + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ee53u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ee53u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1ee53:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ee69;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ee5du); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ee5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ee69;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1ee69u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ee69u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1ee69:;
    eax = e.r32(esi + 0x28u);
    edi = e.r32(eax + 0xcu);
    ecx = e.sr32(esp + 0x1cu);
    eax = (u32)(eax + 0xcu);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ee9c;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(eax, ecx);
    if (zf) goto L_b1ee86;
    ecx = (u32)(ecx + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ee86u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ee86u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1ee86:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ee9c;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ee90u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ee90u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ee9c;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1ee9cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ee9cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1ee9c:;
    eax = e.r32(esi + 0x28u);
    edi = e.r32(eax + 0x14u);
    ecx = e.sr32(esp + 0x20u);
    eax = (u32)(eax + 0x14u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1eecf;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(eax, ecx);
    if (zf) goto L_b1eeb9;
    ecx = (u32)(ecx + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1eeb9u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1eeb9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1eeb9:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1eecf;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1eec3u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1eec3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1eecf;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1eecfu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1eecfu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1eecf:;
    ecx = e.r32(esi + 0x28u);
    e.w32(ecx + 0x10u, esi);
    edi = esi + 0xcu;
    ebp = 0x2u;
    ecx = ecx;
L_b1eee0:;
    { e.retslot(esp - 4, 0xb1eee5u); CallRet r = e.call(0xb1e870u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1eee5u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderBatchPool_GetSingleton
    ecx = eax + 0x4u;
    { e.retslot(esp - 4, 0xb1eeedu); CallRet r = e.call(0xb1d5b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1eeedu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderBatchPool_Acquire
    e.w32(edi, eax);
    edi = (u32)(edi + 0x4u);
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    if (!zf) { e.tick(); goto L_b1eee0; }
    ebx = 0x1u;
    { u32 A = e.r32(esi + 0x14u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ef37;
    { e.retslot(esp - 4, 0xb1ef06u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ef06u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1ef10u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1ef10u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ef2d;
    ecx = e.r32(esi + 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1ef26u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1ef26u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1ef2du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1ef2du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b1ef2d:;
    e.w32(esi + 0x18u, edi);
    e.w32(esi + 0x14u, ebx);
    e.w8(edi + 0x1u, 0x0u);
L_b1ef37:;
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b1ef53;
    edx = e.r32(esi + 0x14u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9a38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1ef50u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1ef50u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b1ef53:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb15090 BSP_RendererRecords_Clear: 26 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b15090(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x68cu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b150a9;
    { e.retslot(esp - 4, 0xb150a9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb150a9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b150a9:;
    ebx = e.r32(esi + 0x4u);
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b150b6;
    { e.retslot(esp - 4, 0xb150b6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb150b6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b150b6:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb150c6u); CallRet r = e.call(0xb14480u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb150c6u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RendererRecords_Erase
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb17840 BSP_LightingRecord_Initialize: 56 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b17840(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = ecx;
    e.sw32(esp, x0.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax, ecx);
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0xcu, edx);
    e.sw32(esp, x0.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax + 0x10u, ecx);
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x14u, edx);
    e.sw32(esp + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0x18u, ecx);
    e.w32(eax + 0x1cu, edx);
    e.sw32(esp, x0.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax + 0x20u, ecx);
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x24u, edx);
    e.sw32(esp + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0x28u, ecx);
    e.sw32(esp, x0.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax + 0x2cu, edx);
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x30u, ecx);
    e.sw32(esp + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.w32(eax + 0x34u, edx);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    x0 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    e.w32(eax + 0x38u, ecx);
    e.w32(eax + 0x3cu, edx);
    e.w32(eax + 0x40u, x0.u[0]);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1dce0 BSP_RenderEntries_SortIntrospective: 98 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b1dce0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    ebx = ecx;
    eax = edi;
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(0x20u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1dd73;
    esi = e.sr32(esp + 0x1cu);
    goto L_b1dd00;
L_b1dd00:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_b1dd90;
    eax = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = ebx;
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1dd19u); CallRet r = e.call(0xb1d280u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1dd19u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_PartitionEqualPivot
    ebp = e.sr32(esp + 0x14u);
    eax = esi;
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    esi = eax;
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    edx = e.sr32(esp + 0x10u);
    { u32 A = eax; u32 R = (u32)((i32)A >> 1); eax = R; }
    esi = (u32)(esi + eax);
    ecx = edi;
    eax = edx;
    ecx = (u32)(ecx - ebp);
    eax = (u32)(eax - ebx);
    ecx = (u32)(ecx & 0xfffffffcu);
    eax = (u32)(eax & 0xfffffffcu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b1dd54;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1dd50u); CallRet r = e.call(0xb1dce0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1dd50u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_SortIntrospective
    ebx = ebp;
    goto L_b1dd67;
L_b1dd54:;
    edx = e.sr32(esp + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1dd63u); CallRet r = e.call(0xb1dce0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1dd63u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_SortIntrospective
    edi = e.sr32(esp + 0x10u);
L_b1dd67:;
    eax = edi;
    eax = (u32)(eax - ebx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(0x20u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b1dd00; }
L_b1dd73:;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1dd86;
    eax = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1dd86u); CallRet r = e.call(0xb1d420u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1dd86u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderEntries_InsertionSort
L_b1dd86:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b1dd90:;
    { u32 A = eax, B = (u32)(0x20u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_b1dd73; }
    eax = edi;
    eax = (u32)(eax - ebx);
    eax = (u32)(eax & 0xfffffffcu);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1ddb3;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1ddb3u); CallRet r = e.call(0xb1d020u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1ddb3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_RenderEntries_MakeHeap
L_b1ddb3:;
    edx = e.sr32(esp + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ddc1u); CallRet r = e.call(0xb1d6a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ddc1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderEntries_SortHeap
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb14480 BSP_RendererRecords_Erase: 49 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b14480(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = ecx;
    if (zf) goto L_b14492;
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x18u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14497;
L_b14492:;
    { e.retslot(esp - 4, 0xb14497u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14497u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b14497:;
    edx = e.sr32(esp + 0x1cu);
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b144f0;
    eax = e.r32(ebp + 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x20u, 0x0u);
    esi = e.sr32(esp + 0x20u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb144c4u); CallRet r = e.call(0xb13630u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb144c4u, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererRecords_CopyTail
    ebx = e.r32(ebp + 0x8u);
    edi = eax;
    esp = (u32)(esp + 0x18u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = edi;
    if (zf) goto L_b144e3;
L_b144d2:;
    ecx = esi;
    { e.retslot(esp - 4, 0xb144d9u); CallRet r = e.call(0xb10740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb144d9u, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererRecord_Destroy
    esi = (u32)(esi + 0x12cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b144d2; }
L_b144e3:;
    ecx = e.sr32(esp + 0x1cu);
    esi = e.sr32(esp + 0x18u);
    e.w32(ebp + 0x8u, edi);
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b144f0:;
    eax = e.sr32(esp + 0xcu);
    e.w32(eax, esi);
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ecx);
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb151e0 BSP_SceneRenderer_DrawStatsOverlay: 317 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b151e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc450u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x44u);
    { u8 A = e.r8(ecx + 0x681u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, ecx);
    if (zf) goto L_b155fc;
    esi = e.r32(ecx + 0x694u);
    edi = 0u;
    { u32 A = e.r32(ecx + 0x690u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = ecx + 0x68cu;
    e.sw32(esp + 0x10u, 0x14u);
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x20u, edi);
    if ((cf||zf)) goto L_b1524a;
    { e.retslot(esp - 4, 0xb1524au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1524au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b1524a:;
    ebp = e.r32(ebx + 0x4u);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b15257;
    { e.retslot(esp - 4, 0xb15257u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15257u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b15257:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b15260;
    { e.retslot(esp - 4, 0xb15260u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15260u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b15260:;
    ecx = esi;
    ecx = (u32)(ecx - ebp);
    eax = 0x1b4e81b5u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 5); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1527fu); CallRet r = e.call(0xb148e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1527fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderStats_SortRecords
    ebp = e.r32(ebx + 0x4u);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b15290;
    { e.retslot(esp - 4, 0xb1528cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1528cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b15290:;
    esi = e.r32(ebx + 0x8u);
    { u32 A = e.r32(ebx + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b1529d;
    { e.retslot(esp - 4, 0xb1529du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1529du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b1529d:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b152a6;
    { e.retslot(esp - 4, 0xb152a6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb152a6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b152a6:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b155a1;
    edi = e.sr32(esp + 0x30u);
    eax = e.r32(edi + 0x6a4u);
    edi = (u32)(edi + 0x69cu);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, eax);
    if ((cf||zf)) goto L_b152cc;
    { e.retslot(esp - 4, 0xb152ccu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb152ccu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b152cc:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b152d6;
    { e.retslot(esp - 4, 0xb152d6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb152d6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b152d6:;
    eax = ebp + 0x11cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x38u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb152ebu); CallRet r = e.call(0xb105b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb152ebu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneRenderer_FindStatsFilterName
    esi = eax;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b152f7;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b152fc;
L_b152f7:;
    { e.retslot(esp - 4, 0xb152fcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb152fcu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b152fc:;
    edx = e.sr32(esp + 0x34u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b15588;
    eax = e.sr32(esp + 0x14u);
    eax = eax * 0x1f4u;
    e.sw32(esp + 0x1cu, 0x0u);
    e.sw32(esp + 0x18u, eax);
    esi = ebp + 0x4u;
L_b15322:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1532c;
    { e.retslot(esp - 4, 0xb1532cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1532cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b1532c:;
    ecx = e.sr32(ebp);
    { e.retslot(esp - 4, 0xb15334u); CallRet r = e.call(0xb172d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15334u, 0); edx = r.edx; eax = r.eax; }   // BSP_Effect_GetName
    edi = eax;
    eax = 0u;
    e.sw32(esp + 0x38u, eax);
    e.sw32(esp + 0x3cu, eax);
    eax = esp + 0x38u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b15371;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb15356u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb15356u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b15371;
    ecx = e.sr32(esp + 0x38u);
    edx = e.r32(edi + 0x4u);
    eax = e.sr32(esp + 0x3cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1536eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1536eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b15371:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x64u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1538cu); CallRet r = e.call(0x4bcb80u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1538cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindAnyByte
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b15402;
    { u32 V = 0x3e8u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb153a8u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb153a8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    edi = eax;
    edx = esp + 0x38u;
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x1u);
    if (zf) goto L_b153de;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb153c3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb153c3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b153de;
    eax = e.sr32(esp + 0x38u);
    ecx = e.r32(edi + 0x4u);
    edx = e.sr32(esp + 0x3cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb153dbu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb153dbu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b153de:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x0u);
    if (zf) goto L_b15402;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb153fbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb153fbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb15402u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb15402u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b15402:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1540c;
    { e.retslot(esp - 4, 0xb1540cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1540cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b1540c:;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1552b;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1543d;
    { e.retslot(esp - 4, 0xb1541fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1541fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1543d;
    { e.retslot(esp - 4, 0xb15429u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15429u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1543d;
    { e.retslot(esp - 4, 0xb15433u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15433u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1543d;
    { e.retslot(esp - 4, 0xb1543du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1543du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b1543d:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, eax);
    if (!zf) goto L_b15451;
    e.sw32(esp + 0x34u, 0xf8d3a0u);
L_b15451:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1545b;
    { e.retslot(esp - 4, 0xb1545bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1545bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b1545b:;
    edi = e.sr32(ebp + 0x120u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1546a;
    edi = 0xf8d3a0u;
L_b1546a:;
    { e.retslot(esp - 4, 0xb1546fu); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1546fu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    ecx = e.r32(esi + 0xe0u);
    edx = e.r32(esi + 0xa8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x38u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x44u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x2cu);
    ecx = edi;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x50u, ecx);
    s0 = (double)(i32)e.sr32(esp + 0x50u);
    { u32 V = 0xd5e4b4u; esp -= 4; e.sw32(esp, V); }
    if ((sf==of)) goto L_b154ac;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b154ac:;
    edx = e.sr32(esp + 0x38u);
    esp = (u32)(esp - 0x8u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.swf(esp + 0x4u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x40u);
    if ((sf==of)) goto L_b154c5;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b154c5:;
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40)}; e.retslot(esp - 4, 0xb154ceu); CallRet r = e.call(0x4b47e0u, ecx, A, 11, RET_EAX, edx); e.popchk(0xb154ceu, 0); edx = r.edx; }   // 
    edi = (u32)(edi + 0x12u);
    esp = (u32)(esp + 0x2cu);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x10u, edi);
    if (cf) goto L_b154e2;
    { e.retslot(esp - 4, 0xb154e2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb154e2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b154e2:;
    eax = e.r32(esi);
    e.sw32(esp + 0x2cu, (u32)(e.sr32(esp + 0x2cu) + eax));
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b154f2;
    { e.retslot(esp - 4, 0xb154f2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb154f2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b154f2:;
    ecx = e.r32(esi + 0x38u);
    e.sw32(esp + 0x28u, (u32)(e.sr32(esp + 0x28u) + ecx));
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1550d;
    { e.retslot(esp - 4, 0xb15503u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15503u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1550d;
    { e.retslot(esp - 4, 0xb1550du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1550du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b1550d:;
    edx = e.r32(esi + 0xa8u);
    e.sw32(esp + 0x24u, (u32)(e.sr32(esp + 0x24u) + edx));
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b15521;
    { e.retslot(esp - 4, 0xb15521u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15521u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b15521:;
    eax = e.r32(esi + 0xe0u);
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + eax));
L_b1552b:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x258u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b1554a;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x1u));
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0x1f4u));
    e.sw32(esp + 0x10u, 0x14u);
L_b1554a:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0xffffffffu);
    if (zf) goto L_b15571;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1556au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1556au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb15571u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb15571u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b15571:;
    eax = e.sr32(esp + 0x1cu);
    eax = (u32)(eax + 0x1u);
    esi = (u32)(esi + 0x4u);
    { u32 A = eax, B = (u32)(0xeu); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    if (cf) { e.tick(); goto L_b15322; }
L_b15588:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b15592;
    { e.retslot(esp - 4, 0xb15592u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15592u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b15592:;
    edi = e.sr32(esp + 0x14u);
    ebp = (u32)(ebp + 0x12cu);
    e.tick(); goto L_b15290;
L_b155a1:;
    edx = e.sr32(esp + 0x20u);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    eax = e.sr32(esp + 0x24u);
    ecx = e.sr32(esp + 0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0x30u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e484u; esp -= 4; e.sw32(esp, V); }
    if ((sf==of)) goto L_b155cc;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b155cc:;
    edi = edi * 0x1f4u;
    esp = (u32)(esp - 0x8u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x50u, edi);
    e.swf(esp + 0x4u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x50u);
    if ((sf==of)) goto L_b155eb;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b155eb:;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0xb155f3u); CallRet r = e.call(0x4c14c0u, ecx, A, 7, RET_EAX, edx); e.popchk(0xb155f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xb155f9u); CallRet r = e.call(0x4b47e0u, ecx, A, 8, RET_EAX, edx); e.popchk(0xb155f9u, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x20u);
L_b155fc:;
    ecx = e.sr32(esp + 0x54u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaee0f0 BSP_TextureAtlasItem_MatchesName: 45 lenh exe, ret 0x4
template <int PC, class E> CallRet l_aee0f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esi = edi + 0xcu;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee104u); CallRet r = e.call(0x435c40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaee104u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee110;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aee110:;
    eax = e.r32(esi);
    ecx = e.r32(ebx);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_aee120;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aee120:;
    eax = (u32)(eax - ecx);
    ecx = e.r32(edi + 0x10u);
    { u8 A = e.r8(ecx + eax - 0x1u), B = (u8)(0x2fu); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_aee144;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee135u); CallRet r = e.call(0x43e9a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee135u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_MatchesAtOffset
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee144;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aee144:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = 0u;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb13030 BSP_RenderDiagnostics_SetCommandLabel: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b13030(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx + 0x684u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13064;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1304cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1304cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13064;
    ecx = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb13061u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb13061u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b13064:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb18b20 BSP_Material_RegisterFloatParameter: 8 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b18b20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x8u);
    edx = e.sr32(esp + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb18b33u); CallRet r = e.call(0xb17e10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb18b33u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Material_RegisterParameter
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb1cd90 BSP_RenderBatchLock_GetSingleton: 51 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1cd90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc9b3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0x109dbbcu);
    esp = (u32)(esp - 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ce3e;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xb1cdbbu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1cdbbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, 0xce37fcu);
    e.sw32(esp + 0xcu, esi);
    if (zf) goto L_b1cdd9;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1cdd5u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1cdd5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_b1cdd9:;
    e.sw32(esp + 0x18u, 0x0u);
    { u32 A = e.r32(0x109dbbcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1ce29;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1cdf1u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1cdf1u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x1u);
    if (zf) goto L_b1ce0a;
    ecx = eax;
    { e.retslot(esp - 4, 0xb1ce08u); CallRet r = e.call(0xb1c9d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ce08u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderBatchLock_Construct
    goto L_b1ce0c;
L_b1ce0a:;
    eax = 0u;
L_b1ce0c:;
    e.sw8(esp + 0x18u, 0x0u);
    e.w32(0x109dbbcu, eax);
    { e.retslot(esp - 4, 0xb1ce1bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1ce1bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0x109dbbcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ce29u); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ce29u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_b1ce29:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ce38;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1ce38u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1ce38u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1ce38:;
    eax = e.r32(0x109dbbcu);
    esi = e.sr32(esp); esp += 4;
L_b1ce3e:;
    ecx = e.sr32(esp + 0xcu);
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1d5b0 BSP_RenderBatchPool_Acquire: 62 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1d5b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbca04u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    { e.retslot(esp - 4, 0xb1d5d2u); CallRet r = e.call(0xb1cd90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d5d2u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderBatchLock_GetSingleton
    esi = e.r32(eax + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xce37fcu);
    e.sw32(esp + 0x18u, esi);
    if (zf) goto L_b1d5f0;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1d5ecu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1d5ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_b1d5f0:;
    eax = e.r32(ebp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0x0u);
    if (zf) goto L_b1d62c;
    ecx = e.r32(ebp);
    edi = e.r32(ecx + eax * 4 - 0x4u);
    eax = (u32)(eax + 0xffffffffu);
    e.sw32(esp + 0xcu, edi);
    e.w32(ebp + 0x4u, eax);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24u, 0x1u);
    if (zf) goto L_b1d656;
    ecx = edi;
    { e.retslot(esp - 4, 0xb1d624u); CallRet r = e.call(0xb51d20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d624u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderBatch_Construct
    e.w32(edi, 0xd5e5acu);
    goto L_b1d656;
L_b1d62c:;
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1d633u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1d633u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24u, 0x2u);
    if (zf) goto L_b1d654;
    ecx = edi;
    { e.retslot(esp - 4, 0xb1d64cu); CallRet r = e.call(0xb51d20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d64cu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderBatch_Construct
    e.w32(edi, 0xd5e5acu);
    goto L_b1d656;
L_b1d654:;
    edi = 0u;
L_b1d656:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d665;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1d665u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1d665u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1d665:;
    ecx = e.sr32(esp + 0x1cu);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaefb20 BSP_TextureAtlas_FindItem: 342 lenh exe, ret 0x4
template <int PC, class E> CallRet l_aefb20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba818u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    eax = e.sr32(ebp + 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    if (zf) goto L_aefed7;
    { u8 A = e.r8(eax), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aefed7;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaefb66u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaefb66u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xce3a70u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x38u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaefb78u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaefb78u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefb8bu); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefb8bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    esi = eax;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aefbac;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefba5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefba5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefbacu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefbacu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aefbac:;
    { u32 A = esi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aefbbd;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefbbdu); CallRet r = e.call(0x43bbf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefbbdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ResizeAndFill
L_aefbbd:;
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaefbcbu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaefbcbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xce7894u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x38u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaefbdeu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaefbdeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x40u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefbfbu); CallRet r = e.call(0x4cad40u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefbfbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_String_ReplaceSubstrings
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x1u);
    if (zf) goto L_aefc1f;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefc18u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefc18u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefc1fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefc1fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aefc1f:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_aefc43;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefc3cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefc3cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefc43u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefc43u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aefc43:;
    eax = e.sr32(esp + 0x14u);
    { u8 A = e.r8(eax), B = (u8)(0x2fu); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_aefccb;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x3u);
L_aefc52:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefc67u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefc67u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    edx = esp + 0x10u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, (u8)ebx);
    if (zf) goto L_aefc9c;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefc81u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefc81u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aefc9c;
    eax = e.sr32(esp + 0x10u);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefc99u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefc99u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aefc9c:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_aefcc0;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefcb9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefcb9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefcc0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefcc0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aefcc0:;
    eax = e.sr32(esp + 0x14u);
    { u8 A = e.r8(eax), B = (u8)(0x2fu); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_aefc52; }
    ebx = 0u;
L_aefccb:;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0xaefcd4u); CallRet r = e.call(0x4bcc00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaefcd4u, 0); eax = r.eax; edx = r.edx; }   // BSP_String_LowercaseAscii
    esi = 0u;
    { u32 A = e.r32(edi + 0x8u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aefd02;
    goto L_aefce0;
L_aefce0:;
    ecx = e.r32(edi + 0x4u);
    eax = ecx + esi * 4;
    ecx = e.r32(eax);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaefcf2u); CallRet r = e.call(0xaee0f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaefcf2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlasItem_MatchesName
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aefe15;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_aefce0; }
L_aefd02:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefd17u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefd17u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x18u);
    if (zf) goto L_aefd35;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefd32u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefd32u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aefd35:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefd48u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefd48u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = eax;
    if (zf) goto L_aefd61;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefd5au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefd5au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefd61u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefd61u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aefd61:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_aefeb0;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefd80u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefd80u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    eax = esp + 0x10u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x4u);
    if (zf) goto L_aefdb8;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefd9du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefd9du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aefdb8;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefdb5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefdb5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aefdb8:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_aefddc;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefdd5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefdd5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefddcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefddcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aefddc:;
    ecx = e.sr32(esp + 0xcu);
    ebx = 0u;
    { u32 A = e.r32(ecx + 0x8u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aefeb0;
    goto L_aefdf0;
L_aefdf0:;
    edx = e.sr32(esp + 0xcu);
    eax = e.r32(edx + 0x4u);
    edi = e.r32(eax + ebx * 4);
    ecx = e.sr32(esp + 0x10u);
    eax = eax + ebx * 4;
    eax = e.r32(edi + 0xcu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = edi + 0xcu;
    if (!zf) goto L_aefe7d;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aefe54;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_aefe74;
L_aefe15:;
    ecx = e.sr32(esp + 0x10u);
    edx = e.sr32(esp + 0x14u);
    eax = e.r32(edi + 0x4u);
    esi = e.r32(eax + esi * 4);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefe37u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefe37u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefe3eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefe3eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    eax = esi;
    ecx = e.sr32(esp + 0x2cu);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aefe54:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aefe5f;
    eax = 0x1u;
    goto L_aefe74;
L_aefe5f:;
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefe6du); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefe6du, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    ecx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x8u);
L_aefe74:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aefef1;
L_aefe7d:;
    eax = e.r32(esi);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_aefea0;
    eax = (u32)(eax - ecx);
    ecx = e.r32(edi + 0x10u);
    { u8 A = e.r8(ecx + eax - 0x1u), B = (u8)(0x2fu); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_aefea0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaefe9cu); CallRet r = e.call(0x43e9a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaefe9cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_MatchesAtOffset
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aefeed;
L_aefea0:;
    eax = e.sr32(esp + 0xcu);
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_aefdf0; }
L_aefeb0:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0xffffffffu);
    if (zf) goto L_aefed7;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefed0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefed0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaefed7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaefed7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aefed7:;
    eax = 0u;
    ecx = e.sr32(esp + 0x2cu);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aefeed:;
    ecx = e.sr32(esp + 0x10u);
L_aefef1:;
    edx = e.sr32(esp + 0xcu);
    eax = e.r32(edx + 0x4u);
    ebx = e.r32(eax + ebx * 4);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0xffffffffu);
    if (zf) goto L_aeff1e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeff17u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeff17u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeff1eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeff1eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeff1e:;
    ecx = e.sr32(esp + 0x2cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = ebx;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb0d0b0 BSP_RenderService_SetValue224: 3 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b0d0b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    e.w32(ecx + 0x224u, x0.u[0]);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1cf80 BSP_RenderEntries_ChooseMedianPivot: 62 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b1cf80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x10u);
    eax = ebp;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(0x28u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    if ((zf||sf!=of)) goto L_b1d007;
    eax = (u32)(eax + 0x1u);
    edx = (u32)((i32)eax >> 31);
    edx = (u32)(edx & 0x7u);
    eax = (u32)(eax + edx);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x1cu);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    edx = eax * 8;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, edx);
    esi = eax * 4;
    edx = (u32)(edx + ecx);
    eax = esi + ecx;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = eax;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1cfcdu); CallRet r = e.call(0xb1c8c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1cfcdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_OrderThreeSamples
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esi + edi;
    ecx = edi;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx - esi);
    edx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1cfddu); CallRet r = e.call(0xb1c8c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1cfddu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_OrderThreeSamples
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx - e.sr32(esp + 0x18u));
    ebp = (u32)(ebp - esi);
    edx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1cff0u); CallRet r = e.call(0xb1c8c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1cff0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_OrderThreeSamples
    ecx = e.sr32(esp + 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1cffdu); CallRet r = e.call(0xb1c8c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1cffdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_OrderThreeSamples
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b1d007:;
    edx = e.sr32(esp + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1d014u); CallRet r = e.call(0xb1c8c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1d014u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_RenderEntries_OrderThreeSamples
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb13510 BSP_RenderDiagnostics_ResetCommandLabel: 52 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b13510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc278u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 A = e.r32(0xf8d39cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b135a6;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9a38u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb13542u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb13542u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = e.r32(0xf8d39cu);
    ebx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp + 0xcu);
    esi = (u32)(esi + 0x684u);
    eax = esp + 0xcu;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0x0u);
    if (zf) goto L_b13584;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb13570u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb13570u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b13584;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb13581u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb13581u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b13584:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0xffffffffu);
    if (zf) goto L_b135a3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1359cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1359cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb135a3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb135a3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b135a3:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b135a6:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1c630 BSP_PooledRenderBatch_DeletingDestructor: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b1c630(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb1c638u); CallRet r = e.call(0xb51d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1c638u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderBatch_Destruct
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1c648;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1c645u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1c645u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b1c648:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb0cf80 BSP_RenderService_SetSightBlur: 13 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b0cf80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.srf(esp + 0x8u));
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    s1 = e.r64f(0xd7a290u);
    e.w32(ecx + 0x250u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.w32(ecx + 0x254u, x0.u[0]);
    if ((cf||zf)) goto L_b0cfb6;
    e.w8(ecx + 0x21bu, 0x0u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b0cfb6:;
    e.w8(ecx + 0x21bu, 0x1u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb1cb30 BSP_RenderCommandQueue_GetBatchSortConfiguration: 11 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b1cb30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(ecx + eax * 8 + 0x4u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    e.w8(esi, (u8)edx);
    eax = e.r32(ecx + eax * 8 + 0x8u);
    ecx = e.sr32(esp + 0x10u);
    e.w32(ecx, eax);
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb1e870 BSP_RenderBatchPool_GetSingleton: 53 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1e870(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbcb58u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0x108fe8cu);
    esp = (u32)(esp - 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1e912;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xb1e89au); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1e89au, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, 0xce37fcu);
    e.sw32(esp + 0xcu, esi);
    if (zf) goto L_b1e8b8;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1e8b4u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1e8b4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_b1e8b8:;
    e.sw32(esp + 0x18u, edi);
    { u32 A = e.r32(0x108fe8cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1e8fd;
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1e8cbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1e8cbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1e8e3;
    e.w32(eax + 0x4u, edi);
    e.w32(eax + 0x8u, edi);
    e.w32(eax + 0xcu, edi);
    e.w32(eax, 0xd5e5dcu);
    goto L_b1e8e5;
L_b1e8e3:;
    eax = 0u;
L_b1e8e5:;
    e.w32(0x108fe8cu, eax);
    { e.retslot(esp - 4, 0xb1e8efu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1e8efu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0x108fe8cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1e8fdu); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1e8fdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_b1e8fd:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1e90c;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1e90cu); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1e90cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b1e90c:;
    eax = e.r32(0x108fe8cu);
    esi = e.sr32(esp); esp += 4;
L_b1e912:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb17a80 BSP_NativeMaterialPool_ReturnSlot: 33 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b17a80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb17a8fu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb17a8fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
    eax = e.sr32(esp + 0x10u);
    ebx = e.r32(eax + 0x110u);
    ecx = e.r32(esi + 0x28u);
    ecx = e.r32(ecx + ebx * 4);
    eax = (u32)(eax - ecx);
    edx = eax;
    eax = 0x76b981dbu;
    { i64 P = (i64)(i32)eax * (i32)(edx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 7); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    edx = (u32)e.r16(ecx + 0x4580u);
    e.w16(ecx + edx * 2 + 0x4500u, (u16)eax);
    e.w16(ecx + 0x4580u, (u16)(e.r16(ecx + 0x4580u) + 0x1u));
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x34u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b17ad7;
    e.w32(esi + 0x34u, ebx);
L_b17ad7:;
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0xffffffffu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb17ae2u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb17ae2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1d120 BSP_RenderCommandContext_Destroy: 66 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1d120(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc9c8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.w32(esi, 0xd5e5c4u);
    edi = e.r32(esi + 0x8u);
    ebp = e.r32(0xce2220u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_b1d16e;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1d15fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1d15fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d16b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1d16bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d16bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b1d16b:;
    e.w32(esi + 0x8u, ebx);
L_b1d16e:;
    edi = e.r32(esi + 0xcu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d18a;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1d17bu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1d17bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d187;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1d187u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d187u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1d187:;
    e.w32(esi + 0xcu, ebx);
L_b1d18a:;
    edi = e.r32(esi + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d1a6;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1d197u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1d197u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1d1a3;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb1d1a3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d1a3u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1d1a3:;
    e.w32(esi + 0x14u, ebx);
L_b1d1a6:;
    ecx = esi;
    e.sw32(esp + 0x1cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xb1d1b5u); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d1b5u, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb17440 BSP_NativeMaterialPool_InitializeSlab: 22 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b17440(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w16(eax + 0x4580u, 0x40u);
    edx = 0u;
    edi = eax + 0x110u;
    esi = eax + 0x4500u;
L_b17460:;
    ecx = 0x3fu;
    ecx = (u32)(ecx - edx);
    e.w16(esi, (u16)ecx);
    e.w32(edi, ebx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x2u);
    edi = (u32)(edi + 0x114u);
    { u32 A = edx, B = (u32)(0x40u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b17460; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb185a0 BSP_NativeMaterialParameterPool_AllocateSlot: 109 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b185a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = esi + 0xcu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb185b0u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb185b0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
    { u32 A = e.r32(esi + 0x34u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b18652;
    eax = e.r32(esi + 0x2cu);
    { u32 V = 0x4504u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb185d0u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb185d0u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b185e6;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb185e2u); CallRet r = e.call(0xb17510u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb185e2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeMaterialParameterPool_InitializeSlab
    ebp = eax;
    goto L_b185e8;
L_b185e6:;
    ebp = 0u;
L_b185e8:;
    eax = e.r32(esi + 0x30u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1863c;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18604u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18604u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b18629;
    ecx = edi;
L_b18612:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1861e;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b1861e:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b18612; }
L_b18629:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18639;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18636u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18636u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b18639:;
    e.w32(esi + 0x28u, edi);
L_b1863c:;
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x28u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1864b;
    e.w32(eax, ebp);
L_b1864b:;
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
L_b18652:;
    ecx = e.r32(esi + 0x28u);
    eax = e.r32(esi + 0x34u);
    eax = e.r32(ecx + eax * 4);
    e.w16(eax + 0x4500u, (u16)(e.r16(eax + 0x4500u) + 0xffffu));
    ecx = (u32)e.r16(eax + 0x4500u);
    edi = (u32)(u16)ecx;
    edi = (u32)e.r16(eax + edi * 2 + 0x4400u);
    edi = edi * 0x88u;
    edi = (u32)(edi + eax);
    { u16 A = (u16)ecx, B = (u16)((u16)ecx); u16 R = (u16)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b186cb;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(esi + 0x34u, edx);
    if (!cf) goto L_b186cb;
    ecx = e.r32(esi + 0x28u);
    ecx = ecx + eax * 4;
    goto L_b186a0;
L_b186a0:;
    ebp = e.r32(ecx);
    { u16 A = e.r16(ebp + 0x4500u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b186c8;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b186a0; }
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb186c1u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb186c1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b186c8:;
    e.w32(esi + 0x34u, eax);
L_b186cb:;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb186d5u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb186d5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1bf40 BSP_RenderCommand_GetCamera: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1bf40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x28u);
    eax = e.r32(eax + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb0d190 BSP_RenderService_FlushListener: 5 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b0d190(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.r32(ecx + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b0d19c;
    { e.ret_esp(esp + 4u); return e.call(0xb4f030u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_DistortionOwner_ReleaseObjects
L_b0d19c:;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1cc80 BSP_RenderCommandPointers_ResizeCleared: 31 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b1cc80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b1cc93;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1cc93u); CallRet r = e.call(0xb1c6c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1cc93u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderCommandPointers_Reserve
L_b1cc93:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b1ccb6;
    ebx = ebx;
L_b1cca0:;
    ecx = e.r32(esi);
    ecx = ecx + eax * 4;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1ccaf;
    e.w32(ecx, 0x0u);
L_b1ccaf:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b1cca0; }
L_b1ccb6:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b1ccc8;
    eax = (u32)(eax | 0xffffffffu);
    edi = edi;
L_b1ccc0:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + eax));
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b1ccc0; }
L_b1ccc8:;
    e.w32(esi + 0x4u, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1c4b0 BSP_RenderCommandQueue_ResetModeAndCycleFrame: 18 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1c4b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x20u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1c4c9;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x11cu);
    { e.retslot(esp - 4, 0xb1c4c9u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1c4c9u, 0); eax = r.eax; edx = r.edx; }   // 
L_b1c4c9:;
    e.w32(esi + 0x20u, 0x0u);
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { e.retslot(esp - 4, 0xb1c4ddu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1c4ddu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x14u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0xae9bd0 BSP_TerrainQuadtree_WalkLeafTile: 63 lenh exe, ret 0x14
template <int PC, class E> CallRet l_ae9bd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x48u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xae9bdfu); CallRet r = e.call(0xadac30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9bdfu, 0); edx = r.edx; eax = r.eax; }   // 
    edi = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_ae9c0f;
    ecx = e.r32(esi + 0x48u);
    { e.retslot(esp - 4, 0xae9befu); CallRet r = e.call(0xadac40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9befu, 0); edx = r.edx; eax = r.eax; }   // 
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_ae9c0f;
    eax = e.r32(esi + 0x48u);
    edx = e.r32(eax + 0x38u);
    eax = (u32)(eax + 0x38u);
    edx = edx * ecx;
    eax = e.r32(eax + 0x8u);
    edx = (u32)(edx + edi);
    esi = e.r32(eax + edx * 4);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae9c19;
L_ae9c0f:;
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_ae9c19:;
    edi = e.sr32(esp + 0x20u);
    s0 = ld(e.rf(edi));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x28u);
    s0 = xsub<PC>(s0, ld(e.rf(ebx)));
    ecx = esp + 0xcu;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x4u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0xae9c47u); CallRet r = e.call(0x4193e0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xae9c47u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_LengthSquared
    s1 = e.r64f(0xd7a2b8u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ae9c5e;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_ae9c5e:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9c6cu); CallRet r = e.call(0xadf1b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9c6cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // tile_walk_00adf1b0
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb18ac0 BSP_Material_RegisterFloat4ArrayParameter: 10 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b18ac0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = eax * 4;
    eax = e.sr32(esp + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb18addu); CallRet r = e.call(0xb17e10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb18addu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Material_RegisterParameter
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb18aa0 BSP_Material_RegisterFloat4Parameter: 8 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b18aa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x8u);
    edx = e.sr32(esp + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb18ab3u); CallRet r = e.call(0xb17e10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb18ab3u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Material_RegisterParameter
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb194b0 BSP_Material_DeletingDestructor: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b194b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb194b8u); CallRet r = e.call(0xb192f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb194b8u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b194ca;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf8d3acu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb194cau); CallRet r = e.call(0xb17a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb194cau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeMaterialPool_ReturnSlot
L_b194ca:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1bfc0 BSP_RenderBatchPool_AllocateSlot: 10 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1bfc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1bfcdu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb1bfcdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(esi);
    ecx = eax + eax * 4;
    eax = edx + ecx * 8 - 0x28u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1d570 BSP_RenderCommandContext_DeletingDestructor: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b1d570(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb1d578u); CallRet r = e.call(0xb1d120u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d578u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandContext_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d588;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1d585u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1d585u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b1d588:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1d0b0 BSP_RenderBatchSingleton_Destruct: 9 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1d0b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = esi + 0x4u;
    e.w32(esi, 0xd5e5d8u);
    { e.retslot(esp - 4, 0xb1d0c1u); CallRet r = e.call(0x41cc80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1d0c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_CriticalSection_DestroyOwned
    e.w32(0xf8d43cu, 0x0u);
    e.w32(esi, 0xce3818u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb0ffb0 BSP_RenderBatchPreparationJob_GetSingleton: 54 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b0ffb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbbc48u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xf8d444u);
    esp = (u32)(esp - 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1006f;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xb0ffdbu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb0ffdbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_b0fff9;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb0fff5u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb0fff5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_b0fff9:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0xf8d444u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1005a;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10011u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10011u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b10033;
    e.w32(eax + 0x4u, 0xd5e154u);
    e.w32(eax, 0xd5e160u);
    e.w32(eax + 0x4u, 0xd5e15cu);
    e.w32(0xf8d444u, eax);
    goto L_b1003d;
L_b10033:;
    e.w32(0xf8d444u, 0x0u);
L_b1003d:;
    eax = e.r32(0xf8d444u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1004b;
    eax = (u32)(eax + 0x4u);
    goto L_b1004d;
L_b1004b:;
    eax = 0u;
L_b1004d:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10053u); CallRet r = e.call(0x415350u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10053u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1005au); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1005au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_b1005a:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b10069;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10069u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb10069u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b10069:;
    eax = e.r32(0xf8d444u);
    esi = e.sr32(esp); esp += 4;
L_b1006f:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaea2b0 BSP_TerrainQuadtree_RayWalk: 174 lenh exe, ret 0xc
template <int PC, class E> CallRet l_aea2b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x58u);
    eax = e.sr32(esp + 0x60u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x60u);
    s0 = ld(e.rf(esi));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xcu, st32(s0));
    edi = ecx;
    s0 = ld(e.rf(eax));
    ecx = esp + 0x1cu;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.sw32(esp + 0x5cu, 0x0u);
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0x24u, st32(s0));
    { e.retslot(esp - 4, 0xaea30cu); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xaea30cu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    e.swf(esp + 0x58u, st32(s0));
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x64u));
    x3 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x1cu, st32(s0));
    e.sw32(esp + 0x28u, x0.u[0]);
    s0 = ld(e.rf(esi + 0x4u));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x58u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xdiv<PC>(s1, s0);
    x2 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    { float A = fbits(x3.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x14u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x24u)), s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x48u, st32(s0));
    if ((cf||zf)) goto L_aea3d9;
    s0 = ld(e.rf(edi + 0x10u));
    x1 = x0;
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x4u)));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x2.u[0]));
    e.sw32(esp + 0x40u, x1.u[0]);
    e.sw32(esp + 0x5cu, 0x4u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x28u, st32(s0));
    goto L_aea3df;
L_aea3d9:;
    x1 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
L_aea3df:;
    x2 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x3.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea407;
    s0 = ld(e.rf(edi + 0x18u));
    e.sw32(esp + 0x5cu, (u32)(e.sr32(esp + 0x5cu) | 0x2u));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xcu)));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x2.u[0]));
    e.sw32(esp + 0x48u, x0.u[0]);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x30u, st32(s0));
L_aea407:;
    x0 = X{{e.r32(0xd7a23cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea41a;
    e.sw32(esp + 0x40u, x0.u[0]);
L_aea41a:;
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x48u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea427;
    e.sw32(esp + 0x48u, x0.u[0]);
L_aea427:;
    s0 = ld(e.rf(edi + 0x4u));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x40u));
    s3 = s2;
    s0 = xdiv<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x64u, st32(s2));
    s1 = xsub<PC>(ld(e.rf(edi + 0x10u)), s1);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0xcu));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x48u));
    s3 = s2;
    s0 = xdiv<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x68u, st32(s2));
    s1 = xsub<PC>(ld(e.rf(edi + 0x18u)), s1);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s1 = ld(e.srf(esp + 0x64u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea47f;
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    goto L_aea485;
L_aea47f:;
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
L_aea485:;
    s2 = ld(e.srf(esp + 0xcu));
    e.sw32(esp + 0x64u, x0.u[0]);
    s3 = ld(e.srf(esp + 0x8u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea49f;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    goto L_aea4a5;
L_aea49f:;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
L_aea4a5:;
    s4 = ld(e.srf(esp + 0x64u));
    e.sw32(esp + 0x68u, x0.u[0]);
    s5 = ld(e.srf(esp + 0x68u));
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aea511;
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s3));
    ecx = edi;
    e.swf(esp + 0x8u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xaea4dbu); CallRet r = e.call(0xae9d80u, ecx, A, 6, RET_EAX, edx); e.popchk(0xaea4dbu, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_TerrainQuadtree_WalkNode
    ecx = e.sr32(esp + 0x6cu);
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.w32(ecx, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.w32(ecx + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.w32(ecx + 0x8u, x0.u[0]);
    ecx = 0u;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)ecx);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_aea511:;
    s1 = s3;
    edi = e.sr32(esp); esp += 4;
    s0 = s2;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    s0 = s1;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb13f80 BSP_RenderStats_UnguardedPartition: 237 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b13f80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = edx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x14u, ecx);
    ecx = edi;
    ecx = (u32)(ecx - ebx);
    eax = 0x1b4e81b5u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 5); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    edx = (u32)((i32)eax >> 31);
    eax = (u32)(eax - edx);
    esi = eax;
    { u32 A = esi; u32 R = (u32)((i32)A >> 1); esi = R; }
    esi = esi * 0x12cu;
    eax = edi - 0x12cu;
    esi = (u32)(esi + ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = ebx;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb13fc9u); CallRet r = e.call(0xb13bf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb13fc9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderStats_Median
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ebp = esi + 0x12cu;
    if (!cf) goto L_b14053;
    edi = esi + 0x128u;
    ecx = ecx;
L_b13fe0:;
    { u32 A = e.r32(edi - 0x130u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b13ff2;
    eax = e.r32(edi - 0x4u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b1400a;
L_b13ff2:;
    { u32 A = e.r32(edi - 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14014;
    ecx = e.r32(edi);
    edx = e.r32(edi - 0x12cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14007u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14007u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b1400a:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b1404f;
    { u32 A = e.r32(edi - 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b14020;
L_b14014:;
    eax = e.r32(edi - 0x130u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b1403b;
L_b14020:;
    { u32 A = e.r32(edi - 0x130u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1403f;
    eax = e.r32(edi - 0x12cu);
    ecx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14038u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14038u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b1403b:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b1404f;
L_b1403f:;
    esi = (u32)(esi - 0x12cu);
    edi = (u32)(edi - 0x12cu);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b13fe0; }
L_b1404f:;
    edi = e.sr32(esp + 0x1cu);
L_b14053:;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b140d1;
L_b14057:;
    { u32 A = e.r32(ebp + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1406c;
    eax = e.r32(esi + 0x124u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b1408b;
L_b1406c:;
    { u32 A = e.r32(esi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14098;
    edx = e.r32(esi + 0x128u);
    eax = e.r32(ebp + 0x128u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14088u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14088u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b1408b:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b140d1;
    { u32 A = e.r32(esi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b140a4;
L_b14098:;
    eax = e.r32(ebp + 0x124u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b140c3;
L_b140a4:;
    { u32 A = e.r32(ebp + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b140c7;
    ecx = e.r32(ebp + 0x128u);
    edx = e.r32(esi + 0x128u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb140c0u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb140c0u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b140c3:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b140d1;
L_b140c7:;
    ebp = (u32)(ebp + 0x12cu);
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b14057; }
L_b140d1:;
    edi = ebp;
    ebx = esi;
L_b140d5:;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b1416f;
L_b140e0:;
    { u32 A = e.r32(esi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b140f5;
    eax = e.r32(edi + 0x124u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b14114;
L_b140f5:;
    { u32 A = e.r32(edi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14121;
    eax = e.r32(edi + 0x128u);
    ecx = e.r32(esi + 0x128u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14111u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14111u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b14114:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b1415f;
    { u32 A = e.r32(edi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1412d;
L_b14121:;
    eax = e.r32(esi + 0x124u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b1414c;
L_b1412d:;
    { u32 A = e.r32(esi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14150;
    edx = e.r32(esi + 0x128u);
    eax = e.r32(edi + 0x128u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14149u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14149u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b1414c:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b1416f;
L_b14150:;
    ecx = ebp;
    edx = edi;
    ebp = (u32)(ebp + 0x12cu);
    { e.retslot(esp - 4, 0xb1415fu); CallRet r = e.call(0xb13350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1415fu, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecord_Swap
L_b1415f:;
    edi = (u32)(edi + 0x12cu);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b140e0; }
L_b1416f:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b14204;
L_b14180:;
    { u32 A = e.r32(ebx - 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b14192;
    eax = e.r32(esi + 0x124u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b141ae;
L_b14192:;
    { u32 A = e.r32(esi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b141bb;
    ecx = e.r32(esi + 0x128u);
    edx = e.r32(ebx - 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb141abu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb141abu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b141ae:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b141f4;
    { u32 A = e.r32(esi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b141c4;
L_b141bb:;
    eax = e.r32(ebx - 0x8u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b141dd;
L_b141c4:;
    { u32 A = e.r32(ebx - 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b141e1;
    eax = e.r32(ebx - 0x4u);
    ecx = e.r32(esi + 0x128u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb141dau); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb141dau, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b141dd:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_b14200;
L_b141e1:;
    esi = (u32)(esi - 0x12cu);
    edx = ebx - 0x12cu;
    ecx = esi;
    { e.retslot(esp - 4, 0xb141f4u); CallRet r = e.call(0xb13350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb141f4u, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecord_Swap
L_b141f4:;
    ebx = (u32)(ebx - 0x12cu);
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b14180; }
L_b14200:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
L_b14204:;
    if (!zf) goto L_b14239;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14280;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14219;
    edx = ebp;
    ecx = esi;
    { e.retslot(esp - 4, 0xb14219u); CallRet r = e.call(0xb13350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14219u, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecord_Swap
L_b14219:;
    edx = edi;
    ecx = esi;
    ebp = (u32)(ebp + 0x12cu);
    esi = (u32)(esi + 0x12cu);
    edi = (u32)(edi + 0x12cu);
    { e.retslot(esp - 4, 0xb14234u); CallRet r = e.call(0xb13350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14234u, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecord_Swap
    e.tick(); goto L_b140d5;
L_b14239:;
    ebx = (u32)(ebx - 0x12cu);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b1426c;
    esi = (u32)(esi - 0x12cu);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14258;
    edx = esi;
    ecx = ebx;
    { e.retslot(esp - 4, 0xb14258u); CallRet r = e.call(0xb13350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14258u, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecord_Swap
L_b14258:;
    ebp = (u32)(ebp - 0x12cu);
    edx = ebp;
    ecx = esi;
    { e.retslot(esp - 4, 0xb14267u); CallRet r = e.call(0xb13350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14267u, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecord_Swap
    e.tick(); goto L_b140d5;
L_b1426c:;
    edx = ebx;
    ecx = edi;
    { e.retslot(esp - 4, 0xb14275u); CallRet r = e.call(0xb13350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14275u, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecord_Swap
    edi = (u32)(edi + 0x12cu);
    e.tick(); goto L_b140d5;
L_b14280:;
    eax = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    e.w32(eax, esi);
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x4u, ebp);
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xae37f0 BSP_FoliageQuadNode_DebugDraw: 653 lenh exe, ret 0x4
template <int PC, class E> CallRet l_ae37f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x34u);
    eax = e.r32(ebp);
    edx = e.r32(eax + 0x40u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xffu);
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x12u, (u8)ebx);
    e.sw8(esp + 0x11u, (u8)ebx);
    e.sw8(esp + 0x10u, (u8)ebx);
    e.sw8(esp + 0x13u, (u8)ebx);
    { e.retslot(esp - 4, 0xae3819u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae3819u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = eax;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae3828;
    ecx = edi;
    { e.retslot(esp - 4, 0xae3828u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae3828u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ae3828:;
    { u32 A = e.r32(esi + 0x24u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(edi + 0x120u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    if (!zf) goto L_ae39d9;
    eax = e.r32(esi + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae3866;
    ecx = e.r32(esi + 0x18u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_ae39d9;
L_ae3866:;
    s0 = ld(e.rf(esi + 0x8u));
    edi = e.sr32(esp + 0x10u);
    s1 = ld(e.srf(esp + 0x14u));
    ecx = e.r32(0xf8d394u);
    s2 = s1;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, s2);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x2cu, st32(s1));
    e.sw32(esp + 0x30u, x0.u[0]);
    s1 = ld(e.rf(esi + 0x4u));
    e.sw32(esp + 0x3cu, x0.u[0]);
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x28u)));
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x38u, st32(s1));
    s2 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    e.swf(esp + 0x44u, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae38c4u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae38c4u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x40u, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x44u));
    edx = esp + 0x34u;
    e.swf(esp + 0x34u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = ld(e.srf(esp + 0x28u));
    e.sw32(esp + 0x3cu, x0.u[0]);
    s2 = s1;
    e.sw32(esp + 0x30u, x0.u[0]);
    s2 = xadd<PC>(s2, ld(e.rf(esi + 0xcu)));
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae391cu); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae391cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi));
    s1 = ld(e.srf(esp + 0x14u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s2 = s1;
    ecx = e.r32(0xf8d394u);
    s0 = xadd<PC>(s0, s2);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    eax = esp + 0x30u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x34u, st32(s1));
    e.sw32(esp + 0x38u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x24u));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0xcu)));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    e.swf(esp + 0x40u, st32(s1));
    s2 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    e.swf(esp + 0x34u, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3979u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3979u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x40u, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x44u));
    edx = esp + 0x34u;
    e.swf(esp + 0x34u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = ld(e.rf(esi + 0x4u));
    e.sw32(esp + 0x3cu, x0.u[0]);
    s2 = ld(e.srf(esp + 0x28u));
    e.sw32(esp + 0x30u, x0.u[0]);
    s3 = s2;
    edx = esp + 0x2cu;
    s1 = xadd<PC>(s1, s3);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x44u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae39d4u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae39d4u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    goto L_ae3ee6;
L_ae39d9:;
    { u8 A = e.r8(esi + 0x28u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3fu, (u8)ebx);
    if (zf) goto L_ae39f3;
    e.sw8(esp + 0x3eu, (u8)ebx);
    e.sw8(esp + 0x3du, 0x0u);
    e.sw8(esp + 0x3cu, 0x0u);
    goto L_ae3a00;
L_ae39f3:;
    e.sw8(esp + 0x3eu, 0x0u);
    e.sw8(esp + 0x3du, (u8)ebx);
    e.sw8(esp + 0x3cu, (u8)ebx);
L_ae3a00:;
    s0 = ld(e.rf(esi));
    edi = e.sr32(esp + 0x3cu);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    eax = esp + 0x34u;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    eax = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x44u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s2 = 0.0;
    s1 = xadd<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x40u, st32(s2));
    s2 = ld(e.rf(esi + 0x4u));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x44u, st32(s2));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x40u)));
    e.swf(esp + 0x34u, st32(s1));
    e.swf(esp + 0x38u, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3a63u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3a63u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    edx = esp + 0x34u;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    edx = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s2 = 0.0;
    s1 = xadd<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x40u, st32(s2));
    s2 = ld(e.srf(esp + 0x2cu));
    s2 = xadd<PC>(s2, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x44u, st32(s2));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x40u)));
    e.swf(esp + 0x34u, st32(s1));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3ac2u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3ac2u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x2cu, st32(s0));
    s1 = ld(e.rf(esi + 0x44u));
    s2 = 0.0;
    s1 = xadd<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.rf(esi + 0x4u));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x34u, st32(s2));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s2));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x40u)));
    e.swf(esp + 0x24u, st32(s1));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x2cu, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3b22u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3b22u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    edx = esp + 0x34u;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    edx = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s2 = 0.0;
    s1 = xadd<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x40u, st32(s2));
    s2 = ld(e.srf(esp + 0x2cu));
    s2 = xadd<PC>(s2, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x44u, st32(s2));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x40u)));
    e.swf(esp + 0x34u, st32(s1));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3b82u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3b82u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x14u));
    ecx = e.r32(0xf8d394u);
    s2 = s1;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, s2);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s1));
    eax = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x44u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x40u, st32(s1));
    s2 = ld(e.rf(esi + 0x4u));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x44u, st32(s2));
    s3 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x34u, st32(s1));
    e.swf(esp + 0x38u, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3be9u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3be9u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x2cu, st32(s0));
    s1 = ld(e.rf(esi + 0x44u));
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x34u, st32(s1));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s2 = ld(e.srf(esp + 0x24u));
    edx = esp + 0x34u;
    s3 = s2;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s3 = xadd<PC>(s3, ld(e.rf(esi + 0xcu)));
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s3));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x34u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3c4bu); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3c4bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi));
    s1 = ld(e.srf(esp + 0x14u));
    ecx = e.r32(0xf8d394u);
    s2 = s1;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, s2);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s1));
    eax = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x44u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x40u, st32(s1));
    s2 = ld(e.srf(esp + 0x2cu));
    s2 = xadd<PC>(s2, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x44u, st32(s2));
    s3 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x34u, st32(s1));
    e.swf(esp + 0x38u, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3cb2u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3cb2u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    edx = esp + 0x34u;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    edx = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x40u, st32(s1));
    s2 = ld(e.rf(esi + 0x4u));
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = s3;
    s2 = xadd<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x44u, st32(s3));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x34u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3d17u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3d17u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x14u));
    ecx = e.r32(0xf8d394u);
    s2 = s1;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, s2);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s1));
    eax = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x40u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x40u, st32(s1));
    s2 = ld(e.rf(esi + 0x4u));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x44u, st32(s2));
    s3 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x34u, st32(s1));
    e.swf(esp + 0x38u, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3d7eu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3d7eu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    edx = esp + 0x34u;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    edx = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x40u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x40u, st32(s1));
    s2 = ld(e.srf(esp + 0x2cu));
    s3 = s2;
    s3 = xadd<PC>(s3, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x44u, st32(s3));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x34u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3de0u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3de0u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi));
    s1 = ld(e.srf(esp + 0x14u));
    ecx = e.r32(0xf8d394u);
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x30u, st32(s1));
    s2 = ld(e.srf(esp + 0x1cu));
    s2 = xadd<PC>(s2, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x34u, st32(s2));
    s3 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, s3);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s2; s2 = s0; s0 = T; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    e.swf(esp + 0x28u, st32(s2));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    e.swf(esp + 0x30u, st32(s1));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3e47u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3e47u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = e.r32(0xf8d394u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    edx = esp + 0x34u;
    s0 = ld(e.srf(esp + 0x44u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x38u, st32(s0));
    edx = esp + 0x2cu;
    s1 = ld(e.rf(esi + 0x40u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = xadd<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x40u, st32(s1));
    s2 = ld(e.rf(esi + 0x4u));
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = s3;
    s2 = xadd<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x44u, st32(s3));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x34u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae3eacu); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae3eacu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    { u32 A = e.r32(esi + 0x24u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae3ee6;
    ecx = e.r32(esi + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae3ebf;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae3ebfu); CallRet r = e.call(0xae37f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae3ebfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FoliageQuadNode_DebugDraw
L_ae3ebf:;
    ecx = e.r32(esi + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae3ecc;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae3eccu); CallRet r = e.call(0xae37f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae3eccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FoliageQuadNode_DebugDraw
L_ae3ecc:;
    ecx = e.r32(esi + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae3ed9;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae3ed9u); CallRet r = e.call(0xae37f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae3ed9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FoliageQuadNode_DebugDraw
L_ae3ed9:;
    ecx = e.r32(esi + 0x38u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae3ee6;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae3ee6u); CallRet r = e.call(0xae37f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae3ee6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FoliageQuadNode_DebugDraw
L_ae3ee6:;
    ecx = e.r32(esi + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae402b;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_ae402b;
    e.sw8(esp + 0x3eu, (u8)ebx);
    e.sw8(esp + 0x3du, 0x0u);
    e.sw8(esp + 0x3cu, 0x0u);
    e.sw8(esp + 0x3fu, (u8)ebx);
    ebx = e.sr32(esp + 0x3cu);
    edi = 0u;
L_ae3f20:;
    ecx = e.r32(esi + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae402b;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_ae402b;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(0xf8d394u);
    if (zf) goto L_ae3f51;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ae3f56;
L_ae3f51:;
    { e.retslot(esp - 4, 0xae3f56u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae3f56u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ae3f56:;
    ecx = e.r32(esi + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(ecx + edi * 4);
    x0 = X{{e.r32(edx + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3cu, x0.u[0]);
    if (zf) goto L_ae3f77;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ae3f7c;
L_ae3f77:;
    { e.retslot(esp - 4, 0xae3f7cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae3f7cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ae3f7c:;
    eax = e.r32(esi + 0x14u);
    ecx = e.r32(eax + edi * 4);
    s0 = ld(e.rf(ecx));
    x0 = X{{e.r32(0xce3930u), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    ecx = eax;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x34u, st32(s0));
    if (zf) goto L_ae3fb8;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ae3fbd;
L_ae3fb8:;
    { e.retslot(esp - 4, 0xae3fbdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae3fbdu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ae3fbd:;
    edx = e.r32(esi + 0x14u);
    eax = e.r32(edx + edi * 4);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    ecx = edx;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, x0.u[0]);
    if (zf) goto L_ae3fe0;
    eax = e.r32(esi + 0x18u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ae3fe5;
L_ae3fe0:;
    { e.retslot(esp - 4, 0xae3fe5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae3fe5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ae3fe5:;
    ecx = e.r32(esi + 0x14u);
    edx = e.r32(ecx + edi * 4);
    s0 = ld(e.rf(edx));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.swf(esp + 0x28u, st32(s0));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(ebp);
    eax = e.r32(eax + 0xb4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xae4023u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xae4023u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_ae3f20;
L_ae402b:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xae84e0 BSP_FoliageSystem_ParseTypeTable: 1419 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ae84e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba538u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x634u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0xdcu, esi);
    if ((cf||zf)) goto L_ae851c;
    { e.retslot(esp - 4, 0xae851cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae851cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ae851c:;
    ebx = e.r32(esi + 0x4u);
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ae8529;
    { e.retslot(esp - 4, 0xae8529u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8529u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ae8529:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xae853cu); CallRet r = e.call(0xae7eb0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xae853cu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    esi = 0u;
    e.sw32(esp + 0x58u, esi);
    e.sw32(esp + 0x5cu, esi);
    e.sw32(esp + 0x64cu, esi);
    e.sw32(esp + 0x60u, esi);
    e.sw32(esp + 0x64u, esi);
    e.sw32(esp + 0x94u, esi);
    e.sw32(esp + 0x98u, esi);
    e.sw32(esp + 0x24u, esi);
    e.sw32(esp + 0x28u, esi);
    e.sw32(esp + 0x1cu, esi);
    e.sw32(esp + 0x20u, esi);
    e.sw32(esp + 0x84u, esi);
    e.sw32(esp + 0x88u, esi);
    e.sw32(esp + 0x8cu, esi);
    e.sw32(esp + 0x90u, esi);
    e.sw32(esp + 0x9cu, esi);
    e.sw32(esp + 0xa0u, esi);
    e.sw8(esp + 0x17u, 0x0u);
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    ecx = esp + 0x178u;
    e.sw8(esp + 0x64cu, 0x8u);
    { e.retslot(esp - 4, 0xae85beu); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae85beu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x17cu;
    e.sw8(esp + 0x650u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae85d4u); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae85d4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x21u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae85e9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae85e9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8607;
    ecx = e.sr32(esp + 0x2cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d634u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8604u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8604u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8607:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x180u;
    e.sw8(esp + 0x654u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8621u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8621u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x9u);
    if (zf) goto L_ae8648;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8641u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8641u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8648u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8648u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8648:;
    eax = esp + 0x104u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x17cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae865cu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae865cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xd5d628u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x654u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8678u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8678u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x104u;
    e.sw8(esp + 0x64cu, 0xdu);
    { e.retslot(esp - 4, 0xae868cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae868cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw32(esp + 0x3cu, esi);
    e.sw32(esp + 0x40u, esi);
    e.sw32(esp + 0x48u, esi);
    e.sw32(esp + 0x4cu, esi);
    e.sw32(esp + 0x50u, esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf0u;
    e.sw8(esp + 0x654u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae86bbu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae86bbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x10u);
    { e.retslot(esp - 4, 0xae86cau); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae86cau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x68u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x64cu, 0xfu);
    { e.retslot(esp - 4, 0xae86e0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae86e0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae95ff;
    e.sw32(esp + 0xa4u, 0x1u);
L_ae86f3:;
    eax = e.sr32(esp + 0xa4u);
    ebx = e.sr32(esp + 0x64u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8713u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8713u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xce49b8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    e.sw8(esp + 0x654u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8731u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8731u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x12u);
    { e.retslot(esp - 4, 0xae8740u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8740u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    edi = 0u;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae875f;
    edx = eax + 0x1u;
    goto L_ae8750;
L_ae8750:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_ae8750; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_ae8761;
L_ae875f:;
    esi = 0u;
L_ae8761:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae87d5;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae8792;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8788;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8781u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8781u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8788u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8788u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8788:;
    e.sw32(esp + 0x40u, edi);
    e.sw32(esp + 0x3cu, edi);
    goto L_ae87e8;
L_ae8792:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xae879au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae879au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae87a4u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae87a4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae87c5;
    ecx = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae87beu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae87beu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae87c5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae87c5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae87c5:;
    e.sw32(esp + 0x3cu, esi);
    e.sw32(esp + 0x40u, edi);
    e.w8(edi + esi, 0x0u);
    eax = e.sr32(esp + 0x3cu);
L_ae87d5:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae87e8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae87e5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae87e5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae87e8:;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae87f9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae87f9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x4cu);
    ecx = e.sr32(esp + 0x48u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = eax;
    if ((cf||zf)) goto L_ae8814;
    { e.retslot(esp - 4, 0xae880cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae880cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x4cu);
    ecx = e.sr32(esp + 0x48u);
L_ae8814:;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = ecx;
    if ((cf||zf)) goto L_ae881f;
    { e.retslot(esp - 4, 0xae881fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae881fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ae881f:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xae8838u); CallRet r = e.call(0xae6fb0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xae8838u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    e.sw32(esp + 0x18u, 0x1u);
L_ae8840:;
    edi = e.sr32(esp + 0x60u);
    { u32 A = edi, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x5cu);
    if (zf) goto L_ae8889;
    { e.retslot(esp - 4, 0xae8852u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8852u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae885du); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae885du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae8876;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae886fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae886fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8876u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8876u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8876:;
    ebx = esi;
    edi = 0x5u;
    e.sw32(esp + 0x64u, ebx);
    e.sw32(esp + 0x60u, edi);
    e.w8(esi + 0x5u, 0x0u);
L_ae8889:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae889c;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d620u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8899u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8899u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae889c:;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae88aau); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae88aau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    edi = e.sr32(esp + 0x94u);
    { u32 A = edi, B = (u32)(0x9u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8901;
    { e.retslot(esp - 4, 0xae88bbu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae88bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae88c6u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae88c6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae88e6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae88dfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae88dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae88e6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae88e6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae88e6:;
    eax = esi;
    edi = 0x9u;
    e.sw32(esp + 0x98u, eax);
    e.sw32(esp + 0x94u, edi);
    e.w8(esi + 0x9u, 0x0u);
    goto L_ae8908;
L_ae8901:;
    eax = e.sr32(esp + 0x98u);
L_ae8908:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae891b;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d614u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8918u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8918u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae891b:;
    edx = e.sr32(esp + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae892cu); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae892cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    edi = e.sr32(esp + 0x58u);
    { u32 A = edi, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8971;
    { e.retslot(esp - 4, 0xae893au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae893au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8945u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8945u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae895e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8957u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8957u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae895eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae895eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae895e:;
    ebp = esi;
    edi = 0x7u;
    e.sw32(esp + 0x5cu, ebp);
    e.sw32(esp + 0x58u, edi);
    e.w8(esi + 0x7u, 0x0u);
L_ae8971:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8984;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d60cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8981u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8981u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8984:;
    eax = e.sr32(esp + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae8992u); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae8992u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    edi = e.sr32(esp + 0x24u);
    { u32 A = edi, B = (u32)(0x9u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae89dd;
    { e.retslot(esp - 4, 0xae89a0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae89a0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae89abu); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae89abu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae89c8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae89c1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae89c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae89c8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae89c8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae89c8:;
    eax = esi;
    edi = 0x9u;
    e.sw32(esp + 0x28u, eax);
    e.sw32(esp + 0x24u, edi);
    e.w8(esi + 0x9u, 0x0u);
    goto L_ae89e1;
L_ae89dd:;
    eax = e.sr32(esp + 0x28u);
L_ae89e1:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae89f4;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d600u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae89f1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae89f1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae89f4:;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae8a02u); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae8a02u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(0xbu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8a4d;
    { e.retslot(esp - 4, 0xae8a10u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8a10u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8a1bu); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8a1bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae8a38;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8a31u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8a31u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8a38u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8a38u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8a38:;
    eax = esi;
    edi = 0xbu;
    e.sw32(esp + 0x20u, eax);
    e.sw32(esp + 0x1cu, edi);
    e.w8(esi + 0xbu, 0x0u);
    goto L_ae8a51;
L_ae8a4d:;
    eax = e.sr32(esp + 0x20u);
L_ae8a51:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8a64;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d5f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8a61u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8a61u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8a64:;
    edx = e.sr32(esp + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae8a72u); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae8a72u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    edi = e.sr32(esp + 0x84u);
    { u32 A = edi, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8ac9;
    { e.retslot(esp - 4, 0xae8a83u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8a83u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8a8eu); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8a8eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae8aae;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8aa7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8aa7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8aaeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8aaeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8aae:;
    eax = esi;
    edi = 0x5u;
    e.sw32(esp + 0x88u, eax);
    e.sw32(esp + 0x84u, edi);
    e.w8(esi + 0x5u, 0x0u);
    goto L_ae8ad0;
L_ae8ac9:;
    eax = e.sr32(esp + 0x88u);
L_ae8ad0:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8ae3;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d5ecu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8ae0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8ae0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8ae3:;
    eax = e.sr32(esp + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae8af4u); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae8af4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    edi = e.sr32(esp + 0x8cu);
    { u32 A = edi, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8b4b;
    { e.retslot(esp - 4, 0xae8b05u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8b05u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8b10u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8b10u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0x90u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae8b30;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8b29u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8b29u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8b30u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8b30u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8b30:;
    eax = esi;
    edi = 0x6u;
    e.sw32(esp + 0x90u, eax);
    e.sw32(esp + 0x8cu, edi);
    e.w8(esi + 0x6u, 0x0u);
    goto L_ae8b52;
L_ae8b4b:;
    eax = e.sr32(esp + 0x90u);
L_ae8b52:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8b65;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d5e4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8b62u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8b62u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8b65:;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae8b76u); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae8b76u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    edi = e.sr32(esp + 0x9cu);
    { u32 A = edi, B = (u32)(0x9u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8bcd;
    { e.retslot(esp - 4, 0xae8b87u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8b87u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8b92u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8b92u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0xa0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = eax;
    if (zf) goto L_ae8bb2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8babu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8babu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8bb2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8bb2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8bb2:;
    eax = esi;
    edi = 0x9u;
    e.sw32(esp + 0xa0u, eax);
    e.sw32(esp + 0x9cu, edi);
    e.w8(esi + 0x9u, 0x0u);
    goto L_ae8bd4;
L_ae8bcd:;
    eax = e.sr32(esp + 0xa0u);
L_ae8bd4:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8be7;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d5d8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8be4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8be4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8be7:;
    edx = e.sr32(esp + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae8bf8u); CallRet r = e.call(0x4caca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae8bf8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AppendInt
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae8c05;
    eax = 0xf8c268u;
L_ae8c05:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8c17u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8c17u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x13u);
    { e.retslot(esp - 4, 0xae8c26u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8c26u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    ecx = esp + 0x68u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae8c39u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8c39u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae9469;
    esi = e.sr32(esp + 0x64u);
    ebp = 0u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) goto L_ae8c52;
    eax = 0xf8c268u;
L_ae8c52:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8c64u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8c64u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x16u);
    { e.retslot(esp - 4, 0xae8c73u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8c73u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    ecx = esp + 0x68u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae8c86u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8c86u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae90b3;
    edi = e.sr32(esp + 0x28u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = edi;
    if (!zf) goto L_ae8c9d;
    eax = 0xf8c268u;
L_ae8c9d:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8cafu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8cafu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x17u);
    { e.retslot(esp - 4, 0xae8cbeu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8cbeu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    ecx = esp + 0x68u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae8cd1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8cd1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8e1f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    e.sw32(esp + 0x84u, ebp);
    e.sw32(esp + 0x88u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8cf7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8cf7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x80u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x7cu);
    if (zf) goto L_ae8d18;
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d5ccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8d15u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8d15u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8d18:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x18u);
    if (zf) goto L_ae8d5b;
    ecx = esi + eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    edi = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8d3cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8d3cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x40u);
    ebx = e.sr32(esp + 0x80u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + ebx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8d51u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8d51u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esi = e.sr32(esp + 0x88u);
    esp = (u32)(esp + 0xcu);
L_ae8d5b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    e.sw32(esp + 0xccu, edi);
    e.sw32(esp + 0xd0u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8d7bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8d7bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0xc8u);
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0xc4u);
    if (zf) goto L_ae8d9f;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d5a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8d9cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8d9cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8d9f:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x19u);
    if (zf) goto L_ae8dd8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + esi;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8dbdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8dbdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x80u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + ebx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8dceu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8dceu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esi = e.sr32(esp + 0x88u);
    esp = (u32)(esp + 0xcu);
L_ae8dd8:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x18u);
    if (zf) goto L_ae8df7;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8df0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8df0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8df7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8df7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8df7:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x11u);
    if (zf) goto L_ae91e5;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8e13u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8e13u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8e1au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8e1au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_ae91e5;
L_ae8e1f:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = edi;
    if (!zf) goto L_ae8e2a;
    eax = 0xf8c268u;
L_ae8e2a:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8e3cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8e3cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x1au);
    { e.retslot(esp - 4, 0xae8e4bu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8e4bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, eax);
    if (zf) goto L_ae8e65;
    edx = eax + 0x1u;
L_ae8e56:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_ae8e56; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_ae8e67;
L_ae8e65:;
    esi = 0u;
L_ae8e67:;
    ebp = e.sr32(esp + 0x24u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8ed1;
    ebx = 0u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae8e96;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8e8c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8e85u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8e85u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8e8cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8e8cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8e8c:;
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x24u, ebx);
    goto L_ae8ee4;
L_ae8e96:;
    ebx = esi + 0x1u;
    { e.retslot(esp - 4, 0xae8e9eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8e9eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8ea8u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8ea8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = eax;
    if (zf) goto L_ae8ec1;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8ebau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8ebau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8ec1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8ec1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8ec1:;
    edi = ebx;
    ebp = esi;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x24u, ebp);
    e.w8(esi + ebx, 0x0u);
L_ae8ed1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8ee4;
    eax = e.sr32(esp + 0x54u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8ee1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8ee1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8ee4:;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae8ef5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8ef5u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = e.sr32(esp + 0x20u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = ebx;
    if (!zf) goto L_ae8f04;
    eax = 0xf8c268u;
L_ae8f04:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8f16u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8f16u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x1bu);
    { e.retslot(esp - 4, 0xae8f25u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8f25u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, edi);
    if (zf) goto L_ae8f41;
    edx = eax + 0x1u;
L_ae8f32:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_ae8f32; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_ae8f43;
L_ae8f41:;
    esi = 0u;
L_ae8f43:;
    ebp = e.sr32(esp + 0x1cu);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8fb1;
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae8f72;
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8f68;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8f61u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8f61u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8f68u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8f68u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8f68:;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x1cu, edi);
    goto L_ae8fc0;
L_ae8f72:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xae8f7au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8f7au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8f84u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8f84u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_ae8f9d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8f96u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8f96u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8f9du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8f9du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae8f9d:;
    ebx = edi;
    ebp = esi;
    e.w8(esi + edi, 0x0u);
    edi = e.sr32(esp + 0x54u);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x1cu, ebp);
L_ae8fb1:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae8fc0;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae8fbdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae8fbdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae8fc0:;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae8fd1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae8fd1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x88u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae8fe1;
    eax = 0xf8c268u;
L_ae8fe1:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae8ff3u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae8ff3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x1cu);
    { e.retslot(esp - 4, 0xae9002u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xae9002u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0xd0u, st32(s0));
    ecx = esp + 0x68u;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae901au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae901au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x90u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae902a;
    eax = 0xf8c268u;
L_ae902a:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae903cu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae903cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x1du);
    { e.retslot(esp - 4, 0xae904bu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xae904bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0xd4u, st32(s0));
    ecx = esp + 0x68u;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae9063u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9063u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0xa0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae9073;
    eax = 0xf8c268u;
L_ae9073:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9085u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9085u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x1eu);
    { e.retslot(esp - 4, 0xae9094u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xae9094u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x54u, st32(s0));
    ecx = esp + 0x68u;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae90a9u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae90a9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw8(esp + 0x17u, 0x0u);
    goto L_ae91e5;
L_ae90b3:;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) goto L_ae90be;
    eax = 0xf8c268u;
L_ae90be:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae90d0u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae90d0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x1fu);
    { e.retslot(esp - 4, 0xae90dfu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae90dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae90f7;
    edx = eax + 0x1u;
L_ae90e8:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_ae90e8; }
    eax = (u32)(eax - edx);
    esi = eax;
    goto L_ae90f9;
L_ae90f7:;
    esi = 0u;
L_ae90f9:;
    ebx = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae9173;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae9132;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae9120;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9119u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9119u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9120u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9120u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae9120:;
    e.sw32(esp + 0x38u, 0x0u);
    e.sw32(esp + 0x34u, 0x0u);
    goto L_ae9186;
L_ae9132:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xae913au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae913au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9144u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9144u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    edi = eax;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae9161;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x1u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae915au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae915au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9161u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9161u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae9161:;
    eax = edi;
    ebx = esi;
    e.sw32(esp + 0x38u, eax);
    e.sw32(esp + 0x34u, ebx);
    e.w8(esi + edi, 0x0u);
    goto L_ae9177;
L_ae9173:;
    eax = e.sr32(esp + 0x38u);
L_ae9177:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ae9186;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9183u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9183u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae9186:;
    ecx = esp + 0x68u;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae9197u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9197u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0x98u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae91a7;
    eax = 0xf8c268u;
L_ae91a7:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae91b9u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae91b9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x20u);
    { e.retslot(esp - 4, 0xae91c8u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae91c8u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x68u;
    e.sw32(esp + 0xd8u, eax);
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae91e0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae91e0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    e.sw8(esp + 0x17u, 0x1u);
L_ae91e5:;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ae91f2;
    eax = 0xf8c268u;
L_ae91f2:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9204u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9204u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x21u);
    { e.retslot(esp - 4, 0xae9213u); CallRet r = e.call(0xb66290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9213u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetInteger
    ecx = esp + 0x68u;
    ebp = eax;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae9226u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9226u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    esp = (u32)(esp - 0x14u);
    { u8 A = e.sr8(esp + 0x2bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = esp;
    if (zf) goto L_ae933f;
    s0 = ld(e.rf(0xce3800u));
    e.sw32(esp + 0xf4u, esp);
    e.swf(esp + 0x10u, st32(s0));
    ebx = 0u;
    s0 = 1.0;
    ecx = esi;
    e.swf(esp + 0xcu, st32(s0));
    e.w32(esi, ebx);
    e.swf(esp + 0x8u, st32(s0));
    e.w32(esi + 0x4u, ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9262u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9262u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae927d;
    esi = e.r32(esi);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xae927au); CallRet r = e.call(0xbf7680u, ecx, A, 8, RET_EAX, edx); e.popchk(0xae927au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae927d:;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    e.sw32(esp + 0xe8u, esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x670u, 0x22u);
    e.w32(esi, ebx);
    e.w32(esi + 0x4u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae92a0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae92a0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae92bb;
    esi = e.r32(esi);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36)}; e.retslot(esp - 4, 0xae92b8u); CallRet r = e.call(0xbf7680u, ecx, A, 10, RET_EAX, edx); e.popchk(0xae92b8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae92bb:;
    edx = e.sr32(esp + 0xf4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    esi = esp;
    eax = esp + 0x5cu;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x674u, 0x23u);
    e.sw32(esp + 0x10cu, esp);
    e.w32(esi, ebx);
    e.w32(esi + 0x4u, ebx);
    if (zf) goto L_ae930a;
    edi = e.sr32(esp + 0x5cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae92f2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae92f2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae930a;
    eax = e.r32(esi);
    ecx = e.sr32(esp + 0x60u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40), e.sr32(esp + 44), e.sr32(esp + 48)}; e.retslot(esp - 4, 0xae9307u); CallRet r = e.call(0xbf7680u, ecx, A, 13, RET_EAX, edx); e.popchk(0xae9307u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae930a:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x148u;
    e.sw8(esp + 0x67cu, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40), e.sr32(esp + 44)}; e.retslot(esp - 4, 0xae9321u); CallRet r = e.call(0xae6590u, ecx, A, 12, RET_EAX, edx); e.popchk(0xae9321u, 12); eax = r.eax; edx = r.edx; esp += 48; }   // BSP_FoliageTypeRecord_Construct
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw8(esp + 0x650u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae9333u); CallRet r = e.call(0xae7910u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae9333u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x118u;
    goto L_ae944e;
L_ae933f:;
    s0 = ld(e.srf(esp + 0x68u));
    edi = 0u;
    e.swf(esp + 0x10u, st32(s0));
    eax = esp + 0x30u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0xe8u));
    e.swf(esp + 0xcu, st32(s0));
    e.sw32(esp + 0xf8u, esp);
    s0 = ld(e.srf(esp + 0xe4u));
    e.w32(esi, edi);
    e.swf(esp + 0x8u, st32(s0));
    e.w32(esi + 0x4u, edi);
    if (zf) goto L_ae9399;
    ebx = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9381u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9381u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae9399;
    eax = e.r32(esi);
    ecx = e.sr32(esp + 0x34u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xae9396u); CallRet r = e.call(0xbf7680u, ecx, A, 8, RET_EAX, edx); e.popchk(0xae9396u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae9399:;
    esp = (u32)(esp - 0x8u);
    esi = esp;
    eax = esp + 0x40u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x668u, 0x25u);
    e.sw32(esp + 0xe8u, esp);
    e.w32(esi, edi);
    e.w32(esi + 0x4u, edi);
    if (zf) goto L_ae93e0;
    ebx = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae93c8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae93c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae93e0;
    eax = e.r32(esi);
    ecx = e.sr32(esp + 0x44u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36)}; e.retslot(esp - 4, 0xae93ddu); CallRet r = e.call(0xbf7680u, ecx, A, 10, RET_EAX, edx); e.popchk(0xae93ddu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae93e0:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    esi = esp;
    e.sw32(esp + 0x108u, esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x67cu, 0x26u);
    e.w32(esi, edi);
    e.w32(esi + 0x4u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9404u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9404u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae941f;
    esi = e.r32(esi);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40), e.sr32(esp + 44), e.sr32(esp + 48)}; e.retslot(esp - 4, 0xae941cu); CallRet r = e.call(0xbf7680u, ecx, A, 13, RET_EAX, edx); e.popchk(0xae941cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae941f:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x178u;
    e.sw8(esp + 0x67cu, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40), e.sr32(esp + 44)}; e.retslot(esp - 4, 0xae9435u); CallRet r = e.call(0xae6590u, ecx, A, 12, RET_EAX, edx); e.popchk(0xae9435u, 12); eax = r.eax; edx = r.edx; esp += 48; }   // BSP_FoliageTypeRecord_Construct
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw8(esp + 0x650u, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae9447u); CallRet r = e.call(0xae7910u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae9447u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x148u;
L_ae944e:;
    e.sw8(esp + 0x64cu, 0x11u);
    { e.retslot(esp - 4, 0xae945bu); CallRet r = e.call(0xad77e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae945bu, 0); eax = r.eax; edx = r.edx; }   // BSP_FoliageTypeRecord_Destroy
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0x1u));
    ebx = e.sr32(esp + 0x64u);
    e.tick(); goto L_ae8840;
L_ae9469:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9480u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9480u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x30u);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x2cu);
    if (zf) goto L_ae949e;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d5ccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae949bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae949bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae949e:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x14u);
    if (zf) goto L_ae94d8;
    ecx = ebx + eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    esi = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae94bfu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae94bfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x40u);
    ebp = e.sr32(esp + 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + ebp);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae94d1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae94d1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x38u);
    esp = (u32)(esp + 0xcu);
L_ae94d8:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x12u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb0u;
    e.sw32(esp + 0xb0u, esi);
    e.sw32(esp + 0xb4u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae94f8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae94f8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0xacu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0xa8u);
    if (zf) goto L_ae951c;
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d58cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9519u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9519u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae951c:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x15u);
    if (zf) goto L_ae954c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + ebx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae9537u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae9537u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + ebp);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9545u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9545u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x38u);
    esp = (u32)(esp + 0xcu);
L_ae954c:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x14u);
    if (zf) goto L_ae956b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9564u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9564u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae956bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae956bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae956b:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x11u);
    if (zf) goto L_ae958a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9583u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9583u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae958au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae958au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae958a:;
    ecx = e.sr32(esp + 0xdcu);
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae959bu); CallRet r = e.call(0xae8430u, ecx, A, 1, RET_EAX, edx); e.popchk(0xae959bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0xb0u;
    e.sw8(esp + 0x64cu, 0xfu);
    { e.retslot(esp - 4, 0xae95afu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae95afu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.sr32(esp + 0xa4u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xa8u, eax);
    eax = esp + 0x6cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae95d2u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae95d2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x64cu, 0x10u);
    { e.retslot(esp - 4, 0xae95e1u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae95e1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x68u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x64cu, 0xfu);
    { e.retslot(esp - 4, 0xae95f7u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae95f7u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_ae86f3; }
L_ae95ff:;
    esi = e.sr32(esp + 0x48u);
    ebx = 0u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x28u);
    if (zf) goto L_ae963b;
    edi = e.sr32(esp + 0x4cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae9632;
L_ae9620:;
    ecx = esi;
    { e.retslot(esp - 4, 0xae9627u); CallRet r = e.call(0xad77e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9627u, 0); eax = r.eax; edx = r.edx; }   // BSP_FoliageTypeRecord_Destroy
    esi = (u32)(esi + 0x30u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_ae9620; }
    esi = e.sr32(esp + 0x48u);
L_ae9632:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xae9638u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xae9638u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_ae963b:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, ebx);
    e.sw32(esp + 0x50u, ebx);
    e.sw8(esp + 0x64cu, 0xdu);
    if (zf) goto L_ae966e;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9667u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9667u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae966eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae966eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae966e:;
    ecx = esp + 0xe8u;
    e.sw8(esp + 0x64cu, 0x9u);
    { e.retslot(esp - 4, 0xae9682u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9682u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x178u;
    e.sw8(esp + 0x64cu, 0x8u);
    { e.retslot(esp - 4, 0xae9696u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xae9696u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x7u);
    if (zf) goto L_ae96bd;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae96b6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae96b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae96bdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae96bdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae96bd:;
    ecx = e.sr32(esp + 0xa0u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x6u);
    if (zf) goto L_ae96ea;
    eax = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae96e3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae96e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae96eau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae96eau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae96ea:;
    ecx = e.sr32(esp + 0x90u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x5u);
    if (zf) goto L_ae9717;
    eax = e.sr32(esp + 0x8cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9710u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9710u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9717u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9717u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae9717:;
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x4u);
    if (zf) goto L_ae9744;
    eax = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae973du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae973du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9744u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9744u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae9744:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x3u);
    if (zf) goto L_ae976b;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9764u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9764u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae976bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae976bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae976b:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x2u);
    if (zf) goto L_ae9792;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae978bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae978bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9792u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9792u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae9792:;
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x1u);
    if (zf) goto L_ae97bf;
    eax = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae97b8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae97b8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae97bfu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae97bfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae97bf:;
    ecx = e.sr32(esp + 0x64u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x64cu, 0x0u);
    if (zf) goto L_ae97e6;
    eax = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae97dfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae97dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae97e6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae97e6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae97e6:;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64cu, 0xffffffffu);
    if (zf) goto L_ae9810;
    ecx = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9809u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9809u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae9810u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae9810u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ae9810:;
    ecx = e.sr32(esp + 0x644u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb18b40 BSP_Material_RegisterMatrixParameter: 8 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b18b40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x8u);
    edx = e.sr32(esp + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb18b53u); CallRet r = e.call(0xb17e10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb18b53u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Material_RegisterParameter
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb0cfc0 BSP_RenderService_GetTransition: 12 lenh exe, ret 0xc
template <int PC, class E> CallRet l_b0cfc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.rf(ecx + 0x238u));
    eax = e.sr32(esp + 0x4u);
    edx = e.sr32(esp + 0xcu);
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ecx + 0x240u));
    eax = e.sr32(esp + 0x8u);
    e.wf(edx, st32(s0));
    s0 = ld(e.rf(ecx + 0x23cu));
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0x240u)));
    s0 = xadd<PC>(s0, ld(e.rf(ecx + 0x238u)));
    e.wf(eax, st32(s0));
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb18ae0 BSP_Material_RegisterFloat3Parameter: 8 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b18ae0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x8u);
    edx = e.sr32(esp + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb18af3u); CallRet r = e.call(0xb17e10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb18af3u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Material_RegisterParameter
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb14f60 BSP_RenderResources_Destroy: 99 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b14f60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc432u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.w32(esi, 0xd5e480u);
    e.sw32(esp + 0x1cu, 0x3u);
    { e.retslot(esp - 4, 0xb14f93u); CallRet r = e.call(0xb0f6e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14f93u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderResources_ReleaseMembers
    edi = e.r32(esi + 0x34u);
    ebp = e.r32(0xce2220u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14fb7;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14fa8u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14fa8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b14fb4;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb14fb4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14fb4u, 0); eax = r.eax; edx = r.edx; }   // 
L_b14fb4:;
    e.w32(esi + 0x34u, ebx);
L_b14fb7:;
    edi = e.r32(esi + 0x668u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14fd9;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14fc7u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14fc7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b14fd3;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb14fd3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14fd3u, 0); eax = r.eax; edx = r.edx; }   // 
L_b14fd3:;
    e.w32(esi + 0x668u, ebx);
L_b14fd9:;
    edi = e.r32(esi + 0xcu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14ff5;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14fe6u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14fe6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b14ff2;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb14ff2u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14ff2u, 0); eax = r.eax; edx = r.edx; }   // 
L_b14ff2:;
    e.w32(esi + 0xcu, ebx);
L_b14ff5:;
    ecx = e.r32(esi + 0x6a0u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x69cu;
    e.sw8(esp + 0x1cu, 0x2u);
    if (zf) goto L_b15024;
    eax = e.sr32(esp + 0x10u);
    edx = e.r32(edi + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb15018u); CallRet r = e.call(0x432050u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb15018u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_NativeStringRange_Destroy_00432050
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb15021u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb15021u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b15024:;
    ecx = esi + 0x68cu;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi + 0xcu, ebx);
    e.sw8(esp + 0x1cu, 0x1u);
    { e.retslot(esp - 4, 0xb1503du); CallRet r = e.call(0xb14500u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1503du, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererRecordVector_DestroyStorage
    eax = e.r32(esi + 0x688u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, (u8)ebx);
    if (zf) goto L_b15064;
    ecx = e.r32(esi + 0x684u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1505du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1505du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb15064u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb15064u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b15064:;
    ecx = esi;
    e.sw32(esp + 0x1cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xb15073u); CallRet r = e.call(0xb0f0c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb15073u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderService_DestroyBase
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb17fa0 BSP_NativeMaterialPool_Construct: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b17fa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc4eeu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    e.w32(esi, 0xd7a0c0u);
    e.w32(esi + 0x4u, ebx);
    eax = e.r32(0xe188b4u);
    e.w32(esi + 0x8u, eax);
    eax = e.r32(0xe188b4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    if (zf) goto L_b17fde;
    e.w32(eax + 0x4u, esi);
L_b17fde:;
    e.w32(0xe188b4u, esi);
    edi = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ebx);
    e.w32(esi, 0xd5e518u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb17ff8u); CallRet r = e.call(e.r32(0xce220cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb17ff8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, ebx);
    e.w32(esi + 0x28u, ebx);
    e.w32(esi + 0x2cu, ebx);
    e.w32(esi + 0x30u, ebx);
    eax = 0x20u;
    e.w32(esi + 0x34u, 0xffffffffu);
    { u32 A = e.r32(esi + 0x30u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw8(esp + 0x18u, 0x2u);
    if (!cf) goto L_b1805f;
    { u32 V = 0x80u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18027u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18027u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b1804c;
    ecx = edi;
L_b18035:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b18041;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b18041:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b18035; }
L_b1804c:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1805c;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18059u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18059u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b1805c:;
    e.w32(esi + 0x28u, edi);
L_b1805f:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1ef60 BSP_RenderCommandQueue_DrawWorldLabels: 146 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b1ef60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    esp = (u32)(esp - 0x2cu);
    { u32 A = e.sr32(ebp + 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    if (zf) goto L_b1f134;
    ebx = e.r32(edi + 0x24u);
    eax = e.r32(edi + 0x28u);
    eax = eax + eax * 4;
    ecx = ebx;
    edx = ecx + eax * 4;
    { u32 A = ebx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1f134;
    esi = ebx + 0x10u;
L_b1ef91:;
    x0 = X{{e.r32(esi - 0x8u), 0u, 0u, 0u}};
    ecx = e.sr32(ebp + 0x8u);
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(esi - 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(esi), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    { e.retslot(esp - 4, 0xb1efc7u); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1efc7u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1efd6u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1efd6u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.srf(esp + 0x24u));
    s1 = s0;
    s1 = -s1;
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = ld(e.srf(esp + 0x18u));
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_b1f108;
    { double T = s2; s2 = s0; s0 = T; }
    { double A = s2, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_b1f114;
    s3 = ld(e.srf(esp + 0x1cu));
    { double A = s3, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s1 = s3;
    if (cf) goto L_b1f114;
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_b1f114;
    s3 = 0.0;
    s4 = ld(e.srf(esp + 0x20u));
    { double A = s4, B = s3; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s3 = s4;
    if (cf) goto L_b1f10c;
    { double T = s3; s3 = s2; s2 = T; }
    { double A = s3, B = s2; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s2 = s3;
    if (cf) goto L_b1f114;
    s3 = s2;
    s0 = xdiv<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s2));
    e.sw16(esp + 0xcu, cw);
    s0 = xdiv<PC>(s1, s0);
    eax = (u32)e.sr16(esp + 0xcu);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x10u, eax);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    s0 = xadd<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = -s1;
    s1 = xmul<PC>(s1, s0);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xce42b8u));
    cw = e.sr16(esp + 0x10u);
    e.sw64(esp + 0x10u, (u64)fist64rc(s0, cw));
    ecx = e.sr32(esp + 0x10u);
    cw = e.sr16(esp + 0xcu);
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, e.r64f(0xce42b0u));
    e.sw16(esp + 0xcu, cw);
    eax = (u32)e.sr16(esp + 0xcu);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x10u, eax);
    eax = e.r32(esi - 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    cw = e.sr16(esp + 0x10u);
    e.sw64(esp + 0x10u, (u64)fist64rc(s0, cw));
    edx = e.sr32(esp + 0x10u);
    cw = e.sr16(esp + 0xcu);
    if (!zf) goto L_b1f0c4;
    eax = 0xf8d448u;
L_b1f0c4:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, edx);
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    { u32 V = 0xce3a30u; esp -= 4; e.sw32(esp, V); }
    if ((sf==of)) goto L_b1f0dc;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b1f0dc:;
    esp = (u32)(esp - 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x20u, ecx);
    s0 = (double)(i32)e.sr32(esp + 0x20u);
    if ((sf==of)) goto L_b1f0f5;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b1f0f5:;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb1f0fdu); CallRet r = e.call(0x4c14c0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb1f0fdu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb1f103u); CallRet r = e.call(0x4b47e0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb1f103u, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x14u);
    goto L_b1f11a;
L_b1f108:;
    s0 = s2;
    goto L_b1f116;
L_b1f10c:;
    s2 = s3;
    s1 = s2;
    s0 = s1;
    goto L_b1f118;
L_b1f114:;
L_b1f116:;
L_b1f118:;
L_b1f11a:;
    eax = e.r32(edi + 0x28u);
    edx = e.r32(edi + 0x24u);
    ecx = eax + eax * 4;
    ebx = (u32)(ebx + 0x14u);
    eax = edx + ecx * 4;
    esi = (u32)(esi + 0x14u);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b1ef91; }
L_b1f134:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1f13eu); CallRet r = e.call(0xb1e7f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1f13eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderQueueRows_Resize
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb10500 BSP_SceneRenderer_DrawExcludedMotionBlurNode: 56 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b10500(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u8 A = e.r8(edi + 0x22cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b105ac;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb1051eu); CallRet r = e.call(0xb1bf40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1051eu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderCommand_GetCamera
    s0 = 1.0;
    ebx = e.r32(eax + 0x188u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x1c0u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10537u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10537u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10540u); CallRet r = e.call(0xb1bf40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10540u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderCommand_GetCamera
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10547u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10547u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    ecx = esi;
    { e.retslot(esp - 4, 0xb1054eu); CallRet r = e.call(0xb1bf40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1054eu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderCommand_GetCamera
    ebp = e.r32(eax + 0xa4u);
    { e.retslot(esp - 4, 0xb10559u); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10559u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x14u, eax);
    eax = e.r32(edi + 0x1c0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb10570u); CallRet r = e.call(0xb1bf40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb10570u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderCommand_GetCamera
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb1057bu); CallRet r = e.call(0xb1f5e0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb1057bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_RenderCommandQueue_SubmitDrawable
    { e.retslot(esp - 4, 0xb10580u); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10580u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0xb10587u); CallRet r = e.call(0xb1e6d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb10587u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_ExecuteAndPopLast
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1058fu); CallRet r = e.call(0xb1bf40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1058fu, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderCommand_GetCamera
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb10596u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb10596u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    s0 = 0.0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x1c0u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb105a9u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb105a9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_b105ac:;
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xaeeaf0 BSP_TextureAtlas_ParseBuffer: 478 lenh exe, ret 0x4
template <int PC, class E> CallRet l_aeeaf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba70du; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x44u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x58u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, ecx);
    edi = 0u;
    ecx = ebp;
    e.sw32(esp + 0x10u, edi);
    { e.retslot(esp - 4, 0xaeeb20u); CallRet r = e.call(0xaf55f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaeeb20u, 0); edx = r.edx; eax = r.eax; }   // BSP_TextBuffer_Rewind
    e.sw32(esp + 0xcu, edi);
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x5cu, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeeb34u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeeb34u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aeeb84;
    edx = e.sr32(esp + 0xcu);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x58u, 0xffffffffu);
    if (zf) goto L_aeeb6e;
    eax = edx;
    esi = eax + 0x1u;
    ecx = ecx;
L_aeeb50:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeeb50; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeeb67u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeeb67u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeeb6eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeeb6eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeeb6e:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x44u);
    ;
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aeeb84:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeeb94u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeeb94u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    edx = e.r32(eax);
    { u32 V = 0xd5d7a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeeba1u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeeba1u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aeebd4;
    eax = edx;
    esi = eax + 0x1u;
L_aeebb6:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeebb6; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeebcdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeebcdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeebd4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeebd4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeebd4:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeec25;
    edx = e.sr32(esp + 0x10u);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0xffffffffu);
    if (zf) goto L_aeec0e;
    eax = edx;
    esi = eax + 0x1u;
    ecx = ecx;
L_aeebf0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeebf0; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeec07u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeec07u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeec0eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeec0eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeec0e:;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x44u);
    ;
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aeec25:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeec35u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeec35u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    eax = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x60u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeec46u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaeec46u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.sr32(esp + 0x18u);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x3u);
    if (zf) goto L_aeec76;
    eax = edx;
    esi = eax + 0x1u;
L_aeec58:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeec58; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeec6fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeec6fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeec76u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeec76u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeec76:;
    eax = ebp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeec87u); CallRet r = e.call(0x426060u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeec87u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_CopyConstruct
    edx = esp + 0x34u;
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5cu, 0x4u);
    { e.retslot(esp - 4, 0xaeec99u); CallRet r = e.call(0xbee390u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaeec99u, 0); eax = r.eax; edx = r.edx; }   // BSP_Path_CanonicalizeMountName
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aeecb8;
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeecb1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeecb1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeecb8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeecb8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeecb8:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeeccbu); CallRet r = e.call(0x4bcb80u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeeccbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindAnyByte
    esi = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeecdbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeecdbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_aeecf7;
    ecx = e.sr32(esp + 0x38u);
    eax = (u32)(eax - esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + esi);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeecf4u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeecf4u, 0); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0xcu);
L_aeecf7:;
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeed05u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaeed05u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = e.sr32(esp + 0x2cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x30u);
    e.sw8(esp + 0x5cu, 0x5u);
    if (zf) goto L_aeed40;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + eax;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    ebp = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeed2bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeed2bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x38u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + ebp);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeed39u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeed39u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x70u);
    esp = (u32)(esp + 0xcu);
L_aeed40:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x4u);
    if (zf) goto L_aeed5c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeed55u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeed55u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeed5cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeed5cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeed5c:;
    esi = e.r32(0xf8d394u);
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeed75u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeed75u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x64u);
    ecx = esi;
    e.sw8(esp + 0x64u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeed86u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeed86u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = eax;
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, edi);
    e.sw8(esp + 0x5cu, 0x4u);
    if (zf) goto L_aeedb0;
    ecx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeeda9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeeda9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeedb0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeedb0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeedb0:;
    esi = e.sr32(esp + 0x24u);
    eax = e.r32(esi + 0x18u);
    esi = (u32)(esi + 0x10u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_aeedd3;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_aeedcb;
    eax = 0x1u;
L_aeedcb:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeedd3u); CallRet r = e.call(0x735ff0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeedd3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointerArray_ReserveCurrentStorage
L_aeedd3:;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(esi);
    eax = edx + ecx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeede1;
    e.w32(eax, edi);
L_aeede1:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
L_aeede5:;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeedf1u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeedf1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeee0b;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0xce4d38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeee04u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeee04u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeede5; }
L_aeee0b:;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeee17u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeee17u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeeff3;
L_aeee20:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0xce4cd4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeee2fu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeee2fu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeeff3;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeee49u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeee49u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeefdf;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeee64u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeee64u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    eax = e.r32(eax);
    { u32 V = 0xd5d794u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeee71u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeee71u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x24u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeeea4;
    eax = edx;
    esi = eax + 0x1u;
L_aeee86:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeee86; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeee9du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeee9du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeeea4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeeea4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeeea4:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0x0u);
    if (zf) goto L_aeefdb;
    { u32 V = 0x30u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeeebbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeeebbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x2cu, esi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x7u);
    if (zf) goto L_aeef15;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeeeddu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeeeddu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    eax = e.r32(eax);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x1u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw8(esp + 0x60u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeeef3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaeeef3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x64u);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) | 0x2u));
    ecx = (u32)(ecx + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x68u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeef11u); CallRet r = e.call(0xaee4d0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeef11u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_TextureAtlasItem_Ctor
    edi = eax;
    goto L_aeef17;
L_aeef15:;
    edi = 0u;
L_aeef17:;
    ebx = e.sr32(esp + 0x14u);
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0xau);
    if (zf) goto L_aeef4e;
    ecx = e.sr32(esp + 0x50u);
    ebx = (u32)(ebx & 0xfffffffdu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, ebx);
    if (zf) goto L_aeef4e;
    eax = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeef47u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeef47u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeef4eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeef4eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeef4e:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0x4u);
    if (zf) goto L_aeef96;
    edx = e.sr32(esp + 0x20u);
    ebx = (u32)(ebx & 0xfffffffeu);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, ebx);
    if (zf) goto L_aeef8e;
    eax = edx;
    esi = eax + 0x1u;
L_aeef70:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeef70; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeef87u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeef87u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeef8eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeef8eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeef8e:;
    e.sw32(esp + 0x20u, 0x0u);
L_aeef96:;
    edx = e.sr32(esp + 0x64u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeefa2u); CallRet r = e.call(0xaee620u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeefa2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlasItem_ParseParams
    esi = e.sr32(esp + 0x24u);
    eax = e.r32(esi + 0xcu);
    esi = (u32)(esi + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_aeefc5;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_aeefbd;
    eax = 0x1u;
L_aeefbd:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeefc5u); CallRet r = e.call(0x735f90u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeefc5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeDwordVector_Reserve_00735f90
L_aeefc5:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeefd3;
    e.w32(eax, edi);
L_aeefd3:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    edi = e.sr32(esp + 0x28u);
L_aeefdb:;
    ebp = e.sr32(esp + 0x64u);
L_aeefdf:;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaeefebu); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaeefebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeee20; }
L_aeeff3:;
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x3u);
    if (zf) goto L_aef017;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef010u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef010u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef017u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef017u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef017:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x0u);
    if (zf) goto L_aef03b;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef034u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef034u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef03bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef03bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef03b:;
    edx = e.sr32(esp + 0x10u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0xffffffffu);
    if (zf) goto L_aef06e;
    eax = edx;
    esi = eax + 0x1u;
L_aef050:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aef050; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef067u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef067u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef06eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef06eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef06e:;
    ecx = e.sr32(esp + 0x54u);
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xae6840 BSP_FoliageTypeRecord_Assign: 81 lenh exe, ret 0x4
template <int PC, class E> CallRet l_ae6840(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x14u);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi));
    e.w8(esi, (u8)eax);
    ecx = e.r32(edi + 0x4u);
    e.w32(esi + 0x4u, ecx);
    edx = e.r32(edi + 0x8u);
    ebx = edi + 0xcu;
    ebp = esi + 0xcu;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x8u, edx);
    if (zf) goto L_ae6889;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae6870u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae6870u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae6889;
    ecx = e.r32(ebp);
    edx = e.r32(ebx + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae6886u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae6886u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae6889:;
    ebx = edi + 0x14u;
    ebp = esi + 0x14u;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae68b8;
    ecx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae689fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae689fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae68b8;
    edx = e.r32(ebp);
    eax = e.r32(ebx + 0x4u);
    ecx = e.r32(ebp + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae68b5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae68b5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae68b8:;
    ebx = edi + 0x1cu;
    ebp = esi + 0x1cu;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae68e7;
    edx = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xae68ceu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xae68ceu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ae68e7;
    eax = e.r32(ebp);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xae68e4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xae68e4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ae68e7:;
    s0 = ld(e.rf(edi + 0x24u));
    eax = esi;
    e.wf(esi + 0x24u, st32(s0));
    s0 = ld(e.rf(edi + 0x28u));
    e.wf(esi + 0x28u, st32(s0));
    s0 = ld(e.rf(edi + 0x2cu));
    edi = e.sr32(esp); esp += 4;
    e.wf(esi + 0x2cu, st32(s0));
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xae76c0 BSP_FoliageTypeGroup_ConstructEmpty: 17 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ae76c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba2b8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    ecx = 0u;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax + 0xcu, ecx);
    e.w32(eax + 0x10u, ecx);
    e.w32(eax + 0x14u, ecx);
    ecx = e.sr32(esp + 0x4u);
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb18a40 BSP_Material_SetParameterOwner: 33 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b18a40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0x10du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b18a72;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0xcu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18a71;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18a5eu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18a5eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b18a6a;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb18a6au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb18a6au, 0); eax = r.eax; edx = r.edx; }   // 
L_b18a6a:;
    e.w32(esi + 0xcu, 0x0u);
L_b18a71:;
    edi = e.sr32(esp); esp += 4;
L_b18a72:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0xcu));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = e.sr32(esp + 0x8u);
    e.w32(esi + 0xcu, ecx);
    e.w8(esi + 0x10du, (u8)eax);
    if (zf) goto L_b18a97;
    esi = ecx;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b18a97;
    esi = (u32)(esi + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18a97u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb18a97u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b18a97:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xaeff40 BSP_TextureAtlas_LoadDirectory: 82 lenh exe, ret 0x4
template <int PC, class E> CallRet l_aeff40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba848u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.sw32(esp + 0xcu, 0x0u);
    e.sw32(esp + 0x10u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaeff78u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaeff78u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aeff96;
    ecx = e.sr32(esp + 0x4u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d7ccu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeff93u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeff93u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aeff96:;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0x109ceecu);
    e.sw32(esp + 0x38u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xaeffbau); CallRet r = e.call(0x886280u, ecx, A, 4, RET_EAX, edx); e.popchk(0xaeffbau, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Vfs_EnumerateResourceList
    ecx = e.sr32(esp + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x28u, 0x2u);
    if (zf) goto L_aeffde;
    eax = e.sr32(esp + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeffd7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeffd7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeffdeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeffdeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeffde:;
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_af002b;
L_aeffe5:;
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaefff3u); CallRet r = e.call(0x557a90u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaefff3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PooledStringList_PopFront
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x2cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0000u); CallRet r = e.call(0xaef280u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf0000u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlas_RegisterDescriptor
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x28u, 0x2u);
    if (zf) goto L_af0024;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf001du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf001du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf0024u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf0024u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af0024:;
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeffe5; }
L_af002b:;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x28u, 0xffffffffu);
    { e.retslot(esp - 4, 0xaf003cu); CallRet r = e.call(0x4d05e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaf003cu, 0); eax = r.eax; edx = r.edx; }   // BSP_PooledStringList_ClearStorage
    eax = e.sr32(esp + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0046u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf0046u, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x24u);
    esp = (u32)(esp + 0x4u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xaf0060 BSP_TextureAtlas_Load: 304 lenh exe, ret 0x4
template <int PC, class E> CallRet l_af0060(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xcba898u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x4cu);
    eax = e.r32(edi + 0x4u);
    esi = 0u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = ecx;
    if (!zf) goto L_af0090;
    eax = 0xf8c270u;
L_af0090:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5d7d4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaf009bu); CallRet r = e.call(0x4254b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaf009bu, 0); edx = r.edx; }   // 
    eax = esp + 0x18u;
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x14u, esi);
    if (zf) goto L_af00d6;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaf00bcu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaf00bcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_af00d6;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(edi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf00d3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf00d3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_af00d6:;
    ecx = esp + 0x10u;
    e.sw32(esp + 0x44u, esi);
    { e.retslot(esp - 4, 0xaf00e3u); CallRet r = e.call(0x4bcc00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaf00e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_String_LowercaseAscii
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0xfffffffcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf00feu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf00feu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_af0109;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    goto L_af011c;
L_af0109:;
    { u32 V = 0xd5d23cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaf0114u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaf0114u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
L_af011c:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_af013b;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf0134u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf0134u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf013bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf013bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af013b:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_af03cc;
    e.sw32(esp + 0x18u, esi);
    e.sw32(esp + 0x1cu, esi);
    { u32 V = 0xce7894u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x48u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf015eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaf015eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x4cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaf0176u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaf0176u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    esi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0186u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaf0186u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaf0199u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaf0199u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_af019f;
    esi = eax;
L_af019f:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_af01be;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf01b7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf01b7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf01beu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf01beu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af01be:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x1u);
    if (zf) goto L_af01e2;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf01dbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf01dbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf01e2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf01e2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af01e2:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_af0258;
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf01fau); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf01fau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    eax = esp + 0x18u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x3u);
    if (zf) goto L_af0232;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaf0217u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaf0217u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_af0232;
    ecx = e.sr32(esp + 0x18u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf022fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf022fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_af0232:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x1u);
    if (zf) goto L_af0266;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf024fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf024fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf0256u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf0256u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_af0266;
L_af0258:;
    { u32 V = 0xd5d7d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0266u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf0266u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
L_af0266:;
    { u32 V = 0xd5d7ccu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0274u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaf0274u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0x109ceecu);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x54u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xaf0295u); CallRet r = e.call(0x886280u, ecx, A, 4, RET_EAX, edx); e.popchk(0xaf0295u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Vfs_EnumerateResourceList
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x6u);
    if (zf) goto L_af02b9;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf02b2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf02b2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf02b9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf02b9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af02b9:;
    { u32 A = e.sr32(esp + 0x38u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_af0383;
L_af02c4:;
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf02d2u); CallRet r = e.call(0x557a90u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf02d2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PooledStringList_PopFront
    edx = esp + 0x20u;
    ecx = edi;
    e.sw8(esp + 0x44u, 0x7u);
    { e.retslot(esp - 4, 0xaf02e2u); CallRet r = e.call(0xaef3c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaf02e2u, 0); eax = r.eax; edx = r.edx; }   // BSP_TextureAtlas_SplitNameMatches
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_af0354;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    esi = 0u;
    ebx = ebx;
L_af02f0:;
    { u32 A = esi, B = (u32)(e.r32(ebp + 0x14u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_af0344;
    edx = e.r32(ebp + 0x10u);
    ecx = e.r32(edx + esi * 4);
    eax = edx + esi * 4;
    { e.retslot(esp - 4, 0xaf0303u); CallRet r = e.call(0xb33e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaf0303u, 0); edx = r.edx; eax = r.eax; }   // BSP_LogicalTextureBase_GetNameAddress
    edx = e.r32(eax);
    ecx = e.r32(edi);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_af030f;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    goto L_af0339;
L_af030f:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_af031b;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    eax = ecx;
    goto L_af0334;
L_af031b:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_af0324;
    eax = ecx + 0x1u;
    goto L_af0334;
L_af0324:;
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(eax + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaf0331u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaf0331u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_af0334:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
L_af0339:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)((u8)ebx | (u8)eax));
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_af02f0; }
    goto L_af0354;
L_af0344:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_af0354;
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf0354u); CallRet r = e.call(0xaef280u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf0354u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlas_RegisterDescriptor
L_af0354:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x44u, 0x6u);
    if (zf) goto L_af0378;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf0371u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf0371u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf0378u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf0378u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af0378:;
    { u32 A = e.sr32(esp + 0x38u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_af02c4; }
L_af0383:;
    ecx = esp + 0x30u;
    e.sw8(esp + 0x44u, 0x1u);
    { e.retslot(esp - 4, 0xaf0391u); CallRet r = e.call(0x4d05e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaf0391u, 0); eax = r.eax; edx = r.edx; }   // BSP_PooledStringList_ClearStorage
    ecx = e.sr32(esp + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaf039bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaf039bu, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x20u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x0u);
    e.sw8(esp + 0x44u, 0x0u);
    if (zf) goto L_af03ca;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf03c3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf03c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf03cau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf03cau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af03ca:;
    esi = 0u;
L_af03cc:;
    eax = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x38u, 0xffffffffu);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_af03f6;
    edx = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf03efu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf03efu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaf03f6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaf03f6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_af03f6:;
    ecx = e.sr32(esp + 0x2cu);
    ;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb14a10 BSP_RenderResources_Construct: 302 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b14a10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc3f3u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    { e.retslot(esp - 4, 0xb14a36u); CallRet r = e.call(0xb0f020u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14a36u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderService_PublishBase
    e.w32(esi, 0xd5e480u);
    x0 = X{{e.r32(0xce54a0u), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    x2 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    x3 = X{{e.r32(0xce4bc4u), 0u, 0u, 0u}};
    ebx = 0u;
    e.w32(esi + 0x10u, ebx);
    e.w32(esi + 0x14u, ebx);
    e.w32(esi + 0x84u, x0.u[0]);
    x0 = X{{e.r32(0xce74f8u), 0u, 0u, 0u}};
    e.w32(esi + 0x88u, x0.u[0]);
    x0 = X{{e.r32(0xce8198u), 0u, 0u, 0u}};
    e.w32(esi + 0x8cu, x0.u[0]);
    x0 = X{{e.r32(0xce6650u), 0u, 0u, 0u}};
    e.w32(esi + 0x90u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x9cu, x2.u[0]);
    x2 = X{{e.r32(0xce3854u), 0u, 0u, 0u}};
    e.w32(esi + 0x94u, x0.u[0]);
    e.w32(esi + 0x98u, x1.u[0]);
    e.w32(esi + 0xa0u, x2.u[0]);
    x2 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    e.w32(esi + 0xa4u, x2.u[0]);
    x2 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(esi + 0xacu, x0.u[0]);
    e.w8(esi + 0xa8u, (u8)ebx);
    e.w32(esi + 0x230u, x0.u[0]);
    e.w32(esi + 0x234u, x2.u[0]);
    x2 = X{{e.r32(0xce3d08u), 0u, 0u, 0u}};
    e.w32(esi + 0x23cu, x3.u[0]);
    x3 = X{{e.r32(0xd1f980u), 0u, 0u, 0u}};
    e.w32(esi + 0x238u, x2.u[0]);
    e.w32(esi + 0x240u, x2.u[0]);
    e.w32(esi + 0x244u, x1.u[0]);
    e.w32(esi + 0x248u, x1.u[0]);
    e.w32(esi + 0x24cu, x1.u[0]);
    e.w32(esi + 0x250u, x0.u[0]);
    e.w32(esi + 0x254u, x0.u[0]);
    e.w32(esi + 0x264u, x1.u[0]);
    e.w32(esi + 0x268u, x0.u[0]);
    x0 = X{{e.r32(0xce3d34u), 0u, 0u, 0u}};
    e.w32(esi + 0x258u, x3.u[0]);
    e.w32(esi + 0x25cu, x2.u[0]);
    e.w32(esi + 0x260u, x2.u[0]);
    e.w32(esi + 0x294u, x1.u[0]);
    x1 = X{{e.r32(0xce89d0u), 0u, 0u, 0u}};
    e.w32(esi + 0x28cu, x0.u[0]);
    x0 = X{{e.r32(0xce89ccu), 0u, 0u, 0u}};
    e.w32(esi + 0x29cu, x1.u[0]);
    x1 = X{{e.r32(0xce89c8u), 0u, 0u, 0u}};
    e.w32(esi + 0x290u, x0.u[0]);
    x0 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    e.w32(esi + 0x2a0u, x1.u[0]);
    x1 = X{{e.r32(0xce3d30u), 0u, 0u, 0u}};
    ecx = esi + 0x2acu;
    e.sw32(esp + 0x20u, ebx);
    e.w32(esi + 0x298u, x0.u[0]);
    e.w32(esi + 0x2a4u, x1.u[0]);
    e.w32(esi + 0x2a8u, x0.u[0]);
    { e.retslot(esp - 4, 0xb14bf4u); CallRet r = e.call(0xb0cd80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14bf4u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderService_InitializeParameters
    x0 = X{{e.r32(0xce7628u), 0u, 0u, 0u}};
    e.w32(esi + 0x314u, x0.u[0]);
    x0 = X{{e.r32(0xce6a04u), 0u, 0u, 0u}};
    e.w32(esi + 0x318u, ebx);
    edi = esi + 0x684u;
    e.w32(esi + 0x59cu, x0.u[0]);
    e.w32(esi + 0x5a0u, x0.u[0]);
    e.w32(esi + 0x5a4u, x0.u[0]);
    e.w32(edi, ebx);
    e.w32(edi + 0x4u, ebx);
    e.w32(esi + 0x690u, ebx);
    e.w32(esi + 0x694u, ebx);
    e.w32(esi + 0x698u, ebx);
    e.w32(esi + 0x6a0u, ebx);
    e.w32(esi + 0x6a4u, ebx);
    e.w32(esi + 0x6a8u, ebx);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x224u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x24u, 0x3u);
    e.w32(esi + 0x50u, ebx);
    e.w8(esi + 0x218u, (u8)ebx);
    e.w8(esi + 0x219u, (u8)ebx);
    e.w8(esi + 0x21au, (u8)ebx);
    e.w8(esi + 0x21bu, (u8)ebx);
    e.w8(esi + 0x21cu, (u8)ebx);
    e.w32(esi + 0x220u, 0x1u);
    e.w32(esi + 0x228u, x0.u[0]);
    e.w8(esi + 0x680u, (u8)ebx);
    e.w8(esi + 0x681u, (u8)ebx);
    e.w8(esi + 0x1c4u, (u8)ebx);
    e.w8(esi + 0xb0u, (u8)ebx);
    e.w32(esi + 0x44u, ebx);
    e.w32(esi + 0x48u, ebx);
    e.w32(esi + 0x18u, ebx);
    e.w32(esi + 0x20u, ebx);
    e.w32(esi + 0x24u, ebx);
    e.w32(esi + 0x28u, ebx);
    e.w32(esi + 0x38u, ebx);
    e.w32(esi + 0x3cu, ebx);
    e.w32(esi + 0x40u, ebx);
    e.w32(esi + 0x1ccu, ebx);
    e.w32(esi + 0x1d4u, ebx);
    e.w32(esi + 0x1c8u, ebx);
    e.w32(esi + 0x650u, ebx);
    e.w32(esi + 0x658u, ebx);
    e.w32(esi + 0x65cu, ebx);
    e.w32(esi + 0x664u, ebx);
    e.w32(esi + 0x4cu, ebx);
    e.w32(esi + 0x54u, ebx);
    e.w32(esi + 0x58u, ebx);
    e.w32(esi + 0x5cu, ebx);
    e.w32(esi + 0x2cu, ebx);
    e.w32(esi + 0x1d0u, ebx);
    e.w32(esi + 0x74u, ebx);
    e.w32(esi + 0x80u, ebx);
    e.w32(esi + 0x654u, ebx);
    e.w32(esi + 0x7cu, ebx);
    e.w32(esi + 0x78u, ebx);
    e.w32(esi + 0x30u, ebx);
    e.w32(esi + 0x668u, ebx);
    e.w32(esi + 0x67cu, ebx);
    e.w32(esi + 0x66cu, ebx);
    e.w32(esi + 0x670u, ebx);
    e.w32(esi + 0x674u, ebx);
    e.w32(esi + 0x678u, ebx);
    e.w32(esi + 0x1cu, ebx);
    e.w32(esi + 0x60u, ebx);
    e.w32(esi + 0x64u, ebx);
    e.w32(esi + 0x6cu, ebx);
    e.w32(esi + 0x68u, ebx);
    e.w32(esi + 0x660u, ebx);
    e.w32(esi + 0xcu, ebx);
    e.w32(esi + 0x1c0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14d77u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14d77u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x4u);
    if (zf) goto L_b14d90;
    ecx = eax;
    { e.retslot(esp - 4, 0xb14d8eu); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14d8eu, 0); edx = r.edx; eax = r.eax; }   // BSP_FrameTargets_Construct
    goto L_b14d92;
L_b14d90:;
    eax = 0u;
L_b14d92:;
    e.w32(esi + 0x1d4u, eax);
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x128u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x24u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14daeu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14daeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x1d4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14dbbu); CallRet r = e.call(0xb1fab0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14dbbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrameTargets_SetColorSurface
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x12cu);
    { e.retslot(esp - 4, 0xb14dcbu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14dcbu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x1d4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14dd7u); CallRet r = e.call(0xb1fb00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14dd7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FrameTargets_SetDepthSurface
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14decu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14decu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14e0a;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e474u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb14e07u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb14e07u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b14e0a:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x64u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x28u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14e22u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14e22u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(esi + 0x668u, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x3u);
    if (zf) goto L_b14e4c;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb14e45u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb14e45u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb14e4cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb14e4cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b14e4c:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14e61u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14e61u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14e7f;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e468u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb14e7cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb14e7cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b14e7f:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x64u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x28u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14e97u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14e97u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(esi + 0x67cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x3u);
    if (zf) goto L_b14ec1;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb14ebau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb14ebau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb14ec1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb14ec1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b14ec1:;
    { u32 V = 0xccu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14ecbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14ecbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x7u);
    if (zf) goto L_b14ee4;
    ecx = eax;
    { e.retslot(esp - 4, 0xb14ee2u); CallRet r = e.call(0xb52550u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14ee2u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderServiceTextureHelper_Construct
    goto L_b14ee6;
L_b14ee4:;
    eax = 0u;
L_b14ee6:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x28u, 0x3u);
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb14ef8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb14ef8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b14f10;
    edi = e.r32(edi);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5e460u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb14f0du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb14f0du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b14f10:;
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb14f17u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb14f17u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x20u, 0x8u);
    if (zf) goto L_b14f45;
    ecx = eax;
    { e.retslot(esp - 4, 0xb14f2eu); CallRet r = e.call(0xb3c800u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb14f2eu, 0); eax = r.eax; edx = r.edx; }   // BSP_CockpitHelper_Construct
    e.w32(esi + 0xcu, eax);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0xcu);
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b14f45:;
    ecx = e.sr32(esp + 0x18u);
    e.w32(esi + 0xcu, ebx);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaef3c0 BSP_TextureAtlas_SplitNameMatches: 516 lenh exe, ret 0x0
template <int PC, class E> CallRet l_aef3c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba7e0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    esi = ecx;
    eax = esp + 0x1cu;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, edx);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    if (zf) goto L_aef422;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef408u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef408u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aef422;
    ecx = e.sr32(esp + 0x20u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x24u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef41fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef41fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aef422:;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x4cu, ebx);
    { e.retslot(esp - 4, 0xaef42fu); CallRet r = e.call(0x4bcc00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef42fu, 0); eax = r.eax; edx = r.edx; }   // BSP_String_LowercaseAscii
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef444u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef444u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x1cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x18u);
    if (zf) goto L_aef462;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef45fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef45fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aef462:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x54u, 0x1u);
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef47cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef47cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x2cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x28u);
    if (zf) goto L_aef49a;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7894u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef497u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef497u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aef49a:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x58u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef4b7u); CallRet r = e.call(0x4cad40u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef4b7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_String_ReplaceSubstrings
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x1u);
    if (zf) goto L_aef4d3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef4ccu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef4ccu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef4d3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef4d3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef4d3:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x0u);
    if (zf) goto L_aef4ef;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef4e8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef4e8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef4efu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef4efu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef4ef:;
    esi = e.sr32(esp + 0x10u);
    eax = 0u;
    edx = esp + 0x18u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, eax);
    if (zf) goto L_aef52c;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef511u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef511u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aef52c;
    eax = e.sr32(esp + 0x18u);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef529u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef529u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aef52c:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x4cu, 0x3u);
    { e.retslot(esp - 4, 0xaef53au); CallRet r = e.call(0x4bcc00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef53au, 0); eax = r.eax; edx = r.edx; }   // BSP_String_LowercaseAscii
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef551u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef551u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x2cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x28u);
    if (zf) goto L_aef56f;
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef56cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef56cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aef56f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x54u, 0x4u);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef589u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef589u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x14u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x10u);
    if (zf) goto L_aef5a7;
    ecx = ebx + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7894u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef5a4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef5a4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_aef5a7:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x58u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef5c4u); CallRet r = e.call(0x4cad40u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef5c4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_String_ReplaceSubstrings
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x4u);
    if (zf) goto L_aef5e0;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef5d9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef5d9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef5e0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef5e0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef5e0:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x3u);
    if (zf) goto L_aef5fc;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef5f5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef5f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef5fcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef5fcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef5fc:;
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef60au); CallRet r = e.call(0x435c40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef60au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef66e;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x0u);
    if (zf) goto L_aef632;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef62bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef62bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef632u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef632u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef632:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, 0xffffffffu);
    if (zf) goto L_aef659;
    edx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef652u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef652u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef659u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef659u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef659:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = e.sr32(esp + 0x44u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_aef66e:;
    ebp = e.sr32(esp + 0x20u);
    ebx = e.sr32(esp + 0x18u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_aef6d2;
L_aef67a:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x0u);
    if (zf) goto L_aef69a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef693u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef693u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef69au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef69au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef69a:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, 0xffffffffu);
    if (zf) goto L_aef6bd;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef6b6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef6b6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef6bdu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef6bdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef6bd:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ecx = e.sr32(esp + 0x44u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_aef6d2:;
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef6e0u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaef6e0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef6f3u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef6f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    esi = eax;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef714;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef70du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef70du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef714u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef714u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef714:;
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef722u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaef722u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef735u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef735u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    edi = eax;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef756;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef74fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef74fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef756u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef756u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef756:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aef67a; }
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_aef87d;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef777u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef777u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    edi = eax;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x58u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef78fu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef78fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef797u); CallRet r = e.call(0x449af0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef797u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_NotEqualCaseInsensitive
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef7b8;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef7b1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef7b1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef7b8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef7b8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef7b8:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x3u);
    if (zf) goto L_aef7dc;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef7d5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef7d5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef7dcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef7dcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef7dc:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef814;
L_aef7e0:;
    ecx = esp + 0x18u;
    e.sw8(esp + 0x4cu, 0x0u);
    { e.retslot(esp - 4, 0xaef7eeu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef7eeu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x20u;
    e.sw32(esp + 0x4cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xaef7ffu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef7ffu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ecx = e.sr32(esp + 0x44u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_aef814:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef82bu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef82bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x50u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef83au); CallRet r = e.call(0x425f40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef83au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignHeader
    ecx = esp + 0x28u;
    e.sw8(esp + 0x4cu, 0x3u);
    { e.retslot(esp - 4, 0xaef848u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef848u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef85cu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef85cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x50u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef86bu); CallRet r = e.call(0x425f40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef86bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignHeader
    ecx = esp + 0x28u;
    e.sw8(esp + 0x4cu, 0x3u);
    { e.retslot(esp - 4, 0xaef879u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef879u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ebp = e.sr32(esp + 0x20u);
L_aef87d:;
    { u32 V = 0xd5d23cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef88bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaef88bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    esi = ebp - 0x4u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x58u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef8a7u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef8a7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef8b3u); CallRet r = e.call(0x449af0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef8b3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_NotEqualCaseInsensitive
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef8d4;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef8cdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef8cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef8d4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef8d4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef8d4:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x3u);
    if (zf) goto L_aef8f8;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef8f1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef8f1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef8f8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef8f8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aef8f8:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aef7e0; }
    { u32 V = 0xd5d23cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef90eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaef90eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.sr32(esp + 0x18u);
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0xfffffffcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x58u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef92eu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef92eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef93au); CallRet r = e.call(0x449af0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef93au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_NotEqualCaseInsensitive
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    { e.retslot(esp - 4, 0xaef945u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef945u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x28u;
    e.sw8(esp + 0x4cu, 0x3u);
    { e.retslot(esp - 4, 0xaef953u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef953u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aef7e0; }
    { u32 V = 0xce7890u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef969u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xaef969u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x58u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef97fu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef97fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x54u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaef995u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaef995u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    ebp = (u32)(ebp + 0xfffffffdu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x58u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaef9b0u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaef9b0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef9b8u); CallRet r = e.call(0x435c40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef9b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsInsensitive
    ecx = esp + 0x10u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    { e.retslot(esp - 4, 0xaef9c3u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef9c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x30u;
    e.sw8(esp + 0x4cu, 0xcu);
    { e.retslot(esp - 4, 0xaef9d1u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef9d1u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x38u;
    e.sw8(esp + 0x4cu, 0xbu);
    { e.retslot(esp - 4, 0xaef9dfu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef9dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x28u;
    e.sw8(esp + 0x4cu, 0x3u);
    { e.retslot(esp - 4, 0xaef9edu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef9edu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x18u;
    e.sw8(esp + 0x4cu, 0x0u);
    { e.retslot(esp - 4, 0xaef9fbu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef9fbu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = esp + 0x20u;
    e.sw32(esp + 0x4cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xaefa0cu); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaefa0cu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
    ecx = e.sr32(esp + 0x44u);
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)ebx);
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaed480 BSP_TerrainGrid12_Resize: 155 lenh exe, ret 0x8
template <int PC, class E> CallRet l_aed480(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x30u);
    eax = ebp;
    eax = eax * edi;
    esi = ecx;
    ecx = 0u;
    edx = 0xcu;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaed4acu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaed4acu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = e.r32(esi);
    esp = (u32)(esp + 0x4u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ecx = eax;
    e.sw32(esp + 0x20u, ecx);
    if ((sf==of)) goto L_aed4c1;
    e.sw32(esp + 0x14u, ebx);
    goto L_aed4c7;
L_aed4c1:;
    ebx = ebp;
    e.sw32(esp + 0x14u, ebp);
L_aed4c7:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_aed4d4;
    e.sw32(esp + 0x1cu, eax);
    goto L_aed4da;
L_aed4d4:;
    eax = edi;
    e.sw32(esp + 0x1cu, edi);
L_aed4da:;
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aed61d;
    eax = ebp + ebp * 2;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    e.sw32(esp + 0x24u, eax);
    eax = ecx + 0x14u;
    e.sw32(esp + 0x10u, edi);
    e.sw32(esp + 0x18u, eax);
    goto L_aed500;
L_aed500:;
    ecx = 0u;
    { u32 A = ebx, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_aed5b4;
    ebx = (u32)(ebx + 0xfffffffdu);
    edi = edi;
L_aed510:;
    edx = e.r32(esi);
    ebp = e.r32(esi + 0x8u);
    edx = edx * edi;
    edx = (u32)(edx + ecx);
    edx = edx + edx * 2;
    edx = ebp + edx * 4;
    eax = (u32)(eax + 0x30u);
    s0 = ld(e.rf(edx));
    e.wf(eax - 0x44u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.wf(eax - 0x40u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.wf(eax - 0x3cu, st32(s0));
    edx = e.r32(esi);
    ebp = e.r32(esi + 0x8u);
    edx = edx * edi;
    edx = edx + ecx + 0x1u;
    edx = edx + edx * 2;
    edx = ebp + edx * 4;
    s0 = ld(e.rf(edx));
    e.wf(eax - 0x38u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.wf(eax - 0x34u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.wf(eax - 0x30u, st32(s0));
    edx = e.r32(esi);
    ebp = e.r32(esi + 0x8u);
    edx = edx * edi;
    edx = edx + ecx + 0x2u;
    edx = edx + edx * 2;
    edx = ebp + edx * 4;
    s0 = ld(e.rf(edx));
    e.wf(eax - 0x2cu, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.wf(eax - 0x28u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.wf(eax - 0x24u, st32(s0));
    edx = e.r32(esi);
    ebp = e.r32(esi + 0x8u);
    edx = edx * edi;
    edx = edx + ecx + 0x3u;
    edx = edx + edx * 2;
    edx = ebp + edx * 4;
    ecx = (u32)(ecx + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    s0 = ld(e.rf(edx));
    e.wf(eax - 0x20u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.wf(eax - 0x1cu, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.wf(eax - 0x18u, st32(s0));
    if ((sf!=of)) { e.tick(); goto L_aed510; }
    ebp = e.sr32(esp + 0x2cu);
    ebx = e.sr32(esp + 0x14u);
L_aed5b4:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_aed600;
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax + ecx);
    edx = eax + eax * 2;
    eax = e.sr32(esp + 0x20u);
    edx = eax + edx * 4 + 0x8u;
L_aed5d0:;
    eax = e.r32(esi);
    ebp = e.r32(esi + 0x8u);
    eax = eax * edi;
    eax = (u32)(eax + ecx);
    eax = eax + eax * 2;
    eax = ebp + eax * 4;
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0xcu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    s0 = ld(e.rf(eax));
    e.wf(edx - 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(edx - 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edx - 0xcu, st32(s0));
    if ((sf!=of)) { e.tick(); goto L_aed5d0; }
    ebp = e.sr32(esp + 0x2cu);
L_aed600:;
    eax = e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.sr32(esp + 0x24u));
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + ebp));
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if ((sf!=of)) { e.tick(); goto L_aed500; }
L_aed61d:;
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aed634;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaed62au); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaed62au, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x8u, 0x0u);
L_aed634:;
    ecx = e.sr32(esp + 0x30u);
    edx = e.sr32(esp + 0x20u);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi, ebp);
    e.w32(esi + 0x4u, ecx);
    e.w32(esi + 0x8u, edx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xaee150 BSP_TextureAtlas_FindTextureBySubstring: 44 lenh exe, ret 0x4
template <int PC, class E> CallRet l_aee150(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    edi = 0u;
    { u32 A = e.r32(ebx + 0x14u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aee1ac;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
L_aee161:;
    eax = e.r32(ebx + 0x10u);
    ecx = e.r32(eax + edi * 4);
    eax = eax + edi * 4;
    { e.retslot(esp - 4, 0xaee16fu); CallRet r = e.call(0xb33e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaee16fu, 0); edx = r.edx; eax = r.eax; }   // BSP_LogicalTextureBase_GetNameAddress
    ecx = e.r32(ebp + 0x4u);
    esi = eax;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee195;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee195;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee186u); CallRet r = e.call(0xbf9440u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee186u, 0); eax = r.eax; edx = r.edx; }   // _strstr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee195;
    eax = (u32)(eax - e.r32(esi + 0x4u));
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_aee1a4;
L_aee195:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(ebx + 0x14u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_aee161; }
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_aee1a4:;
    ecx = e.r32(ebx + 0x10u);
    eax = e.r32(ecx + edi * 4);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
L_aee1ac:;
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb13d00 BSP_RenderStats_InsertionSort: 103 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b13d00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbc35bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x13cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    edi = ecx;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, esi);
    e.sw32(esp + 0xcu, edi);
    if (zf) goto L_b13e4f;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = edi + 0x12cu;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13e4e;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_b13d41:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    ebx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb13d4du); CallRet r = e.call(0xb13070u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb13d4du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MaterialRecord_CopyConstruct
    { u32 A = e.sr32(esp + 0x144u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x154u, 0x0u);
    if (!zf) goto L_b13d6e;
    eax = e.r32(edi + 0x124u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b13d8e;
L_b13d6e:;
    { u32 A = e.r32(edi + 0x124u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13dca;
    eax = e.r32(edi + 0x128u);
    ecx = e.sr32(esp + 0x148u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb13d8bu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb13d8bu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b13d8e:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_b13dca;
    ecx = e.sr32(esp + 0x10u);
    e.sw8(esp + 0x1cu, 0x0u);
    edx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1cu, 0x0u);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = ebp + 0x12cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb13db9u); CallRet r = e.call(0xb13310u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb13db9u, 0); eax = r.eax; edx = r.edx; }   // BSP_MaterialRecords_AssignBackward
    esp = (u32)(esp + 0x18u);
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb13dc8u); CallRet r = e.call(0xb13180u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb13dc8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RendererRecord_Assign
    goto L_b13e2b;
L_b13dca:;
    esi = ebp + 0x124u;
L_b13dd0:;
    esi = (u32)(esi - 0x12cu);
    { u32 A = e.sr32(esp + 0x144u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b13de8;
    eax = e.r32(esi);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_b13e01;
L_b13de8:;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b13e1b;
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x148u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb13dfeu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb13dfeu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_b13e01:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_b13e1b;
    edi = esi - 0x124u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb13e13u); CallRet r = e.call(0xb13180u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb13e13u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RendererRecord_Assign
    ebx = edi;
    edi = e.sr32(esp + 0x14u);
    e.tick(); goto L_b13dd0;
L_b13e1b:;
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb13e27u); CallRet r = e.call(0xb13180u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb13e27u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RendererRecord_Assign
    esi = e.sr32(esp + 0x10u);
L_b13e2b:;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x154u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb13e3fu); CallRet r = e.call(0xb10740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb13e3fu, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererRecord_Destroy
    ebp = (u32)(ebp + 0x12cu);
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b13d41; }
    ebx = e.sr32(esp); esp += 4;
L_b13e4e:;
    ebp = e.sr32(esp); esp += 4;
L_b13e4f:;
    ecx = e.sr32(esp + 0x144u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x148u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb17510 BSP_NativeMaterialParameterPool_InitializeSlab: 22 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b17510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w16(eax + 0x4500u, 0x80u);
    edx = 0u;
    edi = eax + 0x84u;
    esi = eax + 0x4400u;
L_b17530:;
    ecx = 0x7fu;
    ecx = (u32)(ecx - edx);
    e.w16(esi, (u16)ecx);
    e.w32(edi, ebx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x2u);
    edi = (u32)(edi + 0x88u);
    { u32 A = edx, B = (u32)(0x80u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b17530; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb18160 BSP_NativeMaterialPool_TrimEmptySlabs: 54 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b18160(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b181c8;
    goto L_b18170;
L_b18170:;
    eax = e.r32(esi + 0x28u);
    eax = e.r32(eax + edi * 4);
    { u16 A = e.r16(eax + 0x4580u), B = (u16)(0x40u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b181c0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb18186u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb18186u, 0); eax = r.eax; edx = r.edx; }   // _free
    edx = e.r32(esi + 0x28u);
    ecx = e.r32(esi + 0x2cu);
    ecx = e.r32(edx + ecx * 4 - 0x4u);
    eax = edx;
    e.w32(eax + edi * 4, ecx);
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0xffffffffu));
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b181bd;
    edx = e.r32(esi + 0x28u);
    eax = e.r32(edx + edi * 4);
    eax = (u32)(eax + 0x110u);
    ecx = 0x40u;
L_b181b1:;
    e.w32(eax, edi);
    eax = (u32)(eax + 0x114u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_b181b1; }
L_b181bd:;
    edi = (u32)(edi - 0x1u);
L_b181c0:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b18170; }
L_b181c8:;
    eax = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w32(esi + 0x34u, 0xffffffffu);
    if ((cf||zf)) goto L_b181fd;
    ecx = e.r32(esi + 0x28u);
L_b181e0:;
    edx = e.r32(ecx);
    { u16 A = e.r16(edx + 0x4580u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b181fa;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b181e0; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b181fa:;
    e.w32(esi + 0x34u, eax);
L_b181fd:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb1d910 BSP_RenderCommand_SetDiagnosticName: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b1d910(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    esi = ecx + 0x14u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d941;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb1d929u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb1d929u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1d941;
    ecx = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    eax = e.r32(esi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb1d93eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb1d93eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b1d941:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xaef090 BSP_TextureAtlasRegistry_Destruct: 163 lenh exe, ret 0x0
template <int PC, class E> CallRet l_aef090(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba73eu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.w32(esi, 0xcfeae8u);
    eax = e.r32(esi + 0x8u);
    edi = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x1cu, 0x2u);
    if ((zf||sf!=of)) goto L_aef0e9;
L_aef0c7:;
    eax = e.r32(esi + 0x4u);
    ebp = e.r32(eax + edi * 4);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef0e1;
    ecx = ebp;
    { e.retslot(esp - 4, 0xaef0d8u); CallRet r = e.call(0xaee220u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef0d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_TextureAtlasItem_Destruct
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef0deu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef0deu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_aef0e1:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_aef0c7; }
L_aef0e9:;
    edi = 0u;
    { u32 A = e.r32(esi + 0x14u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aef117;
    ebx = e.r32(0xce2220u);
L_aef0f6:;
    ecx = e.r32(esi + 0x10u);
    ebp = e.r32(ecx + edi * 4);
    edx = ebp + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef102u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef102u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aef10f;
    eax = e.r32(ebp);
    edx = e.r32(eax);
    ecx = ebp;
    { e.retslot(esp - 4, 0xaef10fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef10fu, 0); eax = r.eax; edx = r.edx; }   // 
L_aef10f:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x14u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_aef0f6; }
L_aef117:;
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw8(esp + 0x1cu, 0x1u);
    if ((sf==of)) goto L_aef16d;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_aef16d;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef12fu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef12fu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aef157;
    ecx = edi;
    ecx = ecx;
L_aef140:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef14c;
    edx = e.r32(esi + 0x10u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_aef14c:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x14u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_aef140; }
L_aef157:;
    eax = e.r32(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef160u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef160u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x10u, edi);
    e.w32(esi + 0x18u, 0x1u);
L_aef16d:;
    eax = e.r32(esi + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_aef192;
    ecx = eax * 4;
    goto L_aef180;
L_aef180:;
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_aef18d;
    e.w32(eax, 0x0u);
L_aef18d:;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_aef180; }
L_aef192:;
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = e.r32(esi + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aef1a9;
    goto L_aef1a0;
L_aef1a0:;
    e.w32(esi + 0x14u, (u32)(e.r32(esi + 0x14u) + ebx));
    { u32 A = e.r32(esi + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_aef1a0; }
L_aef1a9:;
    eax = e.r32(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef1b9u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef1b9u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    eax = e.r32(esi + 0xcu);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw8(esp + 0x1cu, 0x0u);
    if ((sf==of)) goto L_aef20f;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_aef20f;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef1d4u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef1d4u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x8u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aef1f9;
    ecx = edi;
L_aef1e2:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aef1ee;
    edx = e.r32(esi + 0x4u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_aef1ee:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_aef1e2; }
L_aef1f9:;
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef202u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef202u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x4u, edi);
    e.w32(esi + 0xcu, 0x1u);
L_aef20f:;
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_aef232;
    ecx = eax * 4;
    ecx = ecx;
L_aef220:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_aef22d;
    e.w32(eax, 0x0u);
L_aef22d:;
    { u32 A = ecx, B = (u32)(0x4u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_aef220; }
L_aef232:;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_aef249;
    goto L_aef240;
L_aef240:;
    e.w32(esi + 0x8u, (u32)(e.r32(esi + 0x8u) + ebx));
    { u32 A = e.r32(esi + 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_aef240; }
L_aef249:;
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x8u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaef259u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaef259u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x1cu, ebx);
    { e.retslot(esp - 4, 0xaef267u); CallRet r = e.call(0x7375e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaef267u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonHolder_Destruct_00f8c26c
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb17b70 BSP_MaterialPoolTable_AppendSlab: 47 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b17b70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b17bc8;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb17b8du); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb17b8du, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b17bb6;
    ecx = edi;
    goto L_b17ba0;
L_b17ba0:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b17bab;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b17bab:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b17ba0; }
L_b17bb6:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b17bc5;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb17bc2u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb17bc2u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b17bc5:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
L_b17bc8:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b17bdc;
    edx = e.sr32(esp + 0x8u);
    ecx = e.r32(edx);
    e.w32(eax, ecx);
L_b17bdc:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb1e6d0 BSP_RenderCommandQueue_ExecuteAndPopLast: 29 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b1e6d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b1e716;
    eax = e.r32(esi + 0x18u);
    ecx = e.r32(esi + 0x14u);
    ecx = e.r32(ecx + eax * 4 - 0x4u);
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xb1e6eau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1e6eau, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x18u);
    edx = e.r32(esi + 0x14u);
    edi = e.r32(edx + ecx * 4 - 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b1e708;
    ecx = edi;
    { e.retslot(esp - 4, 0xb1e6ffu); CallRet r = e.call(0xb1ddd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb1e6ffu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommand_Destroy
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb1e705u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb1e705u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_b1e708:;
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if (zf) goto L_b1e716;
    eax = (u32)(eax + 0xffffffffu);
    e.w32(esi + 0x18u, eax);
L_b1e716:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaee620 BSP_TextureAtlasItem_ParseParams: 372 lenh exe, ret 0x4
template <int PC, class E> CallRet l_aee620(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool zf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcba690u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, ebp);
    e.sw32(esp + 0x30u, ebp);
L_aee647:;
    esi = e.sr32(esp + 0x38u);
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee657u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaee657u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee671;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0xce4d38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee66au); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee66au, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee647; }
L_aee671:;
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee67du); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaee67du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee93d;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_aee686:;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0xce4cd4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee695u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee695u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee93c;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee6afu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee6afu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aee926;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee6c9u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee6c9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    eax = e.r32(eax);
    { u32 V = 0xd5d78cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee6d6u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee6d6u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    edx = e.sr32(esp + 0x20u);
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aee70e;
    eax = edx;
    esi = eax + 0x1u;
    goto L_aee6f0;
L_aee6f0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee6f0; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee707u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee707u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee70eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee70eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aee70e:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebp);
    if (zf) goto L_aee926;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee72au); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee72au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5c8a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee73eu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee73eu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aee7b6;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee755u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee755u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee75du); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); e.popchk(0xaee75du, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.wf(edi + 0x14u, st32(s0));
    edx = e.sr32(esp + 0x20u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aee78e;
    eax = edx;
    esi = eax + 0x1u;
L_aee770:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee770; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee787u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee787u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee78eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee78eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aee78e:;
    edx = e.sr32(esp + 0x14u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebp);
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_aee8d5;
    eax = edx;
    esi = eax + 0x1u;
L_aee7a8:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee7a8; }
    goto L_aee8c0;
L_aee7b6:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5d788u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee7c5u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee7c5u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aee83e;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee7dcu); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee7dcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee7e4u); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); e.popchk(0xaee7e4u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.wf(edi + 0x18u, st32(s0));
    edx = e.sr32(esp + 0x24u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aee815;
    eax = edx;
    esi = eax + 0x1u;
L_aee7f7:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee7f7; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee80eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee80eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee815u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee815u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aee815:;
    edx = e.sr32(esp + 0x14u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_aee8d5;
    eax = edx;
    esi = eax + 0x1u;
L_aee830:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee830; }
    goto L_aee8c0;
L_aee83e:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5d784u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee84du); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee84du, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aee8db;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee868u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee868u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee870u); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); e.popchk(0xaee870u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.wf(edi + 0x1cu, st32(s0));
    edx = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0x4u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_aee8a1;
    eax = edx;
    esi = eax + 0x1u;
L_aee883:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee883; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee89au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee89au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee8a1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee8a1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aee8a1:;
    edx = e.sr32(esp + 0x14u);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebp);
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_aee8d5;
    eax = edx;
    esi = eax + 0x1u;
L_aee8b7:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee8b7; }
L_aee8c0:;
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee8ceu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee8ceu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaee8d5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaee8d5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aee8d5:;
    e.sw32(esp + 0x14u, ebp);
    goto L_aee926;
L_aee8db:;
    edx = e.sr32(esp + 0x14u);
    { u32 V = 0xd5d780u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee8eau); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee8eau, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_aee918;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaee901u); CallRet r = e.call(0xaee3c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xaee901u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AtlasLine_GetToken
    ecx = e.r32(eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee909u); CallRet r = e.call(0xbfa66cu, ecx, A, 1, RET_ST0, edx); e.popchk(0xaee909u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.wf(edi + 0x20u, st32(s0));
    esp = (u32)(esp + 0x4u);
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0xaee918u); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaee918u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
L_aee918:;
    ecx = esp + 0x14u;
    e.sw8(esp + 0x34u, 0x0u);
    { e.retslot(esp - 4, 0xaee926u); CallRet r = e.call(0xaee2a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaee926u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativePooledText_Clear
L_aee926:;
    ecx = e.sr32(esp + 0x3cu);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaee934u); CallRet r = e.call(0xaf5740u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaee934u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextBuffer_ReadNormalizedLine
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aee686; }
L_aee93c:;
    ebx = e.sr32(esp); esp += 4;
L_aee93d:;
    s0 = ld(e.rf(edi + 0x14u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = s0;
    s2 = e.r64f(0xce5f90u);
    s1 = xmul<PC>(s1, s2);
    e.sw16(esp + 0x38u, cw);
    eax = (u32)e.sr16(esp + 0x38u);
    { double T = s2; s2 = s1; s1 = T; }
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x20u, eax);
    cw = e.sr16(esp + 0x20u);
    e.sw32(esp + 0x20u, (u32)fist32rc(s2, cw));
    eax = (u32)e.sr16(esp + 0x20u);
    e.w16(edi + 0x24u, (u16)eax);
    cw = e.sr16(esp + 0x38u);
    s2 = ld(e.rf(edi + 0x18u));
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.srf(esp + 0x38u));
    s3 = s2;
    s3 = xmul<PC>(s3, s1);
    e.sw16(esp + 0x38u, cw);
    eax = (u32)e.sr16(esp + 0x38u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x20u, eax);
    cw = e.sr16(esp + 0x20u);
    e.sw32(esp + 0x20u, (u32)fist32rc(s3, cw));
    ecx = (u32)e.sr16(esp + 0x20u);
    e.w16(edi + 0x26u, (u16)ecx);
    cw = e.sr16(esp + 0x38u);
    s3 = ld(e.rf(edi + 0x1cu));
    e.swf(esp + 0x38u, st32(s3));
    s3 = ld(e.srf(esp + 0x38u));
    s4 = s3;
    s4 = xmul<PC>(s4, s1);
    e.sw16(esp + 0x38u, cw);
    eax = (u32)e.sr16(esp + 0x38u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x20u, eax);
    cw = e.sr16(esp + 0x20u);
    e.sw32(esp + 0x20u, (u32)fist32rc(s4, cw));
    edx = (u32)e.sr16(esp + 0x20u);
    e.w16(edi + 0x28u, (u16)edx);
    cw = e.sr16(esp + 0x38u);
    s4 = ld(e.rf(edi + 0x20u));
    e.swf(esp + 0x38u, st32(s4));
    s4 = ld(e.srf(esp + 0x38u));
    e.sw16(esp + 0x38u, cw);
    s5 = s4;
    eax = (u32)e.sr16(esp + 0x38u);
    s5 = xmul<PC>(s5, s1);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x20u, eax);
    cw = e.sr16(esp + 0x20u);
    e.sw32(esp + 0x20u, (u32)fist32rc(s5, cw));
    eax = (u32)e.sr16(esp + 0x20u);
    e.w16(edi + 0x2au, (u16)eax);
    cw = e.sr16(esp + 0x38u);
    e.sw16(esp + 0x38u, cw);
    s2 = xsub<PC>(s4, s2);
    eax = (u32)e.sr16(esp + 0x38u);
    { double T = s3; s3 = s2; s2 = T; }
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x20u, eax);
    s3 = xmul<PC>(s3, s1);
    cw = e.sr16(esp + 0x20u);
    e.sw32(esp + 0x20u, (u32)fist32rc(s3, cw));
    ecx = (u32)e.sr16(esp + 0x20u);
    e.w16(edi + 0x2cu, (u16)ecx);
    cw = e.sr16(esp + 0x38u);
    e.sw16(esp + 0x38u, cw);
    s0 = xsub<PC>(s2, s0);
    eax = (u32)e.sr16(esp + 0x38u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x20u, eax);
    s0 = xmul<PC>(s0, s1);
    cw = e.sr16(esp + 0x20u);
    e.sw32(esp + 0x20u, (u32)fist32rc(s0, cw));
    edx = (u32)e.sr16(esp + 0x20u);
    e.w16(edi + 0x2eu, (u16)edx);
    cw = e.sr16(esp + 0x38u);
    edx = e.sr32(esp + 0xcu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, 0xffffffffu);
    if (zf) goto L_aeeaae;
    eax = edx;
    esi = eax + 0x1u;
    ebx = ebx;
L_aeea90:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_aeea90; }
    eax = (u32)(eax - esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeeaa7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeeaa7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xaeeaaeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xaeeaaeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_aeeaae:;
    ecx = e.sr32(esp + 0x28u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb13630 BSP_RendererRecords_CopyTail: 35 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b13630(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    edx = e.sr32(esp + 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x20u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.sw8(esp + 0x10u, (u8)eax);
    ecx = e.sr32(esp + 0x10u);
    e.sw8(esp + 0xcu, (u8)eax);
    eax = e.sr32(esp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb13663u); CallRet r = e.call(0xb13280u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb13663u, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererRecords_CopyForward
    esi = (u32)(esi - ebx);
    eax = 0x1b4e81b5u;
    { i64 P = (i64)(i32)eax * (i32)(esi); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 5); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    eax = eax * 0x12cu;
    esp = (u32)(esp + 0x18u);
    eax = (u32)(eax + edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace rr
