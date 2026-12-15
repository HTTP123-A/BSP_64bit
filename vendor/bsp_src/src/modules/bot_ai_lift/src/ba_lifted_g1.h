#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ba_lift.h"
namespace ba {

// 0xa185e0 BSP_AiGroup_OrderSelling: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a185e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0xa185ecu); CallRet r = e.call(0xa2be10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa185ecu, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_IsSelling
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1861d;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa185f7u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa185f7u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a18613;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(eax + 0x4u, esi);
    e.w32(eax, 0xd229b8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1860fu); CallRet r = e.call(0xa2bd00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa1860fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_SetCommand
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_a18613:;
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1861du); CallRet r = e.call(0xa2bd00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa1861du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_SetCommand
L_a1861d:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa0a280 BSP_AiDebug_WriteVsTableTo: 1378 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a0a280(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb15d5u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x464u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1c4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1au, 0x0u);
    eax = ecx;
    edx = (u32)(edx - ecx);
L_a0a2b5:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    e.w8(edx + eax, (u8)ecx);
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a2b5; }
    ecx = esp + 0x1c8u;
    edx = ecx + 0x1u;
    goto L_a0a2d0;
L_a0a2d0:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    ecx = (u32)(ecx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a2d0; }
    ecx = (u32)(ecx - edx);
    edx = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a0a303;
L_a0a2e1:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + edx + 0x1c8u));
    { u8 A = (u8)eax, B = (u8)(0x28u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a2f4;
    { u8 A = (u8)eax, B = (u8)(0x29u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a2f4;
    { u8 A = (u8)eax, B = (u8)(0x2cu); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0a2fc;
L_a0a2f4:;
    e.sw8(esp + edx + 0x1c8u, 0x20u);
L_a0a2fc:;
    edx = (u32)(edx + 0x1u);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a2e1; }
L_a0a303:;
    eax = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a0b407;
    ecx = ecx;
L_a0a310:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)(0x20u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0a337;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a310; }
    ecx = e.sr32(esp + 0x474u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a0a337:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0b407;
    edi = esp + eax + 0x1c8u;
L_a0a346:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)(0x20u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a36d;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a346; }
    ecx = e.sr32(esp + 0x474u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a0a36d:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0b407;
    e.sw8(esp + eax + 0x1c8u, 0x0u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0b407;
    goto L_a0a390;
L_a0a390:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)(0x20u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0a3b7;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a390; }
    ecx = e.sr32(esp + 0x474u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a0a3b7:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0b407;
    ebp = esp + eax + 0x1c8u;
    e.sw32(esp + 0x24u, ebp);
    ebx = ebx;
L_a0a3d0:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)(0x20u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a3e3;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a3d0; }
    goto L_a0a425;
L_a0a3e3:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0a425;
    e.sw8(esp + eax + 0x1c8u, 0x0u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0a425;
L_a0a3f6:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)(0x20u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0a407;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a3f6; }
L_a0a407:;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + eax + 0x1ccu;
    { u32 V = 0xce3954u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a41bu); CallRet r = e.call(0xbf75b3u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a41bu, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1au, (zf) ? 1 : 0);
L_a0a425:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi));
    { u8 A = (u8)eax, B = (u8)(0x30u); u8 R = (u8)(A - B); sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_a0a433;
    { u8 A = (u8)eax, B = (u8)(0x39u); u8 R = (u8)(A - B); zf = R == 0; sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_a0a433;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_a0a435;
L_a0a433:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_a0a435:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(ebp));
    { u8 A = (u8)eax, B = (u8)(0x30u); u8 R = (u8)(A - B); sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_a0a445;
    { u8 A = (u8)eax, B = (u8)(0x39u); u8 R = (u8)(A - B); zf = R == 0; sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    e.sw8(esp + 0x1bu, 0x1u);
    if ((zf||sf!=of)) goto L_a0a44a;
L_a0a445:;
    e.sw8(esp + 0x1bu, 0x0u);
L_a0a44a:;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x94u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a463u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a463u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce5880u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x484u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a482u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a482u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x94u;
    e.sw8(esp + 0x47cu, 0x2u);
    { e.retslot(esp - 4, 0xa0a496u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a496u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xb4u;
    { e.retslot(esp - 4, 0xa0a4a2u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a4a2u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b3f0;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd0u;
    { u32 V = 0xd21e94u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a4beu); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a4beu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd8u;
    { u32 V = 0xd15b38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a4d0u); CallRet r = e.call(0xbf838eu, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a4d0u, 0); eax = r.eax; edx = r.edx; }   // _fopen
    esi = eax;
    eax = 0u;
    e.sw32(esp + 0x70u, esi);
    e.sw32(esp + 0x78u, eax);
    e.sw32(esp + 0x7cu, eax);
    e.sw32(esp + 0x80u, eax);
    e.sw32(esp + 0x64u, eax);
    e.sw32(esp + 0x68u, eax);
    e.sw32(esp + 0x6cu, eax);
    e.sw32(esp + 0x28u, eax);
    e.sw32(esp + 0x2cu, eax);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe8u;
    { u32 V = 0xd21e80u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x4a4u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a517u); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a517u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xf0u;
    esp = (u32)(esp + 0x28u);
    ecx = eax + 0x1u;
L_a0a524:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a524; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a540u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a540u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a567;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a54du); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a54du, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x28u, eax);
    esp = (u32)(esp + 0x4u);
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a562u); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a562u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_a0a735;
L_a0a567:;
    eax = edi;
    edx = eax + 0x1u;
L_a0a570:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a570; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; eax = R; (void)R; }
    esi = eax;
    if (sf) goto L_a0a5b0;
    ecx = esp + 0x2c8u;
    edi = (u32)(edi - ecx);
    goto L_a0a590;
L_a0a590:;
    edx = edi + esi;
    eax = (u32)(i32)(int8_t)e.sr8(esp + edx + 0x2c8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a5a1u); CallRet r = e.call(0xbf924eu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a5a1u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; esi = R; (void)R; }
    e.sw8(esp + esi + 0x2c9u, (u8)eax);
    if (!sf) { e.tick(); goto L_a0a590; }
L_a0a5b0:;
    esi = 0u;
    goto L_a0a5c0;
L_a0a5c0:;
    ecx = e.r32(esi * 4 + 0xe0cd80u);
    eax = esp + 0x2c8u;
    edi = edi;
L_a0a5d0:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0a5f0;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a5ec;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x1u));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx + 0x1u)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0a5f0;
    eax = (u32)(eax + 0x2u);
    ecx = (u32)(ecx + 0x2u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a5d0; }
L_a0a5ec:;
    eax = 0u;
    goto L_a0a5f5;
L_a0a5f0:;
    { u32 A = eax, B = (u32)(eax); u32 C = cf ? 1 : 0; u32 R = (u32)(A - B - C); cf = (u64)A < (u64)B + C; eax = R; (void)R; }
    eax = (u32)(eax - 0xffffffffu - (cf ? 1u : 0u));
L_a0a5f5:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a606;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x61u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a5c0; }
    goto L_a0a735;
L_a0a606:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = esi;
    if ((sf!=of)) goto L_a0a735;
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xa0a619u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a619u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebp = 0u;
    e.sw8(esp + 0x47cu, 0x6u);
    e.sw32(esp + 0x20u, ebp);
L_a0a627:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a63cu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a63cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x480u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a64eu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a64eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x94u;
    e.sw8(esp + 0x47cu, 0x6u);
    { e.retslot(esp - 4, 0xa0a662u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a662u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xa0a66bu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a66bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a70d;
    { u8 A = e.sr8(esp + 0x1au), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0a6a7;
    { e.retslot(esp - 4, 0xa0a67fu); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a67fu, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    esi = e.r32(eax + ebp * 4 + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = eax + 0x4u;
    if ((sf!=of)) goto L_a0a696;
    edx = esi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a696u); CallRet r = e.call(0x437bd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a696u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClassRegistry_ResizeCache
L_a0a696:;
    eax = e.r32(edi);
    ecx = e.r32(eax + esi * 4);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xf8a0bdu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a70d;
L_a0a6a7:;
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = ebp;
    { e.retslot(esp - 4, 0xa0a6b0u); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a6b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a6bau); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a6bau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a70d;
    esi = e.sr32(esp + 0x60u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x64u);
    if (zf) goto L_a0a6eb;
    ecx = e.sr32(esp + 0x68u);
    eax = edx;
    eax = (u32)(eax - esi);
    ecx = (u32)(ecx - esi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0a6eb;
    eax = edx;
    eax = (u32)(eax + 0x4u);
    e.w32(edx, ebp);
    e.sw32(esp + 0x64u, eax);
    goto L_a0a70d;
L_a0a6eb:;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = edx;
    if ((cf||zf)) goto L_a0a6f6;
    { e.retslot(esp - 4, 0xa0a6f6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a6f6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0a6f6:;
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x60u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a70du); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a70du, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_a0a70d:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(0x100u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    if ((sf!=of)) { e.tick(); goto L_a0a627; }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x47cu, 0x5u);
    { e.retslot(esp - 4, 0xa0a731u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a731u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebp = e.sr32(esp + 0x24u);
L_a0a735:;
    { u8 A = e.sr8(esp + 0x1bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a79e;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a742u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a742u, 0); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x50u);
    edi = e.sr32(esp + 0x54u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, eax);
    if (zf) goto L_a0a779;
    edx = e.sr32(esp + 0x54u);
    ecx = edi;
    ecx = (u32)(ecx - esi);
    edx = (u32)(edx - esi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0a779;
    ecx = edi;
    ecx = (u32)(ecx + 0x4u);
    e.w32(edi, eax);
    e.sw32(esp + 0x50u, ecx);
    goto L_a0a960;
L_a0a779:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a0a782;
    { e.retslot(esp - 4, 0xa0a782u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a782u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0a782:;
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a799u); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a799u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    goto L_a0a960;
L_a0a79e:;
    eax = ebp;
    edx = eax + 0x1u;
L_a0a7a3:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a7a3; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; eax = R; (void)R; }
    esi = eax;
    if (sf) goto L_a0a7e0;
    edi = ebp;
    eax = esp + 0x2c8u;
    edi = (u32)(edi - eax);
    ecx = ecx;
L_a0a7c0:;
    ecx = edi + esi;
    edx = (u32)(i32)(int8_t)e.sr8(esp + ecx + 0x2c8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a7d1u); CallRet r = e.call(0xbf924eu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a7d1u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; esi = R; (void)R; }
    e.sw8(esp + esi + 0x2c9u, (u8)eax);
    if (!sf) { e.tick(); goto L_a0a7c0; }
L_a0a7e0:;
    esi = 0u;
    goto L_a0a7f0;
L_a0a7f0:;
    ecx = e.r32(esi * 4 + 0xe0cd80u);
    eax = esp + 0x2c8u;
    edi = edi;
L_a0a800:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0a820;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a81c;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x1u));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx + 0x1u)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0a820;
    eax = (u32)(eax + 0x2u);
    ecx = (u32)(ecx + 0x2u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a800; }
L_a0a81c:;
    eax = 0u;
    goto L_a0a825;
L_a0a820:;
    { u32 A = eax, B = (u32)(eax); u32 C = cf ? 1 : 0; u32 R = (u32)(A - B - C); cf = (u64)A < (u64)B + C; eax = R; (void)R; }
    eax = (u32)(eax - 0xffffffffu - (cf ? 1u : 0u));
L_a0a825:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a836;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x61u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0a7f0; }
    goto L_a0a960;
L_a0a836:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = esi;
    if ((sf!=of)) goto L_a0a960;
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xa0a849u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a849u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebp = 0u;
    e.sw8(esp + 0x47cu, 0x8u);
    e.sw32(esp + 0x20u, ebp);
L_a0a857:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x98u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a86cu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a86cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x480u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a87eu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a87eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x94u;
    e.sw8(esp + 0x47cu, 0x8u);
    { e.retslot(esp - 4, 0xa0a892u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a892u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xa0a89bu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a89bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a93c;
    { u8 A = e.sr8(esp + 0x1au), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0a8d6;
    { e.retslot(esp - 4, 0xa0a8afu); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a8afu, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    esi = e.r32(eax + ebp * 4 + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = eax + 0x4u;
    if ((sf!=of)) goto L_a0a8c6;
    ecx = esi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a8c6u); CallRet r = e.call(0x437bd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a8c6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClassRegistry_ResizeCache
L_a0a8c6:;
    edx = e.r32(edi);
    eax = e.r32(edx + esi * 4);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xf8a0bdu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a93c;
L_a0a8d6:;
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = ebp;
    { e.retslot(esp - 4, 0xa0a8dfu); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a8dfu, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a8e9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a8e9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a93c;
    esi = e.sr32(esp + 0x4cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x50u);
    if (zf) goto L_a0a91a;
    ecx = e.sr32(esp + 0x54u);
    eax = edx;
    eax = (u32)(eax - esi);
    ecx = (u32)(ecx - esi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0a91a;
    eax = edx;
    eax = (u32)(eax + 0x4u);
    e.w32(edx, ebp);
    e.sw32(esp + 0x50u, eax);
    goto L_a0a93c;
L_a0a91a:;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = edx;
    if ((cf||zf)) goto L_a0a925;
    { e.retslot(esp - 4, 0xa0a925u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a925u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0a925:;
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a93cu); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a93cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_a0a93c:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(0x100u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x20u, ebp);
    if ((sf!=of)) { e.tick(); goto L_a0a857; }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x47cu, 0x5u);
    { e.retslot(esp - 4, 0xa0a960u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a960u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_a0a960:;
    esi = 0u;
    e.sw32(esp + 0x20u, esi);
L_a0a966:;
    ecx = e.sr32(esp + 0x60u);
    ebx = e.sr32(esp + 0x10u);
    ebp = e.sr32(esp + 0x14u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b38a;
    eax = e.sr32(esp + 0x64u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0b38a;
    ecx = e.r32(ecx + esi * 4);
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    { e.retslot(esp - 4, 0xa0a997u); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0a997u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edi = eax;
    eax = e.r32(edi + 0x5cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if (!zf) goto L_a0a9a9;
    eax = 0xf8a728u;
L_a0a9a9:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xccu;
    { u32 V = 0xd21e6cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a9bcu); CallRet r = e.call(0xbf7a6au, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a9bcu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd4u;
    esp = (u32)(esp + 0xcu);
    edx = eax + 0x1u;
L_a0a9d0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a9d0; }
    eax = (u32)(eax - edx);
    esi = eax;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0aa7a;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0aa3b;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0aa00;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a9f9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a9f9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0aa00u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0aa00u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0aa00:;
    ebp = 0u;
    ebx = 0u;
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x10u, ebx);
L_a0aa0c:;
    eax = 0xf8a728u;
L_a0aa11:;
    edx = e.sr32(esp + 0x58u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0aa1fu); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0aa1fu, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
    ecx = edi;
    { e.retslot(esp - 4, 0xa0aa29u); CallRet r = e.call(0x951f10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0aa29u, 0); edx = r.edx; eax = r.eax; }   // 
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x1cu, esi);
    if ((zf||sf!=of)) goto L_a0aa97;
    edx = e.r32(edi + 0x134u);
    goto L_a0aa99;
L_a0aa3b:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa0aa43u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0aa43u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0aa4du); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0aa4du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_a0aa66;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0aa5fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0aa5fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0aa66u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0aa66u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0aa66:;
    ebp = edi;
    ebx = esi;
    e.w8(esi + edi, 0x0u);
    edi = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x10u, ebx);
L_a0aa7a:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a0aa0c; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0aa8du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0aa8du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    eax = ebp;
    e.tick(); goto L_a0aa11;
L_a0aa97:;
    edx = 0u;
L_a0aa99:;
    eax = 0u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x94u, edx);
    if ((sf!=of)) goto L_a0ad5c;
    ecx = esp + 0x98u;
L_a0aab1:;
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0aaba;
    e.w32(ecx, eax);
    ecx = (u32)(ecx + 0x4u);
L_a0aaba:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_a0aab1; }
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a0ad5c;
    eax = esp + 0xc8u;
    { u32 V = 0xd21e08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0aadbu); CallRet r = e.call(0xbf7a6au, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0aadbu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd0u;
    esp = (u32)(esp + 0x8u);
    e.sw8(esp + 0xfau, 0x0u);
    edx = eax + 0x1u;
L_a0aaf0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0aaf0; }
    eax = (u32)(eax - edx);
    esi = eax;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0ab63;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0ab28;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0ab1c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ab15u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ab15u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ab1cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ab1cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0ab1c:;
    ebp = 0u;
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x10u, ebp);
    goto L_a0ab79;
L_a0ab28:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa0ab30u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ab30u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0ab3au); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0ab3au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_a0ab53;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ab4cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ab4cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ab53u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ab53u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0ab53:;
    ebp = edi;
    ebx = esi;
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x10u, ebx);
    e.w8(edi + esi, 0x0u);
L_a0ab63:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0ab79;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ab76u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ab76u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0ab79:;
    ebx = 0u;
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_a0acb1;
L_a0ab85:;
    eax = e.sr32(esp + ebx * 4 + 0x94u);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0abda;
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0ab9cu); CallRet r = e.call(0x9552e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0ab9cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // class_loadout_record_009552e0
    edx = e.r32(eax + 0x4u);
    eax = e.r32(edx + 0x8u);
    ecx = e.r32(eax + 0x4u);
    edx = (edx & 0xFFFFFF00u) | (u8)(0u);
    { e.retslot(esp - 4, 0xa0abacu); CallRet r = e.call(0x443490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0abacu, 0); eax = r.eax; edx = r.edx; }   // BSP_DeviceClass_ResolveAndActivate
    esi = eax;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0abda;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x18u);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0abbdu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0abbdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0abda;
    ecx = esi;
    { e.retslot(esp - 4, 0xa0abc8u); CallRet r = e.call(0x731040u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0abc8u, 0); edx = r.edx; eax = r.eax; }   // BSP_Gun_CurrentBullet
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0abda;
    eax = e.r32(eax + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0abdf;
    eax = 0xf8a728u;
    goto L_a0abdf;
L_a0abda:;
    eax = 0xd21df8u;
L_a0abdf:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = 0xd21df0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0abf2u); CallRet r = e.call(0xbf7a6au, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0abf2u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd4u;
    esp = (u32)(esp + 0xcu);
    e.sw32(esp + 0x84u, edi);
    e.sw32(esp + 0x88u, edi);
    edx = eax + 0x1u;
    ecx = ecx;
L_a0ac10:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0ac10; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0ac2au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0ac2au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x88u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x84u);
    if (zf) goto L_a0ac51;
    edx = edi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ac4eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ac4eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0ac51:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xau);
    if (zf) goto L_a0ac85;
    ebp = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0ac70u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0ac70u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ac7eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ac7eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x20u);
    esp = (u32)(esp + 0xcu);
L_a0ac85:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0x5u);
    if (zf) goto L_a0aca4;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ac9du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ac9du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0aca4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0aca4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0aca4:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_a0ab85; }
L_a0acb1:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    e.sw32(esp + 0x7cu, eax);
    e.sw32(esp + 0x80u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0accbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0accbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x78u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x74u);
    if (zf) goto L_a0ace9;
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ace6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ace6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0ace9:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xbu);
    if (zf) goto L_a0ad1d;
    ebp = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0ad08u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0ad08u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebp);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ad16u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ad16u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x20u);
    esp = (u32)(esp + 0xcu);
L_a0ad1d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0x5u);
    if (zf) goto L_a0ad3c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ad35u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ad35u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ad3cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ad3cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0ad3c:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = ebp;
    if (!zf) goto L_a0ad47;
    eax = 0xf8a728u;
L_a0ad47:;
    ecx = e.sr32(esp + 0x58u);
    edx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0ad59u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0ad59u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
L_a0ad5c:;
    esi = 0u;
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x3cu, esi);
    e.sw8(esp + 0x47cu, 0xcu);
    e.sw32(esp + 0x28u, esi);
    goto L_a0ad80;
L_a0ad80:;
    ecx = e.sr32(esp + 0x4cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0aec4;
    eax = e.sr32(esp + 0x50u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0aec4;
    ecx = e.r32(ecx + esi * 4);
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    { e.retslot(esp - 4, 0xa0ada7u); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ada7u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    ebp = eax;
    eax = e.sr32(ebp);
    edx = e.r32(eax + 0x18u);
    esi = 0x1u;
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x48u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0adbeu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0adbeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0adcb;
    esi = 0x2u;
    e.sw32(esp + 0x44u, esi);
L_a0adcb:;
    ebx = 0u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a0aeb6;
    goto L_a0ade0;
L_a0ade0:;
    eax = esp + 0x3c8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x3ccu, 0x0u);
    e.sw32(esp + 0x400u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0ae04u); CallRet r = e.call(0xa07ab0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0ae04u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x38u);
    { u32 A = e.sr32(esp + 0x34u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_a0ae19;
    { e.retslot(esp - 4, 0xa0ae15u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ae15u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x38u);
L_a0ae19:;
    ecx = esp + 0x30u;
    edi = ecx;
    ecx = esi - 0x78u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0xb0u, esi);
    if (!(cf||zf)) goto L_a0ae33;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x34u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0ae38;
L_a0ae33:;
    { e.retslot(esp - 4, 0xa0ae38u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ae38u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0ae38:;
    esi = (u32)(esi + 0xffffff88u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a0ae45;
    { e.retslot(esp - 4, 0xa0ae45u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ae45u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0ae45:;
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0ae4eu); CallRet r = e.call(0xa02010u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0ae4eu, 0); edx = r.edx; eax = r.eax; }   // BSP_AiDebug_NameOrEmpty
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0ae55u); CallRet r = e.call(0xbf9280u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0ae55u, 0); eax = r.eax; edx = r.edx; }   // _strncpy
    ecx = e.sr32(esp + 0x28u);
    edi = 0u;
    esp = (u32)(esp + 0xcu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.w32(esi + 0x34u, ecx);
    e.w32(esi + 0x4cu, ebx);
    if ((sf!=of)) goto L_a0aea9;
    esi = (u32)(esi + 0x50u);
    goto L_a0ae70;
L_a0ae70:;
    edx = e.sr32(esp + edi * 4 + 0x94u);
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.w32(esi - 0x18u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0ae85u); CallRet r = e.call(0xa08460u, ecx, A, 2, RET_ST0, edx); e.popchk(0xa0ae85u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Ai_TargetWeight
    e.wf(esi, st32(s0));
    edx = e.sr32(ebp);
    eax = e.r32(edx + 0x1cu);
    ecx = ebp;
    { e.retslot(esp - 4, 0xa0ae91u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ae91u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xa0ae98u); CallRet r = e.call(0x9fdf30u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa0ae98u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Ai_ClassWeightForClassId
    s0 = xmul<PC>(s0, ld(e.rf(esi)));
    edi = (u32)(edi + 0x1u);
    esi = (u32)(esi + 0x4u);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.wf(esi + 0x10u, st32(s0));
    if ((zf||sf!=of)) { e.tick(); goto L_a0ae70; }
L_a0aea9:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x44u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0ade0; }
L_a0aeb6:;
    e.sw32(esp + 0x28u, (u32)(e.sr32(esp + 0x28u) + 0x1u));
    esi = e.sr32(esp + 0x28u);
    e.tick(); goto L_a0ad80;
L_a0aec4:;
    edi = e.sr32(esp + 0x38u);
    { u32 A = e.sr32(esp + 0x34u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a0aed3;
    { e.retslot(esp - 4, 0xa0aed3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0aed3u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0aed3:;
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x38u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a0aee2;
    { e.retslot(esp - 4, 0xa0aee2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0aee2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0aee2:;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    ecx = edx;
    { u32 A = ecx; u32 R = A >> 31; ecx = R; }
    ecx = (u32)(ecx + edx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0af03u); CallRet r = e.call(0xa04a10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0af03u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x38u);
    if (!zf) goto L_a0af13;
    ebp = 0u;
    goto L_a0af2a;
L_a0af13:;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    ebp = edx;
    { u32 A = ebp; u32 R = A >> 31; ebp = R; }
    ebp = (u32)(ebp + edx);
L_a0af2a:;
    ebx = 0u;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x24u, ebx);
    if ((zf||sf!=of)) goto L_a0b357;
    e.sw32(esp + 0x1cu, ebx);
L_a0af40:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0af5f;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a0af6c;
L_a0af5f:;
    { e.retslot(esp - 4, 0xa0af64u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0af64u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edi = e.sr32(esp + 0x38u);
    esi = e.sr32(esp + 0x34u);
L_a0af6c:;
    edx = e.sr32(esp + 0x1cu);
    eax = esi + edx;
    x0 = X{{e.r32(eax + 0x50u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, eax);
    eax = (u32)(eax + 0x50u);
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a23cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0xacu, eax);
    if ((cf||zf)) goto L_a0b343;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0afb0;
    edi = (u32)(edi - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(edi); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + edi);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a0afb9;
L_a0afb0:;
    { e.retslot(esp - 4, 0xa0afb5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0afb5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x34u);
L_a0afb9:;
    eax = e.sr32(esp + 0x1cu);
    esi = (u32)(esi + eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = 0xd21db8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0afd2u); CallRet r = e.call(0xbf7a6au, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0afd2u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd4u;
    esp = (u32)(esp + 0xcu);
    e.sw8(esp + 0xf0u, 0x0u);
    edx = eax + 0x1u;
L_a0afe7:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0afe7; }
    ebp = e.sr32(esp + 0x10u);
    eax = (u32)(eax - edx);
    esi = eax;
    edi = 0u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b06a;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0b027;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b01d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b016u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b016u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b01du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b01du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0b01d:;
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x10u, edi);
    goto L_a0b084;
L_a0b027:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa0b02fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b02fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b039u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b039u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_a0b056;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b04fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b04fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b056u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b056u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0b056:;
    eax = edi;
    ebp = esi;
    e.w8(edi + esi, 0x0u);
    e.sw32(esp + 0x14u, eax);
    e.sw32(esp + 0x10u, ebp);
    edi = 0u;
    goto L_a0b06e;
L_a0b06a:;
    eax = e.sr32(esp + 0x14u);
L_a0b06e:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b084;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b081u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b081u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0b084:;
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b0a9;
    ecx = e.sr32(esp + 0x38u);
    ecx = (u32)(ecx - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a0b0b2;
L_a0b0a9:;
    { e.retslot(esp - 4, 0xa0b0aeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b0aeu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x34u);
L_a0b0b2:;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = e.r32(esi + eax + 0x4cu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = 0xce5604u;
    if (zf) goto L_a0b0c7;
    eax = 0xd21db0u;
L_a0b0c7:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = 0xd21da8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b0dau); CallRet r = e.call(0xbf7a6au, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b0dau, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd4u;
    esp = (u32)(esp + 0xcu);
    e.sw32(esp + 0x7cu, edi);
    e.sw32(esp + 0x80u, edi);
    edx = eax + 0x1u;
L_a0b0f2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b0f2; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b10cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b10cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x80u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x7cu);
    if (zf) goto L_a0b130;
    edx = edi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b12du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b12du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0b130:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xdu);
    if (zf) goto L_a0b160;
    ebp = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b14fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b14fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b15du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b15du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0b160:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xcu);
    if (zf) goto L_a0b17f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b178u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b178u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b17fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b17fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0b17f:;
    eax = e.sr32(esp + 0x28u);
    ebp = 0u;
    { u32 A = e.r32(eax + 0x34u), B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x44u, 0x0u);
    if ((sf!=of)) goto L_a0b28d;
    ebx = e.sr32(esp + 0xacu);
    ecx = ecx;
L_a0b1a0:;
    s0 = ld(e.rf(ebx + 0x14u));
    esp = (u32)(esp - 0x10u);
    e.sw64f(esp + 0x8u, s0);
    ecx = esp + 0xd8u;
    s0 = ld(e.rf(ebx));
    e.sw64f(esp, s0);
    { u32 V = 0xd21d94u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xa0b1c1u); CallRet r = e.call(0xbf7a6au, ecx, A, 6, RET_EAX, edx); e.popchk(0xa0b1c1u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xe0u;
    esp = (u32)(esp + 0x18u);
    e.sw32(esp + 0x8cu, ebp);
    e.sw32(esp + 0x90u, ebp);
    edx = eax + 0x1u;
L_a0b1e0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b1e0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b1fau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b1fau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x90u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x8cu);
    if (zf) goto L_a0b221;
    edx = edi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b21eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b21eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0b221:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xeu);
    if (zf) goto L_a0b253;
    ebp = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b240u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b240u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b24eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b24eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    ebp = 0u;
L_a0b253:;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xcu);
    if (zf) goto L_a0b272;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b26bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b26bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b272u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b272u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0b272:;
    eax = e.sr32(esp + 0x44u);
    ecx = e.sr32(esp + 0x28u);
    eax = (u32)(eax + 0x1u);
    ebx = (u32)(ebx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x34u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x44u, eax);
    if ((zf||sf!=of)) { e.tick(); goto L_a0b1a0; }
L_a0b28d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw32(esp + 0x74u, ebp);
    e.sw32(esp + 0x78u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b2a2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b2a2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x70u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x6cu);
    if (zf) goto L_a0b2c0;
    edx = esi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b2bdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b2bdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0b2c0:;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xfu);
    if (zf) goto L_a0b2f2;
    ebp = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + ebp;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b2dfu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b2dfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebp);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b2edu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b2edu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    ebp = 0u;
L_a0b2f2:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xcu);
    if (zf) goto L_a0b311;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b30au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b30au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b311u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b311u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0b311:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0b31e;
    eax = 0xf8a728u;
L_a0b31e:;
    edx = e.sr32(esp + 0x58u);
    ecx = e.sr32(esp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0b330u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0b330u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x48u);
    esi = e.sr32(esp + 0x44u);
    ebx = e.sr32(esp + 0x34u);
    ebp = e.sr32(esp + 0x3cu);
    esp = (u32)(esp + 0x10u);
L_a0b343:;
    e.sw32(esp + 0x1cu, (u32)(e.sr32(esp + 0x1cu) + 0x78u));
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x24u, ebx);
    if ((sf!=of)) { e.tick(); goto L_a0af40; }
L_a0b357:;
    eax = 0u;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0x5u);
    if (zf) goto L_a0b370;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b36bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b36bu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    eax = 0u;
L_a0b370:;
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x1u));
    esi = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x34u, eax);
    e.sw32(esp + 0x38u, eax);
    e.sw32(esp + 0x3cu, eax);
    e.tick(); goto L_a0a966;
L_a0b38a:;
    edx = e.sr32(esp + 0x58u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b394u); CallRet r = e.call(0xbf8081u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b394u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0x4u);
    if (zf) goto L_a0b3b6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b3afu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b3afu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b3b6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b3b6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0b3b6:;
    eax = e.sr32(esp + 0x4cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b3c7;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b3c4u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b3c4u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a0b3c7:;
    eax = e.sr32(esp + 0x60u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x50u, edi);
    e.sw32(esp + 0x54u, edi);
    if (zf) goto L_a0b3e4;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b3e1u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b3e1u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a0b3e4:;
    e.sw32(esp + 0x60u, edi);
    e.sw32(esp + 0x64u, edi);
    e.sw32(esp + 0x68u, edi);
L_a0b3f0:;
    ecx = esp + 0xb4u;
    e.sw32(esp + 0x47cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xa0b407u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b407u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_a0b407:;
    ecx = e.sr32(esp + 0x474u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa10ec0 BSP_AiCommand_AutoMergeLeavePass: 128 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a10ec0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x58u);
    eax = e.r32(ecx + 0x4u);
    { u8 A = e.r8(eax + 0x5648u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp, ecx);
    if (zf) goto L_a11067;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ebx;
L_a10ee0:;
    eax = e.r32(ecx + 0x4u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a11063;
    ecx = e.r32(eax + 0x5640u);
    esi = e.r32(ecx);
    eax = (u32)(eax + 0x563cu);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    e.sw32(esp + 0x18u, esi);
    if (!zf) goto L_a10f0c;
    { e.retslot(esp - 4, 0xa10f0cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10f0cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a10f0c:;
    esi = e.r32(esi);
    ebp = edi;
    ebx = esi;
L_a10f12:;
    edi = e.sr32(esp + 0x10u);
    eax = e.r32(edi + 0x4u);
    esi = e.r32(eax + 0x5640u);
    eax = (u32)(eax + 0x563cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a10f2c;
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a10f31;
L_a10f2c:;
    { e.retslot(esp - 4, 0xa10f31u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10f31u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a10f31:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a11063;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a10f42;
    { e.retslot(esp - 4, 0xa10f42u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10f42u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a10f42:;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a10f4c;
    { e.retslot(esp - 4, 0xa10f4cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10f4cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a10f4c:;
    eax = e.r32(edi + 0x4u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(ebx + 0x8u);
    if (!zf) goto L_a10f62;
    edi = 0xf87574u;
    goto L_a10f8c;
L_a10f62:;
    edx = e.r32(eax + 0x5640u);
    edi = e.r32(edx);
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a10f73;
    { e.retslot(esp - 4, 0xa10f73u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10f73u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a10f73:;
    edi = e.r32(edi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a10f86;
    ecx = edi;
    { e.retslot(esp - 4, 0xa10f86u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10f86u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a10f86:;
    edi = (u32)(edi + 0xfcu);
L_a10f8c:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a10fda;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a10fa1;
    { e.retslot(esp - 4, 0xa10fa1u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10fa1u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a10fa1:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a10fbd;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa10fbbu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa10fbbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_a10fc0;
L_a10fbd:;
    eax = esi + 0x74u;
L_a10fc0:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa10fccu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa10fccu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_a10fda:;
    s0 = ld(e.rf(esi + 0xfcu));
    s0 = xsub<PC>(s0, ld(e.rf(edi)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x8u)));
    e.swf(esp + 0x24u, st32(s0));
    { e.retslot(esp - 4, 0xa10ff8u); CallRet r = e.call(0xa371a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa10ff8u, 0); eax = r.eax; edx = r.edx; }   // BSP_Ai_ActiveModeTuning
    s0 = ld(e.rf(eax + 0x20cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a1104b;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a11044;
    { e.retslot(esp - 4, 0xa11044u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa11044u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a11044:;
    ebx = e.r32(ebx);
    e.tick(); goto L_a10f12;
L_a1104b:;
    ecx = e.sr32(esp + 0x10u);
    ecx = e.r32(ecx + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa1105au); CallRet r = e.call(0xa2d9d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa1105au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiGroup_RemoveEntity
    ecx = e.sr32(esp + 0x10u);
    e.tick(); goto L_a10ee0;
L_a11063:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_a11067:;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa00800 BSP_AiCallback_FirstWord_Provisional_00a00800: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a00800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    eax = e.r32(eax);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa2dfa0 BSP_AiGroup_Construct: 155 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a2dfa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb2861u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    e.sw32(esp + 0x14u, esi);
    e.w32(esi + 0x4u, edi);
    e.w32(esi + 0x8u, edi);
    e.w32(esi + 0xcu, edi);
    e.w32(esi + 0x10u, 0xce3cd4u);
    e.w32(esi + 0x14u, edi);
    e.w32(esi + 0x18u, edi);
    e.w32(esi + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    e.w8(esi + 0x20u, 0x0u);
    e.w32(esi, 0xd23084u);
    e.w32(esi + 0x10u, 0xd2306cu);
    ebx = esi + 0x563cu;
    ecx = ebx;
    e.sw8(esp + 0x20u, 0x1u);
    e.w32(esi + 0x5624u, edi);
    e.w32(esi + 0x5630u, edi);
    e.w32(esi + 0x562cu, 0x1u);
    e.w32(esi + 0x5628u, 0xffffffffu);
    { e.retslot(esp - 4, 0xa2e024u); CallRet r = e.call(0x4c1630u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e024u, 0); eax = r.eax; edx = r.edx; }   // 
    e.w32(ebx + 0x4u, eax);
    e.w32(ebx + 0x8u, edi);
    ebx = e.sr32(esp + 0x28u);
    ecx = ebx;
    e.sw8(esp + 0x20u, 0x2u);
    { e.retslot(esp - 4, 0xa2e03au); CallRet r = e.call(0x9ffd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e03au, 0); eax = r.eax; edx = r.edx; }   // BSP_Unit_LossCountingSlot
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.w32(esi + 0x5634u, eax);
    ecx = e.r32(ebx + 0x54u);
    e.w32(esi + 0x5638u, ecx);
    if ((sf!=of)) goto L_a2e086;
    edi = eax + eax * 2;
    ebx = e.r32(edi * 4 + 0xf8a9ecu);
    eax = e.r32(ebx + 0x4u);
    edi = edi * 4 + 0xf8a9e8u;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2e073u); CallRet r = e.call(0xa16ab0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2e073u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    ebp = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e07eu); CallRet r = e.call(0xa172a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e07eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x4u, ebp);
    ecx = e.r32(ebp + 0x4u);
    e.w32(ecx, ebp);
L_a2e086:;
    eax = e.r32(esi + 0x5638u);
    edi = eax + eax * 2;
    ebp = e.r32(edi * 4 + 0xf8aa4cu);
    eax = e.r32(ebp + 0x4u);
    edi = edi * 4 + 0xf8aa48u;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x1cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2e0b2u); CallRet r = e.call(0xa16ab0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2e0b2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    ebx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e0bdu); CallRet r = e.call(0xa172a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e0bdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebp + 0x4u, ebx);
    ecx = e.r32(ebx + 0x4u);
    e.w32(ecx, ebx);
    eax = e.r32(0xf8aa70u);
    ecx = e.r32(eax + 0x4u);
    ebx = eax + 0x4u;
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf8aa6cu;
    e.sw32(esp + 0x1cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2e0e5u); CallRet r = e.call(0xa16ab0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2e0e5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf8aa6cu;
    edi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e0f3u); CallRet r = e.call(0xa172a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e0f3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx, edi);
    edx = e.r32(edi + 0x4u);
    e.w32(edx, edi);
    ecx = e.r32(esi + 0x5634u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.w8(esi + 0x5648u, 0x1u);
    if ((sf==of)) goto L_a2e124;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e112u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e112u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e15d;
    e.w32(eax + 0x4u, esi);
    e.w32(eax, 0xd22990u);
    goto L_a2e15f;
L_a2e124:;
    { e.retslot(esp - 4, 0xa2e129u); CallRet r = e.call(0x9ffe50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e129u, 0); edx = r.edx; eax = r.eax; }   // BSP_Ai_IsPartyAiEnabled
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_a2e146;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e134u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e134u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e15d;
    e.w32(eax, 0xd229e0u);
    e.w32(eax + 0x4u, esi);
    goto L_a2e15f;
L_a2e146:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e14bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e14bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e15d;
    e.w32(eax, 0xd22990u);
    e.w32(eax + 0x4u, esi);
    goto L_a2e15f;
L_a2e15d:;
    eax = 0u;
L_a2e15f:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x564cu, eax);
    eax = e.sr32(esp + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(esi + 0x5650u, x0.u[0]);
    e.w32(esi + 0x5654u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e186u); CallRet r = e.call(0xa2d8e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e186u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_AddEntity
    ecx = e.r32(0xe0e348u);
    e.w32(esi + 0x5658u, ecx);
    eax = e.r32(0xe0e348u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x3e8u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.w32(0xe0e348u, eax);
    if ((sf!=of)) goto L_a2e1b0;
    e.w32(0xe0e348u, 0x1u);
L_a2e1b0:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    e.w8(esi + 0x565cu, 0x0u);
    e.w32(esi + 0x5630u, esi);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa11ff0 BSP_AiCommand_Selling_Tick: 288 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a11ff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1aa8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x50u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, esi);
    if (zf) goto L_a1241e;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa12022u); CallRet r = e.call(0xa2c660u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12022u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_HasAirMember
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a12106;
    edi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x5640u);
    ebp = e.r32(eax);
    edi = (u32)(edi + 0x563cu);
    goto L_a12040;
L_a12040:;
    eax = e.r32(esi + 0x4u);
    esi = e.r32(eax + 0x5640u);
    eax = (u32)(eax + 0x563cu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a12057;
    { e.retslot(esp - 4, 0xa12057u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12057u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12057:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1241b;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12069;
    { e.retslot(esp - 4, 0xa12069u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12069u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12069:;
    esi = e.r32(ebp + 0x8u);
    ebx = 0u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a12085;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1207du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa1207du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a12085;
    ecx = esi;
    goto L_a12087;
L_a12085:;
    ecx = 0u;
L_a12087:;
    { u8 A = e.r8(ecx + 0x361u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a120f0;
    { u8 A = e.r8(ecx + 0x3b0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a120f0;
    x0 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw16(esp + 0x30u, (u16)ebx);
    { u32 V = 0xe08f98u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, ebx);
    e.sw8(esp + 0x34u, 0x0u);
    e.sw16(esp + 0x36u, (u16)ebx);
    e.sw32(esp + 0x48u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa120f0u); CallRet r = e.call(0x77d600u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa120f0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Entity_IssueCommand
L_a120f0:;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a120fa;
    { e.retslot(esp - 4, 0xa120fau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa120fau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a120fa:;
    ebp = e.r32(ebp);
    esi = e.sr32(esp + 0x10u);
    e.tick(); goto L_a12040;
L_a12106:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x5638u);
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x19ccu);
    ebp = e.r32(eax + 0x16cu);
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    ebx = 0u;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ecx);
    e.sw32(esp + 0x18u, x0.u[0]);
    if (zf) goto L_a1241b;
    ecx = ecx;
L_a12140:;
    esi = e.r32(ebp + 0x8u);
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = e.r32(esi + 0x54u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12203;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12160;
    ecx = esi;
    { e.retslot(esp - 4, 0xa12160u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12160u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a12160:;
    edx = e.sr32(esp + 0x10u);
    eax = e.r32(edx + 0x4u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12177;
    eax = 0xf87574u;
    goto L_a121a1;
L_a12177:;
    ecx = e.r32(eax + 0x5640u);
    edi = e.r32(ecx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12188;
    { e.retslot(esp - 4, 0xa12188u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12188u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12188:;
    edi = e.r32(edi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1219b;
    ecx = edi;
    { e.retslot(esp - 4, 0xa1219bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1219bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a1219b:;
    eax = edi + 0xfcu;
L_a121a1:;
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0xfcu)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x100u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x104u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = ld(e.srf(esp + 0x24u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a12203;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    ebx = esi;
    e.sw32(esp + 0x18u, x0.u[0]);
L_a12203:;
    ebp = e.r32(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a12140; }
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a1241b;
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12226;
    ecx = ebx;
    { e.retslot(esp - 4, 0xa12226u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12226u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a12226:;
    s0 = (double)(i32)e.r32(ebx + 0x7a0u);
    x0 = X{{e.r32(ebx + 0xfcu), 0u, 0u, 0u}};
    ebp = e.sr32(esp + 0x10u);
    eax = e.r32(ebp + 0x4u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s0 = xmul<PC>(s0, e.r64f(0xce3d40u));
    esi = ebx + 0xfcu;
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x4u), 0u, 0u, 0u}};
    e.swf(esp + 0x18u, st32(s0));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    if (!zf) goto L_a12277;
    eax = 0xf87574u;
    goto L_a122a1;
L_a12277:;
    ecx = e.r32(eax + 0x5640u);
    edi = e.r32(ecx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12288;
    { e.retslot(esp - 4, 0xa12288u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12288u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12288:;
    edi = e.r32(edi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1229b;
    ecx = edi;
    { e.retslot(esp - 4, 0xa1229bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1229bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a1229b:;
    eax = edi + 0xfcu;
L_a122a1:;
    s0 = ld(e.srf(esp + 0x28u));
    ecx = esp + 0x28u;
    s0 = xsub<PC>(s0, ld(e.rf(eax)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x30u, st32(s0));
    { e.retslot(esp - 4, 0xa122e2u); CallRet r = e.call(0x9ffc10u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa122e2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Math_HorizontalLength
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x24u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a1231f;
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12304;
    ecx = ebx;
    { e.retslot(esp - 4, 0xa12304u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12304u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a12304:;
    eax = e.r32(ebp + 0x4u);
    ecx = e.r32(eax + 0x5640u);
    edi = e.r32(ecx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12318;
    { e.retslot(esp - 4, 0xa12318u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12318u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12318:;
    ecx = e.r32(edi + 0x8u);
    edx = esi;
    goto L_a12342;
L_a1231f:;
    eax = e.r32(ebp + 0x4u);
    ecx = e.r32(eax + 0x5640u);
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12333;
    { e.retslot(esp - 4, 0xa12333u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12333u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12333:;
    ecx = e.r32(ebp + 0x4u);
    esi = e.r32(esi + 0x8u);
    { e.retslot(esp - 4, 0xa1233eu); CallRet r = e.call(0xa10c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1233eu, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_LeaderPoint
    edx = eax;
    ecx = esi;
L_a12342:;
    { e.retslot(esp - 4, 0xa12347u); CallRet r = e.call(0xa02020u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12347u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiCommand_IssueMoveToMember
    ecx = ebp;
    { e.retslot(esp - 4, 0xa1234eu); CallRet r = e.call(0xa10dc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1234eu, 0); eax = r.eax; edx = r.edx; }   // BSP_AiCommand_FollowerPass
    ecx = ebp;
    { e.retslot(esp - 4, 0xa12355u); CallRet r = e.call(0xa11070u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12355u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiCommand_FormationShapePass
    edi = e.r32(ebp + 0x4u);
    eax = e.r32(edi + 0x5640u);
    ebp = e.r32(eax);
    edi = (u32)(edi + 0x563cu);
    ebx = 0xce4974u;
    goto L_a12370;
L_a12370:;
    eax = e.sr32(esp + 0x10u);
    eax = e.r32(eax + 0x4u);
    esi = e.r32(eax + 0x5640u);
    eax = (u32)(eax + 0x563cu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1238b;
    { e.retslot(esp - 4, 0xa1238bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1238bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1238b:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1241b;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1239d;
    { e.retslot(esp - 4, 0xa1239du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1239du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1239d:;
    esi = e.r32(ebp + 0x8u);
    x0 = X{{e.r32(esi + 0x308u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_a12409;
    ecx = esi;
    { e.retslot(esp - 4, 0xa123bcu); CallRet r = e.call(0x5f98f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa123bcu, 0); eax = r.eax; edx = r.edx; }   // BSP_Unit_WithinFriendlyCaptureRadius
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a12409;
    { u32 V = 0x51u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa123cbu); CallRet r = e.call(0x75b430u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa123cbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SessionMessage_ConstructBase
    eax = 0u;
    e.sw16(esp + 0x58u, (u16)eax);
    e.sw8(esp + 0x5au, (u8)eax);
    e.sw32(esp + 0x44u, 0x1u);
    e.sw8(esp + 0x5cu, (u8)eax);
    e.sw32(esp + 0x40u, 0xcf3ba4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x74u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa123fdu); CallRet r = e.call(0x77c2a0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa123fdu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Session_RouteMessage
    e.sw32(esp + 0x68u, 0xffffffffu);
    e.sw32(esp + 0x40u, ebx);
L_a12409:;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12413;
    { e.retslot(esp - 4, 0xa12413u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12413u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12413:;
    ebp = e.r32(ebp);
    e.tick(); goto L_a12370;
L_a1241b:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_a1241e:;
    ecx = e.sr32(esp + 0x54u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa179e0 BSP_AiPartyBrain_EngagementPass: 552 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a179e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1e50u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xa4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x74u, ebx);
    e.sw32(esp + 0x78u, ebx);
    e.sw32(esp + 0x7cu, ebx);
    ecx = e.r32(esi + 0x20u);
    eax = esp + 0x70u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf88c30u);
    e.sw32(esp + 0xc4u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa17a34u); CallRet r = e.call(0x8ea0c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa17a34u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PowerUpManager_ListReadyItems
    eax = e.sr32(esp + 0x74u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a18180;
    edx = e.sr32(esp + 0x78u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); zf = R == 0; edx = R; }
    if (zf) goto L_a18177;
    eax = e.r32(esi + 0x24u);
    ecx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, ebx);
    esi = ecx;
    edx = eax + eax * 2;
    eax = edx * 4 + 0xf8aa48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw8(esp + 0xc0u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa17a83u); CallRet r = e.call(0xa17960u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa17a83u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_list_copy_construct_00a17960
    ecx = esi + esi * 2;
    edx = ecx * 4 + 0xf8aa48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw8(esp + 0xc0u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa17a9fu); CallRet r = e.call(0xa17960u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa17a9fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_list_copy_construct_00a17960
    eax = e.sr32(esp + 0x60u);
    eax = e.r32(eax);
    ecx = esp + 0x5cu;
    edi = ecx;
    e.sw8(esp + 0xbcu, 0x3u);
    e.sw32(esp + 0x68u, edi);
    ebp = eax;
L_a17ab9:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x60u);
    e.sw32(esp + 0x6cu, ebp);
    if (zf) goto L_a17acd;
    ecx = esp + 0x5cu;
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17ad2;
L_a17acd:;
    { e.retslot(esp - 4, 0xa17ad2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17ad2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17ad2:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17d20;
    edx = e.sr32(esp + 0x54u);
    eax = e.r32(edx);
    ecx = esp + 0x50u;
    ebx = ecx;
    e.sw32(esp + 0x28u, ebx);
L_a17aea:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x54u);
    e.sw32(esp + 0x2cu, eax);
    if (zf) goto L_a17afe;
    eax = esp + 0x50u;
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17b03;
L_a17afe:;
    { e.retslot(esp - 4, 0xa17b03u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17b03u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17b03:;
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17d03;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17b16;
    { e.retslot(esp - 4, 0xa17b16u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17b16u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17b16:;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17b20;
    { e.retslot(esp - 4, 0xa17b20u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17b20u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17b20:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(ebp + 0x8u);
    e.sw32(esp + 0x88u, edi);
    if (!zf) goto L_a17b33;
    { e.retslot(esp - 4, 0xa17b33u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17b33u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17b33:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17b41;
    { e.retslot(esp - 4, 0xa17b41u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17b41u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17b41:;
    { u32 A = e.r32(edi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x2cu);
    ebx = e.r32(edx + 0x8u);
    e.sw32(esp + 0x8cu, ebx);
    if (zf) goto L_a17cde;
    { u32 A = e.r32(ebx + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17cde;
    eax = e.r32(edi + 0x5634u);
    ecx = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x20u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x90u, (u8)eax);
    if (zf) goto L_a17cde;
    edx = e.r32(ebx + 0x5640u);
    esi = e.r32(edx);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17b99;
    { e.retslot(esp - 4, 0xa17b99u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17b99u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17b99:;
    ebp = e.r32(esi + 0x8u);
    { u8 A = e.sr8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17bac;
    ecx = ebp;
    { e.retslot(esp - 4, 0xa17bacu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17bacu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a17bac:;
    { u32 A = e.r32(edi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17bbc;
    eax = 0xf87574u;
    goto L_a17be6;
L_a17bbc:;
    eax = e.r32(edi + 0x5640u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17bcd;
    { e.retslot(esp - 4, 0xa17bcdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17bcdu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17bcd:;
    esi = e.r32(esi + 0x8u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17be0;
    ecx = esi;
    { e.retslot(esp - 4, 0xa17be0u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17be0u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a17be0:;
    eax = esi + 0xfcu;
L_a17be6:;
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.srf(ebp + 0xfcu)));
    e.swf(esp + 0xa4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.srf(ebp + 0x104u)));
    e.swf(esp + 0xacu, st32(s0));
    s0 = ld(e.srf(esp + 0xacu));
    s1 = ld(e.srf(esp + 0xa4u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x94u, st32(s0));
    s0 = ld(e.rf(0xd22cb8u));
    s1 = ld(e.srf(esp + 0x94u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a17cde;
    ecx = edi;
    { e.retslot(esp - 4, 0xa17c40u); CallRet r = e.call(0xa2c4c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa17c40u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiGroup_TotalLeaderWeight
    e.swf(esp + 0x98u, st32(s0));
    s0 = ld(e.srf(esp + 0x98u));
    s1 = e.r64f(0xcf3f20u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a17cde;
    ecx = ebx;
    { e.retslot(esp - 4, 0xa17c65u); CallRet r = e.call(0xa2c4c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa17c65u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiGroup_TotalLeaderWeight
    e.swf(esp + 0x9cu, st32(s0));
    s0 = ld(e.srf(esp + 0x9cu));
    s1 = ld(e.srf(esp + 0x98u));
    s2 = s1;
    s3 = e.r64f(0xd7a280u);
    s2 = xmul<PC>(s2, s3);
    { double T = s3; s3 = s2; s2 = T; }
    { double A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a17cd8;
    s2 = xmul<PC>(s2, s0);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a17cdc;
    x0 = X{{e.r32(0xd22cb4u), 0u, 0u, 0u}};
    e.sw64f(esp + 0x80u, s0);
    edx = esp + 0x94u;
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, x0.u[0]);
    { e.retslot(esp - 4, 0xa17cb7u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa17cb7u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    s0 = xdiv<PC>(e.sr64f(esp + 0x80u), s0);
    ecx = esp + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.swf(esp + 0xa4u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa17cd6u); CallRet r = e.call(0xa17880u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa17cd6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_vector_push_back_00a17880
    goto L_a17cde;
L_a17cd8:;
    s0 = s2;
L_a17cdc:;
L_a17cde:;
    esi = e.sr32(esp + 0x2cu);
    edx = e.sr32(esp + 0x28u);
    { u32 A = esi, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17cf0;
    { e.retslot(esp - 4, 0xa17cf0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17cf0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17cf0:;
    eax = e.r32(esi);
    ebp = e.sr32(esp + 0x6cu);
    ebx = e.sr32(esp + 0x28u);
    edi = e.sr32(esp + 0x68u);
    e.tick(); goto L_a17aea;
L_a17d03:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17d0c;
    { e.retslot(esp - 4, 0xa17d0cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17d0cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17d0c:;
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17d16;
    { e.retslot(esp - 4, 0xa17d16u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17d16u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17d16:;
    ebp = e.sr32(ebp);
    ebx = 0u;
    e.tick(); goto L_a17ab9;
L_a17d20:;
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17d43;
    ecx = e.sr32(esp + 0x48u);
    ecx = (u32)(ecx - eax);
    eax = 0x92492493u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    ecx = edx;
    { u32 A = ecx; u32 R = A >> 31; ecx = R; }
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A + B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_a17d5a;
L_a17d43:;
    ecx = esp + 0x50u;
    { e.retslot(esp - 4, 0xa17d4cu); CallRet r = e.call(0xa16b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17d4cu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = esp + 0x5cu;
    { e.retslot(esp - 4, 0xa17d55u); CallRet r = e.call(0xa16b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17d55u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_a18152;
L_a17d5a:;
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = 0u;
    e.sw32(esp + 0x68u, ebx);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x3cu, ecx);
L_a17d74:;
    edx = e.sr32(esp + 0x74u);
    { u32 A = edx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a180ad;
    eax = e.sr32(esp + 0x78u);
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a180ad;
    eax = e.sr32(esp + 0x3cu);
    eax = e.r32(edx + eax * 4);
    ebx = e.r32(eax + 0x4u);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, eax);
    eax = e.r32(ebx + 0x8u);
    esi = 0u;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x24u, esi);
    e.sw32(esp + 0x18u, ebx);
    if (!zf) goto L_a17f3e;
    edi = 0u;
L_a17dc0:;
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x20u, esi);
    if (zf) goto L_a17f6e;
    ecx = e.sr32(esp + 0x48u);
    ecx = (u32)(ecx - eax);
    eax = 0x92492493u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a17f6e;
    ecx = e.sr32(esp + 0x44u);
    eax = e.r32(ebx + 0x84u);
    edi = (u32)(edi + ecx);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17e96;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5640u);
    esi = e.r32(edx);
    eax = (u32)(eax + 0x563cu);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17e22;
    { e.retslot(esp - 4, 0xa17e22u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17e22u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17e22:;
    ecx = e.r32(esi + 0x8u);
    edx = ebx;
    { e.retslot(esp - 4, 0xa17e2cu); CallRet r = e.call(0x8e35f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17e2cu, 0); eax = r.eax; edx = r.edx; }   // BSP_PowerupClass_ScopeAcceptsUnit
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a17f27;
    ecx = e.r32(edi + 0x4u);
    edx = ebx;
    { e.retslot(esp - 4, 0xa17e3eu); CallRet r = e.call(0xa0f680u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa17e3eu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiPartyBrain_CandidateAttackValue
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x18u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a17f27;
    edi = e.r32(edi);
    eax = e.r32(edi + 0x5640u);
    esi = e.r32(eax);
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    edi = (u32)(edi + 0x563cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, x0.u[0]);
    if (!zf) goto L_a17e7c;
    { e.retslot(esp - 4, 0xa17e7cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17e7cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17e7c:;
    ecx = e.r32(esi + 0x8u);
    esi = e.sr32(esp + 0x20u);
    edi = e.sr32(esp + 0x30u);
    esi = (u32)(esi + 0x1u);
    e.sw32(esp + 0x24u, ecx);
    edi = (u32)(edi + 0x1cu);
    e.tick(); goto L_a17dc0;
L_a17e96:;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17f2b;
    esi = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x5640u);
    ebp = e.r32(edx);
    esi = (u32)(esi + 0x563cu);
L_a17eb0:;
    eax = e.r32(edi + 0x4u);
    ebx = e.r32(eax + 0x5640u);
    eax = (u32)(eax + 0x563cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17ec7;
    { e.retslot(esp - 4, 0xa17ec7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17ec7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17ec7:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17f27;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17ed5;
    { e.retslot(esp - 4, 0xa17ed5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17ed5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17ed5:;
    ebx = e.sr32(ebp + 0x8u);
    edx = e.sr32(esp + 0x18u);
    ecx = ebx;
    { e.retslot(esp - 4, 0xa17ee3u); CallRet r = e.call(0x8e35f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17ee3u, 0); eax = r.eax; edx = r.edx; }   // BSP_PowerupClass_ScopeAcceptsUnit
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17ef6;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17ef1;
    { e.retslot(esp - 4, 0xa17ef1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa17ef1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a17ef1:;
    ebp = e.sr32(ebp);
    e.tick(); goto L_a17eb0;
L_a17ef6:;
    edx = e.sr32(esp + 0x18u);
    ecx = e.r32(edi + 0x4u);
    { e.retslot(esp - 4, 0xa17f02u); CallRet r = e.call(0xa0f680u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa17f02u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiPartyBrain_CandidateAttackValue
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x18u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a17f27;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x24u, ebx);
L_a17f27:;
    ebx = e.sr32(esp + 0x18u);
L_a17f2b:;
    esi = e.sr32(esp + 0x20u);
    edi = e.sr32(esp + 0x30u);
    esi = (u32)(esi + 0x1u);
    edi = (u32)(edi + 0x1cu);
    e.tick(); goto L_a17dc0;
L_a17f3e:;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17f6e;
    eax = e.r32(ebx + 0x84u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17fc3;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a17fc3;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a17fae;
    eax = e.sr32(esp + 0x38u);
    ecx = e.r32(eax + 0x20u);
    edx = ebx;
    { e.retslot(esp - 4, 0xa17f66u); CallRet r = e.call(0xa04860u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa17f66u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiPowerup_ScoreForSide
L_a17f66:;
    e.swf(esp + 0x14u, st32(s0));
    e.sw32(esp + 0x24u, esi);
L_a17f6e:;
    s0 = ld(e.srf(esp + 0x80u));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a17f9e;
    edx = e.sr32(esp + 0x28u);
    eax = e.sr32(esp + 0x24u);
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x68u, edx);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x34u, eax);
L_a17f9e:;
    e.sw32(esp + 0x3cu, (u32)(e.sr32(esp + 0x3cu) + 0x1u));
    ecx = e.sr32(esp + 0x3cu);
    ebx = 0u;
    e.tick(); goto L_a17d74;
L_a17fae:;
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a17f6e; }
    ecx = e.sr32(esp + 0x38u);
    ecx = e.r32(ecx + 0x24u);
    edx = ebx;
    { e.retslot(esp - 4, 0xa17fc1u); CallRet r = e.call(0xa04910u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa17fc1u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiPowerup_ScoreForTeam
    e.tick(); goto L_a17f66;
L_a17fc3:;
    e.sw32(esp + 0x1cu, esi);
    e.sw32(esp + 0x20u, esi);
    goto L_a17fd0;
L_a17fd0:;
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a17f6e; }
    ecx = e.sr32(esp + 0x48u);
    ecx = (u32)(ecx - eax);
    eax = 0x92492493u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 4); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) { e.tick(); goto L_a17f6e; }
    edx = e.sr32(esp + 0x20u);
    eax = e.sr32(esp + 0x44u);
    edx = (u32)(edx + eax);
    { u32 A = e.r32(ebx + 0x84u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, edx);
    if (!zf) goto L_a18016;
    ecx = edx;
    ebp = e.r32(ecx);
    goto L_a1801d;
L_a18016:;
    edx = e.sr32(esp + 0x18u);
    ebp = e.r32(edx + 0x4u);
L_a1801d:;
    eax = e.sr32(ebp + 0x5640u);
    edi = e.r32(eax);
    ebp = (u32)(ebp + 0x563cu);
    goto L_a18030;
L_a18030:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(ebp + 0x4u);
    if (zf) goto L_a1803c;
    { e.retslot(esp - 4, 0xa1803cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1803cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1803c:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1809a;
    { u32 A = edi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1804a;
    { e.retslot(esp - 4, 0xa1804au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1804au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1804a:;
    esi = e.r32(edi + 0x8u);
    edx = ebx;
    ecx = esi;
    { e.retslot(esp - 4, 0xa18056u); CallRet r = e.call(0x8e35f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa18056u, 0); eax = r.eax; edx = r.edx; }   // BSP_PowerupClass_ScopeAcceptsUnit
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a1808c;
    edx = ebx;
    ecx = esi;
    { e.retslot(esp - 4, 0xa18063u); CallRet r = e.call(0xa046c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa18063u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiPowerup_ScoreForUnit
    ecx = e.sr32(esp + 0x18u);
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0x18u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x30u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a1808c;
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x24u, esi);
L_a1808c:;
    { u32 A = edi, B = (u32)(e.sr32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a18096;
    { e.retslot(esp - 4, 0xa18096u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa18096u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a18096:;
    edi = e.r32(edi);
    e.tick(); goto L_a18030;
L_a1809a:;
    e.sw32(esp + 0x1cu, (u32)(e.sr32(esp + 0x1cu) + 0x1u));
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x1cu));
    esi = e.sr32(esp + 0x1cu);
    e.tick(); goto L_a17fd0;
L_a180ad:;
    eax = e.sr32(esp + 0x68u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a180ce;
    ecx = e.sr32(esp + 0x34u);
    edx = e.sr32(esp + 0x38u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf88c30u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa180ceu); CallRet r = e.call(0x8eada0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa180ceu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PowerUpManager_UseItem
L_a180ce:;
    ecx = e.sr32(esp + 0x54u);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.sr32(esp + 0x54u);
    e.w32(ecx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x58u, ebx);
    if (zf) goto L_a18105;
L_a180f0:;
    esi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa180f8u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa180f8u, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x58u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) { e.tick(); goto L_a180f0; }
L_a18105:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1810bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa1810bu, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x64u);
    e.sw32(esp + 0x58u, ebx);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.sr32(esp + 0x64u);
    e.w32(ecx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x64u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x64u, ebx);
    if (zf) goto L_a18145;
    ecx = ecx;
L_a18130:;
    esi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa18138u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa18138u, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x64u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) { e.tick(); goto L_a18130; }
L_a18145:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1814bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa1814bu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x60u, ebx);
L_a18152:;
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a18163;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa18160u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa18160u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a18163:;
    eax = e.sr32(esp + 0x74u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, ebx);
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x44u, ebx);
    if (zf) goto L_a18180;
L_a18177:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1817du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa1817du, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a18180:;
    ecx = e.sr32(esp + 0xb4u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9cced0 BSP_BotApproachStrafe_UpdateRange: 104 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9cced0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x58u;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ccee6u); CallRet r = e.call(0x9fada0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ccee6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_Update
    s0 = ld(e.rf(esi + 0x44u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(esi + 0x44u, st32(s1));
    s1 = ld(e.rf(esi + 0xd0u));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_9ccf9f;
    s1 = xsub<PC>(ld(e.rf(esi + 0xccu)), s1);
    s0 = xadd<PC>(s0, s1);
    e.wf(esi + 0xd0u, st32(s0));
    eax = e.r32(esi + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = eax;
    if (!zf) goto L_9ccf28;
    ecx = e.r32(esi + 0x70u);
L_9ccf28:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9cd015;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ccf37;
    eax = e.r32(esi + 0x70u);
L_9ccf37:;
    { u8 A = e.r8(eax + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cd015;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ccf56;
    ecx = edi;
    { e.retslot(esp - 4, 0x9ccf56u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ccf56u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9ccf56:;
    eax = e.r32(esi);
    s0 = ld(e.rf(edi + 0x100u));
    edx = e.r32(eax);
    e.sw64f(esp + 0xcu, s0);
    ebx = e.r32(esi + 0x8u);
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ccf70u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ccf70u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xsub<PC>(e.sr64f(esp + 0xcu), s0);
    ecx = esi;
    s0 = xdiv<PC>(s0, ld(e.rf(esi + 0x30u)));
    s1 = ld(e.rf(ebx + 0x188u));
    s1 = xadd<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    { e.retslot(esp - 4, 0x9ccf8fu); CallRet r = e.call(0x9ca310u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ccf8fu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotApproachStrafe_TargetNotBomberKind
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_9ccfae;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_9ccfb6;
L_9ccf9f:;
    s0 = xsub<PC>(s0, s1);
    e.wf(esi + 0xd0u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9ccfae:;
    x0 = X{{e.r32(0xd06874u), 0u, 0u, 0u}};
L_9ccfb6:;
    e.sw32(esp + 0x4u, x0.u[0]);
    { e.retslot(esp - 4, 0x9ccfc1u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ccfc1u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x658u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9ccfe9;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
L_9ccfe9:;
    ecx = esi;
    { e.retslot(esp - 4, 0x9ccff0u); CallRet r = e.call(0x9cad00u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9ccff0u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotApproachStrafe_HorizontalDistanceToAim
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9cd009;
    eax = 0x1u;
    e.w8(esi + 0x50u, (u8)eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9cd009:;
    eax = 0u;
    e.w8(esi + 0x50u, (u8)eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9cd015:;
    e.w8(esi + 0x50u, 0x0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa09810 BSP_AiDebug_WriteVsTable: 778 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a09810(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1526u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1e4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd15b38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d84u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09846u); CallRet r = e.call(0xbf838eu, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09846u, 0); eax = r.eax; edx = r.edx; }   // _fopen
    ecx = e.r32(esi);
    ebp = eax;
    eax = e.r32(esi + 0x4u);
    ebx = 0u;
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, ebp);
    if (!zf) goto L_a0985f;
    eax = 0xf8a728u;
L_a0985f:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa09869u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa09869u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d80u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xa09878u); CallRet r = e.call(0xbfb08bu, ecx, A, 8, RET_EAX, edx); e.popchk(0xa09878u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x20u);
    e.sw32(esp + 0x9cu, ebx);
    e.sw32(esp + 0xa0u, ebx);
    e.sw32(esp + 0xa4u, ebx);
    e.sw32(esp + 0x1fcu, ebx);
    e.sw32(esp + 0xacu, ebx);
    e.sw32(esp + 0xb0u, ebx);
    e.sw32(esp + 0xb4u, ebx);
    e.sw32(esp + 0x90u, ebx);
    e.sw32(esp + 0x94u, ebx);
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xa0u;
    ecx = esi;
    e.sw8(esp + 0x204u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa098e0u); CallRet r = e.call(0xa06840u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa098e0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiDebug_ParseClassEquipmentList
    eax = e.sr32(esp + 0x94u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a098f0;
    eax = 0xf8a728u;
L_a098f0:;
    edx = e.sr32(esp + 0x90u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa09901u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa09901u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xa09910u); CallRet r = e.call(0xbfb08bu, ecx, A, 8, RET_EAX, edx); e.popchk(0xa09910u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x20u);
    e.sw32(esp + 0x58u, ebx);
    e.sw32(esp + 0x5cu, ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x204u, 0x3u);
    e.sw32(esp + 0x4cu, ebx);
    e.sw32(esp + 0x50u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09938u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09938u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x48u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x44u);
    if (zf) goto L_a09956;
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d74u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09953u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09953u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09956:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x4u);
    if (zf) goto L_a0997d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0996eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0996eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x5cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0997au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0997au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0997d:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x3u);
    if (zf) goto L_a0999c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09995u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09995u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0999cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0999cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0999c:;
    esi = 0u;
    e.sw32(esp + 0x4cu, esi);
    goto L_a099b0;
L_a099b0:;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a09d48;
    eax = e.sr32(esp + 0xa0u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a09d48;
    eax = e.sr32(esp + 0xacu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.r32(ecx + esi * 4);
    e.sw32(esp + 0x74u, ebp);
    if (zf) goto L_a099f5;
    ecx = e.sr32(esp + 0xb0u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a09a01;
L_a099f5:;
    { e.retslot(esp - 4, 0xa099fau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa099fau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0xacu);
L_a09a01:;
    edx = e.sr32(esp + 0x4cu);
    ebx = e.r32(eax + edx * 4);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc8u;
    { u32 V = 0xd21d6cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa09a1cu); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa09a1cu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    esp = (u32)(esp + 0x10u);
    eax = 0u;
    e.sw32(esp + 0x78u, eax);
    e.sw32(esp + 0x7cu, eax);
    eax = esp + 0xc0u;
    edx = eax + 0x1u;
L_a09a33:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a09a33; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09a4du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09a4du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x7cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x78u);
    if (zf) goto L_a09a6e;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09a6bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09a6bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09a6e:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x5u);
    if (zf) goto L_a09aa5;
    ebp = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + ebp;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09a8du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09a8du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x5cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09a9bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09a9bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x80u);
    esp = (u32)(esp + 0xcu);
L_a09aa5:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x3u);
    if (zf) goto L_a09ac4;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09abdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09abdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09ac4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09ac4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09ac4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw32(esp + 0x6cu, edi);
    e.sw32(esp + 0x70u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09adbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09adbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x68u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a09af9;
    edx = e.sr32(esp + 0x64u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09af6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09af6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09af9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x204u, 0x6u);
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x50u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09b16u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09b16u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a09b34;
    ecx = e.sr32(esp + 0x44u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d68u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09b31u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09b31u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09b34:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = ebp;
    e.sw8(esp + 0x200u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa09b46u); CallRet r = e.call(0x964790u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa09b46u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edx = eax;
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa09b54u); CallRet r = e.call(0xa04050u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa09b54u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiDebug_DescribeClass
    esi = eax;
    eax = esp + 0xc0u;
    e.sw8(esp + 0x1fcu, 0x8u);
    e.sw32(esp + 0x6cu, edi);
    e.sw32(esp + 0x70u, edi);
    ecx = eax + 0x1u;
L_a09b70:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a09b70; }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09b87u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09b87u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x70u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x6cu);
    if (zf) goto L_a09ba8;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09ba5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09ba5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09ba8:;
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw8(esp + 0x204u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09bc6u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09bc6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x204u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09bdeu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09bdeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x204u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09bf7u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09bf7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x84u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0xdu);
    if (zf) goto L_a09c24;
    ecx = e.sr32(esp + 0x80u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c1du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c1du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c24u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c24u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09c24:;
    ecx = e.sr32(esp + 0x8cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0xeu);
    if (zf) goto L_a09c51;
    eax = e.sr32(esp + 0x88u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c4au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c4au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c51u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c51u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09c51:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0xfu);
    if (zf) goto L_a09c70;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c69u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c69u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c70u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c70u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09c70:;
    ecx = e.sr32(esp + 0xbcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x10u);
    if (zf) goto L_a09c9d;
    eax = e.sr32(esp + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c96u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c96u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09c9du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09c9du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09c9d:;
    ecx = e.sr32(esp + 0x48u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x11u);
    if (zf) goto L_a09cc4;
    eax = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09cbdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09cbdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09cc4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09cc4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09cc4:;
    ecx = e.sr32(esp + 0x68u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x12u);
    if (zf) goto L_a09ceb;
    eax = e.sr32(esp + 0x64u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09ce4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09ce4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09cebu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09cebu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09ceb:;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a09cf8;
    eax = 0xf8a728u;
L_a09cf8:;
    edx = e.sr32(esp + 0x60u);
    ecx = e.sr32(esp + 0x50u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa09d0au); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa09d0au, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.sr32(esp + 0x64u);
    esp = (u32)(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x3u);
    if (zf) goto L_a09d34;
    ecx = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09d2du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09d2du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09d34u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09d34u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09d34:;
    e.sw32(esp + 0x4cu, (u32)(e.sr32(esp + 0x4cu) + 0x1u));
    ebp = e.sr32(esp + 0x60u);
    esi = e.sr32(esp + 0x4cu);
    ebx = 0u;
    e.tick(); goto L_a099b0;
L_a09d48:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    e.sw32(esp + 0x58u, ebx);
    e.sw32(esp + 0x5cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09d5du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09d5du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x54u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x50u);
    if (zf) goto L_a09d7b;
    edx = esi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09d78u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09d78u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09d7b:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x13u);
    if (zf) goto L_a09db1;
    ebp = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + ebp;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09d9au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09d9au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x5cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebp);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09da8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09da8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x6cu);
    esp = (u32)(esp + 0xcu);
    ebx = 0u;
L_a09db1:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x3u);
    if (zf) goto L_a09dd0;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09dc9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09dc9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09dd0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09dd0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09dd0:;
    eax = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a09ddd;
    eax = 0xf8a728u;
L_a09ddd:;
    edx = e.sr32(esp + 0x58u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa09debu); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa09debu, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
    edi = 0u;
    e.sw32(esp + 0x6cu, edi);
    goto L_a09e00;
L_a09e00:;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a1cf;
    eax = e.sr32(esp + 0xa0u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0a1cf;
    eax = e.sr32(esp + 0xacu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(ecx + edi * 4);
    if (zf) goto L_a09e41;
    ecx = e.sr32(esp + 0xb0u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a09e4d;
L_a09e41:;
    { e.retslot(esp - 4, 0xa09e46u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa09e46u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0xacu);
L_a09e4d:;
    edi = e.r32(eax + edi * 4);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc8u;
    { u32 V = 0xd21d6cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x84u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa09e6bu); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa09e6bu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd0u;
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    edx = eax + 0x1u;
L_a09e80:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a09e80; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09e97u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09e97u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a09eb8;
    ecx = e.sr32(esp + 0x44u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09eb5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09eb5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09eb8:;
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = esi;
    e.sw8(esp + 0x1fcu, 0x14u);
    { e.retslot(esp - 4, 0xa09ec9u); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa09ec9u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    esi = 0u;
    e.sw32(esp + 0x64u, eax);
    e.sw32(esp + 0x78u, esi);
    goto L_a09ee0;
L_a09ee0:;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a0e4;
    eax = e.sr32(esp + 0xa0u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0a0e4;
    ecx = e.r32(ecx + esi * 4);
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    { e.retslot(esp - 4, 0xa09f0du); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa09f0du, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    ecx = e.sr32(esp + 0x64u);
    ebx = 0u;
    ebp = eax;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09f1eu); CallRet r = e.call(0xa08460u, ecx, A, 2, RET_ST0, edx); e.popchk(0xa09f1eu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Ai_TargetWeight
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    eax = esp + 0xc8u;
    { u32 V = 0xd21d60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa09f3eu); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa09f3eu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd0u;
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x50u, ebx);
    e.sw32(esp + 0x54u, ebx);
    ecx = eax + 0x1u;
L_a09f53:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a09f53; }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09f6au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09f6au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x54u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x50u);
    if (zf) goto L_a09f8b;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09f88u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09f88u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a09f8b:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x15u);
    if (zf) goto L_a09fbd;
    ebx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + ebx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa09faau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa09faau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x48u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09fb8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09fb8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    ebx = 0u;
L_a09fbd:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x14u);
    if (zf) goto L_a09fdc;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09fd5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09fd5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa09fdcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa09fdcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a09fdc:;
    edx = e.sr32(ebp);
    eax = e.r32(edx + 0x18u);
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa09fe8u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa09fe8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a0d0;
    edx = e.sr32(esp + 0x74u);
    ecx = e.sr32(esp + 0x64u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a000u); CallRet r = e.call(0xa08460u, ecx, A, 2, RET_ST0, edx); e.popchk(0xa0a000u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Ai_TargetWeight
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    ecx = esp + 0xc8u;
    { u32 V = 0xd21d60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a020u); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a020u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd0u;
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x88u, ebx);
    e.sw32(esp + 0x8cu, ebx);
    edx = eax + 0x1u;
    goto L_a0a040;
L_a0a040:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0a040; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a05au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a05au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x8cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x88u);
    if (zf) goto L_a0a081;
    edx = edi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xc4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a07eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a07eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0a081:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x16u);
    if (zf) goto L_a0a0b1;
    ebp = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a0a0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a0a0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x48u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a0aeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a0aeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0a0b1:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x14u);
    if (zf) goto L_a0a0d0;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a0c9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a0c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a0d0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a0d0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0a0d0:;
    e.sw32(esp + 0x78u, (u32)(e.sr32(esp + 0x78u) + 0x1u));
    edi = e.sr32(esp + 0x74u);
    esi = e.sr32(esp + 0x78u);
    ebx = 0u;
    e.tick(); goto L_a09ee0;
L_a0a0e4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    e.sw32(esp + 0x88u, ebx);
    e.sw32(esp + 0x8cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a102u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a102u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x84u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x80u);
    if (zf) goto L_a0a126;
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a123u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a123u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0a126:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x17u);
    if (zf) goto L_a0a159;
    ebp = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0a145u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0a145u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x48u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = ebx + ebp;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a154u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a154u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    goto L_a0a15d;
L_a0a159:;
    ebx = e.sr32(esp + 0x48u);
L_a0a15d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x14u);
    if (zf) goto L_a0a17c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a175u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a175u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a17cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a17cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0a17c:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = ebx;
    if (!zf) goto L_a0a187;
    eax = 0xf8a728u;
L_a0a187:;
    ecx = e.sr32(esp + 0x60u);
    esi = e.sr32(esp + 0x44u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0a199u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0a199u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x3u);
    if (zf) goto L_a0a1bb;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a1b4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a1b4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a1bbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a1bbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0a1bb:;
    e.sw32(esp + 0x6cu, (u32)(e.sr32(esp + 0x6cu) + 0x1u));
    edi = e.sr32(esp + 0x6cu);
    ebp = e.sr32(esp + 0x60u);
    ebx = 0u;
    e.tick(); goto L_a09e00;
L_a0a1cf:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a1d5u); CallRet r = e.call(0xbf8081u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a1d5u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x60u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x2u);
    if (zf) goto L_a0a1ff;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a1f8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a1f8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a1ffu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a1ffu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0a1ff:;
    eax = e.sr32(esp + 0x94u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1fcu, 0x1u);
    if (zf) goto L_a0a22c;
    edx = e.sr32(esp + 0x90u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a225u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a225u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0a22cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0a22cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0a22c:;
    eax = e.sr32(esp + 0xacu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0a240;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a23du); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a23du, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a0a240:;
    eax = e.sr32(esp + 0x9cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xacu, ebx);
    e.sw32(esp + 0xb0u, ebx);
    e.sw32(esp + 0xb4u, ebx);
    if (zf) goto L_a0a269;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0a266u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0a266u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a0a269:;
    ecx = e.sr32(esp + 0x1f4u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa14dd0 BSP_AiCommand_CautiousApproachPass: 331 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a14dd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1ccbu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x100u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x118u);
    eax = e.r32(esi + 0x5640u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = ecx;
    e.sw32(esp + 0x20u, ebx);
    if (!zf) goto L_a14e0c;
    { e.retslot(esp - 4, 0xa14e0cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e0cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a14e0c:;
    ecx = e.r32(edi + 0x8u);
    { e.retslot(esp - 4, 0xa14e14u); CallRet r = e.call(0x9fe080u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e14u, 0); eax = r.eax; edx = r.edx; }   // BSP_Entity_IsGroupableCombatant
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a1528e;
    eax = e.r32(esi + 0x5640u);
    edi = e.r32(eax);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a14e2d;
    { e.retslot(esp - 4, 0xa14e2du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e2du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a14e2d:;
    ecx = e.r32(edi + 0x8u);
    { e.retslot(esp - 4, 0xa14e35u); CallRet r = e.call(0x778860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e35u, 0); eax = r.eax; edx = r.edx; }   // BSP_Unit_DirectorPathObject0
    edi = eax;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x4u);
    ecx = edi;
    e.sw32(esp + 0x30u, edi);
    { e.retslot(esp - 4, 0xa14e44u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e44u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a1526e;
    { u32 A = e.r32(ebx + 0x8u), B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_a1526e;
    eax = e.r32(edi);
    edx = e.r32(eax + 0xcu);
    ecx = edi;
    { e.retslot(esp - 4, 0xa14e5fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e5fu, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a14e66;
    e.w8(ebx + 0x4u, (u8)eax);
L_a14e66:;
    { u8 A = e.r8(ebx + 0x4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a14e7d;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x10u);
    ecx = edi;
    { e.retslot(esp - 4, 0xa14e75u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e75u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a1528e;
L_a14e7d:;
    eax = e.r32(edi);
    edx = e.r32(eax + 0xcu);
    ecx = edi;
    { e.retslot(esp - 4, 0xa14e86u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14e86u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a14eb5;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa14e98u); CallRet r = e.call(0x4f1830u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa14e98u, 0); edx = r.edx; eax = r.eax; }   // BSP_CommandTarget_InitializeRawStorage
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xe08f08u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa14ea5u); CallRet r = e.call(0xa10c00u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa14ea5u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa14eacu); CallRet r = e.call(0x77d600u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa14eacu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Entity_IssueCommand
    e.w8(ebx + 0x4u, 0x0u);
    goto L_a1528e;
L_a14eb5:;
    eax = e.r32(esi + 0x5638u);
    ecx = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x60u, ecx);
    ecx = esi;
    { e.retslot(esp - 4, 0xa14eceu); CallRet r = e.call(0xa10c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa14eceu, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_LeaderPoint
    ebp = e.sr32(esp + 0x124u);
    s0 = ld(e.rf(ebp));
    esi = eax;
    s0 = xsub<PC>(s0, ld(e.rf(esi)));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd8u;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(ebp + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(ebp + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x9cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0xa0u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0xa4u, st32(s0));
    s0 = ld(e.rf(0xce3c64u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa14f2du); CallRet r = e.call(0x42b490u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa14f2du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix_SetRotationYNegated
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x9cu;
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa14f3eu); CallRet r = e.call(0x439820u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa14f3eu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformProjectPoint
    eax = e.r32(ebx + 0x8u);
    e.sw32(esp + 0x10u, eax);
    eax = (u32)(eax + 0xffffffffu);
    e.w32(ebx + 0x8u, eax);
    x0 = X{{e.r32(ebp), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x4u), 0u, 0u, 0u}};
    ecx = 0u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x8u), 0u, 0u, 0u}};
    edi = 0u;
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x3cu, edi);
    e.sw32(esp + 0x40u, ecx);
    e.sw32(esp + 0x44u, ecx);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x118u, ecx);
    e.sw32(esp + 0x20u, eax);
    if ((sf!=of)) goto L_a151dd;
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x58u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x14u)), s0);
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = e.r64f(0xce3dc8u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x88u, st32(s1));
    s2 = ld(e.srf(esp + 0x2cu));
    s2 = xmul<PC>(s2, s0);
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x8cu, st32(s2));
    s3 = ld(e.srf(esp + 0x30u));
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x90u, st32(s2));
    e.swf(esp + 0x30u, st32(s2));
    e.swf(esp + 0x28u, st32(s1));
    e.swf(esp + 0x2cu, st32(s0));
L_a15011:;
    s0 = (double)(i32)e.sr32(esp + 0x20u);
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    edi = 0u;
    e.sw32(esp + 0x18u, edi);
    e.swf(esp + 0x10u, st32(s0));
    e.sw32(esp + 0x1cu, x0.u[0]);
    s0 = ld(e.srf(esp + 0x54u));
    ebx = esp + 0xacu;
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x7cu, st32(s1));
    s1 = ld(e.srf(esp + 0x58u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x80u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x7cu)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x80u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x84u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    e.swf(esp + 0xacu, st32(s0));
    s1 = ld(e.srf(esp + 0x74u));
    e.swf(esp + 0xb0u, st32(s1));
    s2 = ld(e.srf(esp + 0x78u));
    e.swf(esp + 0xb4u, st32(s2));
    s3 = ld(e.srf(esp + 0x88u));
    s3 = xadd<PC>(s3, s0);
    e.swf(esp + 0x64u, st32(s3));
    s3 = ld(e.srf(esp + 0x8cu));
    s3 = xadd<PC>(s3, s1);
    e.swf(esp + 0x68u, st32(s3));
    s3 = ld(e.srf(esp + 0x90u));
    s3 = xadd<PC>(s3, s2);
    e.swf(esp + 0x6cu, st32(s3));
    s3 = ld(e.srf(esp + 0x64u));
    e.swf(esp + 0xb8u, st32(s3));
    s3 = ld(e.srf(esp + 0x68u));
    e.swf(esp + 0xbcu, st32(s3));
    s3 = ld(e.srf(esp + 0x6cu));
    e.swf(esp + 0xc0u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    s0 = xsub<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x94u, st32(s2));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x98u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x9cu, st32(s0));
    s0 = ld(e.srf(esp + 0x94u));
    e.swf(esp + 0xc4u, st32(s0));
    s0 = ld(e.srf(esp + 0x98u));
    e.swf(esp + 0xc8u, st32(s0));
    s0 = ld(e.srf(esp + 0x9cu));
    e.swf(esp + 0xccu, st32(s0));
L_a15140:;
    edx = e.sr32(esp + 0x60u);
    ecx = ebx;
    { e.retslot(esp - 4, 0xa1514bu); CallRet r = e.call(0xa010f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa1514bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Ai_DangerCostAtPoint
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a1516d;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, x0.u[0]);
L_a1516d:;
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0xcu);
    { u32 A = edi, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a15140; }
    eax = e.sr32(esp + 0x18u);
    eax = eax + eax * 2;
    x0 = X{{e.sr32(esp + eax * 4 + 0xacu), 0u, 0u, 0u}};
    eax = esp + eax * 4 + 0xacu;
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    edx = esp + 0x48u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x54u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa151b9u); CallRet r = e.call(0x4215d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa151b9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // MSVC_Vector12_PushBack
    eax = e.sr32(esp + 0x20u);
    eax = (u32)(eax - 0x1u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x20u, eax);
    if ((sf==of)) { e.tick(); goto L_a15011; }
    edi = e.sr32(esp + 0x3cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = e.sr32(esp + 0x40u);
    ebx = e.sr32(esp + 0x24u);
    if (!zf) goto L_a151e1;
L_a151dd:;
    esi = 0u;
    goto L_a151f5;
L_a151e1:;
    edx = ecx;
    edx = (u32)(edx - edi);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(edx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    esi = edx;
    { u32 A = esi; u32 R = A >> 31; esi = R; }
    esi = (u32)(esi + edx);
L_a151f5:;
    { u32 A = esi, B = (u32)(0xffffffffu); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; esi = R; (void)R; }
    if (sf) goto L_a1524a;
    ebx = esi + esi * 2;
    ebx = (u32)(ebx + ebx);
    ebx = (u32)(ebx + ebx);
    goto L_a1520b;
L_a15203:;
    ecx = e.sr32(esp + 0x40u);
    edi = e.sr32(esp + 0x3cu);
L_a1520b:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a15225;
    ecx = (u32)(ecx - edi);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a1522e;
L_a15225:;
    { e.retslot(esp - 4, 0xa1522au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1522au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edi = e.sr32(esp + 0x3cu);
L_a1522e:;
    ecx = e.sr32(esp + 0x34u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x18u);
    edi = (u32)(edi + ebx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa1523cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa1523cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = (u32)(esi - 0x1u);
    ebx = (u32)(ebx - 0xcu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) { e.tick(); goto L_a15203; }
    ebx = e.sr32(esp + 0x24u);
L_a1524a:;
    ecx = e.sr32(esp + 0x34u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x18u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa15256u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa15256u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w8(ebx + 0x4u, 0x1u);
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_a1528e;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa15269u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa15269u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    goto L_a1528e;
L_a1526e:;
    eax = e.r32(esi + 0x5640u);
    edi = e.r32(eax);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1527f;
    { e.retslot(esp - 4, 0xa1527fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1527fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1527f:;
    edx = e.sr32(esp + 0x120u);
    ecx = e.r32(edi + 0x8u);
    { e.retslot(esp - 4, 0xa1528eu); CallRet r = e.call(0xa02020u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1528eu, 0); eax = r.eax; edx = r.edx; }   // BSP_AiCommand_IssueMoveToMember
L_a1528e:;
    ecx = e.sr32(esp + 0x10cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xa2f6f0 BSP_AiGroup_DescribeDebug: 1763 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a2f6f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb2cc0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x194u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    edi = ecx;
    e.sw32(esp + 0x18u, ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x1b4u, ebx);
    e.w8(edi + 0x565cu, 0x2u);
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x40u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f73eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2f73eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f75c;
    ecx = e.sr32(esp + 0x34u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd2314cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f759u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f759u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f75c:;
    ecx = esp + 0x78u;
    e.sw32(esp + 0x1acu, 0x1u);
    { e.retslot(esp - 4, 0xa2f770u); CallRet r = e.call(0x4c1630u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2f770u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x7cu, eax);
    e.sw32(esp + 0x80u, ebx);
    eax = e.r32(edi + 0x5638u);
    edx = esp + 0x78u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x1b4u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f796u); CallRet r = e.call(0xa2def0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2f796u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiGroup_CollectMembersInWorldSet
    { u32 A = e.sr32(esp + 0x80u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f811;
    { u32 V = 0xd23148u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f7adu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa2f7adu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x14u);
    e.sw8(esp + 0x1acu, 0x3u);
    if (zf) goto L_a2f7e9;
    edi = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + edi;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f7d4u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2f7d4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x38u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + edx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f7e2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f7e2u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    edi = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0xcu);
L_a2f7e9:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2u);
    if (zf) goto L_a2f8ea;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f805u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f805u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f80cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f80cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_a2f8ea;
L_a2f811:;
    eax = e.sr32(esp + 0x7cu);
    ebp = e.r32(eax);
    esi = esp + 0x78u;
    e.sw32(esp + 0x10u, esi);
L_a2f81f:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x7cu);
    e.sw32(esp + 0x14u, ebp);
    if (zf) goto L_a2f833;
    ecx = esp + 0x78u;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f838;
L_a2f833:;
    { e.retslot(esp - 4, 0xa2f838u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2f838u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f838:;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2f8e6;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f849;
    { e.retslot(esp - 4, 0xa2f849u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2f849u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f849:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f853;
    { e.retslot(esp - 4, 0xa2f853u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2f853u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f853:;
    eax = e.r32(ebp + 0x8u);
    eax = (u32)(eax + 0x154u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xce3a90u;
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f86au); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2f86au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    edi = eax;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x4u);
    if (zf) goto L_a2f8a5;
    ebp = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + ebp;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f88du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2f88du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    ecx = e.sr32(esp + 0x38u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + ecx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f89eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f89eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x20u);
    esp = (u32)(esp + 0xcu);
L_a2f8a5:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2u);
    if (zf) goto L_a2f8cc;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f8c5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f8c5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f8ccu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f8ccu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f8cc:;
    edx = e.sr32(esp + 0x10u);
    { u32 A = ebp, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2f8da;
    { e.retslot(esp - 4, 0xa2f8dau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2f8dau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2f8da:;
    ebp = e.r32(ebp);
    esi = e.sr32(esp + 0x10u);
    e.tick(); goto L_a2f81f;
L_a2f8e6:;
    edi = e.sr32(esp + 0x1cu);
L_a2f8ea:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x4cu, ebx);
    e.sw32(esp + 0x50u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f8ffu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2f8ffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x44u);
    if (zf) goto L_a2f91d;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd2313cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f91au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f91au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f91d:;
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x1acu, 0x5u);
    { e.retslot(esp - 4, 0xa2f92eu); CallRet r = e.call(0x5827f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2f92eu, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x60u, eax);
    e.w8(eax + 0x15u, 0x1u);
    eax = e.sr32(esp + 0x60u);
    e.w32(eax + 0x4u, eax);
    eax = e.sr32(esp + 0x60u);
    e.w32(eax, eax);
    eax = e.sr32(esp + 0x60u);
    e.w32(eax + 0x8u, eax);
    e.sw32(esp + 0x64u, ebx);
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x1b0u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2f962u); CallRet r = e.call(0xa2e1e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2f962u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_CountUnitTypes
    { u32 A = e.sr32(esp + 0x64u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2fae1;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f981u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2f981u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x10u);
    if (zf) goto L_a2f99f;
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd23148u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f99cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f99cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f99f:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x7u);
    if (zf) goto L_a2f9cb;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2f9bau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2f9bau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(esp + 0x48u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + edx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f9c8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f9c8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2f9cb:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x6u);
    if (zf) goto L_a2f9ea;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f9e3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f9e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2f9eau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2f9eau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2f9ea:;
    eax = e.sr32(esp + 0x1b4u);
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x20u, 0x1u);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fa13u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fa13u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fa31;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fa2eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fa2eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fa31:;
    esi = e.sr32(esp + 0x1cu);
    { u32 A = e.r32(esi + 0x5654u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0xeu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_a2fd76;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw32(esp + 0x44u, ebx);
    e.sw32(esp + 0x48u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fa5eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fa5eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fa7c;
    edx = e.sr32(esp + 0x3cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d68u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fa79u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fa79u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fa7c:;
    ecx = e.r32(esi + 0x5654u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x2cu);
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1b0u, 0xfu);
    e.sw32(esp + 0x1cu, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2fa9eu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2fa9eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x170u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x1b4u, 0x10u);
    e.sw32(esp + 0x20u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fac5u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fac5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    e.sw32(esp + 0x4cu, eax);
    e.sw32(esp + 0x1acu, 0x11u);
    e.sw32(esp + 0x18u, 0xfu);
    goto L_a2fdc1;
L_a2fae1:;
    eax = e.sr32(esp + 0x60u);
    edi = e.r32(eax);
    eax = esp + 0x5cu;
    ebp = eax;
    e.sw32(esp + 0x10u, ebp);
    e.sw32(esp + 0x14u, edi);
L_a2faf5:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x60u);
    if (zf) goto L_a2fb05;
    ecx = esp + 0x5cu;
    { u32 A = ebp, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fb0a;
L_a2fb05:;
    { e.retslot(esp - 4, 0xa2fb0au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2fb0au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2fb0a:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a2f9ea; }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fb27u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fb27u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fb45;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf00b0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fb42u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fb42u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fb45:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x8u);
    if (!zf) goto L_a2fb56;
    { e.retslot(esp - 4, 0xa2fb56u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2fb56u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2fb56:;
    { u32 A = edi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2fb60;
    { e.retslot(esp - 4, 0xa2fb60u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2fb60u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2fb60:;
    eax = e.r32(edi + 0xcu);
    esi = e.r32(eax * 4 + 0xe0b590u);
    eax = esi;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    edx = eax + 0x1u;
L_a2fb77:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2fb77; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fb8eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fb8eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fba8;
    ecx = e.sr32(esp + 0x2cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fba5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fba5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fba8:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw8(esp + 0x1b4u, 0x9u);
    e.sw32(esp + 0x54u, ebx);
    e.sw32(esp + 0x58u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fbc5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fbc5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x50u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fbe3;
    edx = e.sr32(esp + 0x4cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a90u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fbe0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fbe0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fbe3:;
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw8(esp + 0x1b4u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fbfeu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fbfeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fc17u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fc17u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    edx = e.sr32(esp + 0x10u);
    { u32 A = edi, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0xcu);
    if (!zf) goto L_a2fc2f;
    { e.retslot(esp - 4, 0xa2fc2fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2fc2fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2fc2f:;
    eax = e.r32(edi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fc3fu); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fc3fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edi = eax;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0xdu);
    if (zf) goto L_a2fc7a;
    ebp = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + ebp;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fc62u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fc62u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    ecx = e.sr32(esp + 0x48u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + ecx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fc73u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fc73u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebp = e.sr32(esp + 0x5cu);
    esp = (u32)(esp + 0xcu);
L_a2fc7a:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0xcu);
    if (zf) goto L_a2fca1;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fc9au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fc9au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fca1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fca1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2fca1:;
    ecx = e.sr32(esp + 0x74u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0xbu);
    if (zf) goto L_a2fcc8;
    eax = e.sr32(esp + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fcc1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fcc1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fcc8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fcc8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2fcc8:;
    ecx = e.sr32(esp + 0x6cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0xau);
    if (zf) goto L_a2fcef;
    eax = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fce8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fce8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fcefu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fcefu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2fcef:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x9u);
    if (zf) goto L_a2fd12;
    eax = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fd0bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fd0bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fd12u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fd12u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2fd12:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x8u);
    if (zf) goto L_a2fd39;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fd32u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fd32u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fd39u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fd39u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2fd39:;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x6u);
    if (zf) goto L_a2fd60;
    edx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fd59u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fd59u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fd60u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fd60u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2fd60:;
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0xa2fd69u); CallRet r = e.call(0x57f4a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2fd69u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x14u);
    ebp = e.sr32(esp + 0x10u);
    e.tick(); goto L_a2faf5;
L_a2fd76:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    e.sw32(esp + 0x78u, ebx);
    e.sw32(esp + 0x7cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fd88u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fd88u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x74u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fda6;
    ecx = e.sr32(esp + 0x70u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fda3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fda3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fda6:;
    edx = esp + 0x70u;
    e.sw32(esp + 0x4cu, edx);
    e.sw32(esp + 0x1acu, 0x12u);
    e.sw32(esp + 0x18u, 0x11u);
L_a2fdc1:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    e.sw32(esp + 0x70u, ebx);
    e.sw32(esp + 0x74u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fdd6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fdd6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x6cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fdf4;
    ecx = e.sr32(esp + 0x68u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fdf1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fdf1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fdf4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc4u;
    e.sw32(esp + 0x1b4u, 0x13u);
    e.sw32(esp + 0xc4u, ebx);
    e.sw32(esp + 0xc8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fe1du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fe1du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xc0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fe41;
    edx = e.sr32(esp + 0xbcu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fe3eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fe3eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fe41:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    e.sw8(esp + 0x1b4u, 0x14u);
    e.sw32(esp + 0xa4u, ebx);
    e.sw32(esp + 0xa8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fe67u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fe67u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xa0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fe8b;
    ecx = e.sr32(esp + 0x9cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd23138u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fe88u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fe88u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fe8b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd4u;
    e.sw8(esp + 0x1b4u, 0x15u);
    e.sw32(esp + 0xd4u, ebx);
    e.sw32(esp + 0xd8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2feb1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2feb1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xd0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2fed5;
    edx = e.sr32(esp + 0xccu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd23128u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2fed2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2fed2u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2fed5:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    e.sw8(esp + 0x1b4u, 0x16u);
    e.sw32(esp + 0xdcu, ebx);
    e.sw32(esp + 0xe0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fefbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fefbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xd8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ff1f;
    ecx = e.sr32(esp + 0xd4u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2ff1cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2ff1cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2ff1f:;
    { u8 A = e.r8(esi + 0x5648u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x17u);
    esi = 0xd23124u;
    if (!zf) goto L_a2ff3a;
    esi = 0xd23120u;
L_a2ff3a:;
    eax = esi;
    e.sw32(esp + 0xc4u, ebx);
    e.sw32(esp + 0xc8u, ebx);
    edx = eax + 0x1u;
    ecx = ecx;
L_a2ff50:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2ff50; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2ff6au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2ff6au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xc8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ff8a;
    edx = e.sr32(esp + 0xc4u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2ff87u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2ff87u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2ff8a:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x8cu;
    e.sw8(esp + 0x1b4u, 0x18u);
    e.sw32(esp + 0x8cu, ebx);
    e.sw32(esp + 0x90u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2ffb0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2ffb0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x88u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ffd4;
    ecx = e.sr32(esp + 0x84u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd23110u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2ffd1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2ffd1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a2ffd4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xacu;
    e.sw8(esp + 0x1b4u, 0x19u);
    e.sw32(esp + 0xacu, ebx);
    e.sw32(esp + 0xb0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2fffau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2fffau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xa8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a3001e;
    edx = e.sr32(esp + 0xa4u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3001bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3001bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a3001e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    e.sw8(esp + 0x1b4u, 0x1au);
    e.sw32(esp + 0x9cu, ebx);
    e.sw32(esp + 0xa0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30044u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30044u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x98u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a30068;
    ecx = e.sr32(esp + 0x94u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd23104u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30065u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30065u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a30068:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x94u;
    e.sw8(esp + 0x1b4u, 0x1bu);
    e.sw32(esp + 0x94u, ebx);
    e.sw32(esp + 0x98u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3008eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3008eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x90u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a300b2;
    edx = e.sr32(esp + 0x8cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd18c14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa300afu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa300afu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a300b2:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    e.sw8(esp + 0x1b4u, 0x1cu);
    e.sw32(esp + 0xb4u, ebx);
    e.sw32(esp + 0xb8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa300d8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa300d8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xb0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a300fc;
    ecx = e.sr32(esp + 0xacu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd230f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa300f9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa300f9u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a300fc:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    e.sw8(esp + 0x1b4u, 0x1du);
    e.sw32(esp + 0xbcu, ebx);
    e.sw32(esp + 0xc0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30122u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30122u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xb8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a30146;
    edx = e.sr32(esp + 0xb4u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd230ecu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30143u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30143u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a30146:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x1b4u, 0x1eu);
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30163u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30163u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a30181;
    ecx = e.sr32(esp + 0x2cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3017eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3017eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a30181:;
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.r32(ebp + 0x564cu);
    edx = esp + 0x15cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1b0u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa301a0u); CallRet r = e.call(0xa137d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa301a0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiCommand_DescribeString
    edi = eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x1b4u, 0x20u);
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa301bfu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa301bfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a301dd;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd230e0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa301dau); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa301dau, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a301dd:;
    eax = e.r32(ebp + 0x5640u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x21u);
    if (!zf) goto L_a301f6;
    { e.retslot(esp - 4, 0xa301f6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa301f6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a301f6:;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax + 0x154u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x150u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30210u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30210u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x140u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3022cu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3022cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x130u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3024bu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3024bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ebp = e.sr32(esp + 0x1cu);
    ecx = e.r32(ebp + 0x5634u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x120u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3026du); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3026du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0xacu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x110u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x25u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3028cu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3028cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.r32(ebp + 0x5638u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x100u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x26u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa302aau); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa302aau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x8cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa302c9u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa302c9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x94u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x28u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa302e8u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa302e8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.r32(ebp + 0x5644u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x188u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x29u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30306u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30306u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0xa4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x138u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x2au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30325u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30325u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x168u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x2bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30344u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30344u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0xc4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x128u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30363u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30363u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x198u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x2du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30382u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30382u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x118u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x2eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa303a1u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa303a1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    ecx = ebp;
    e.sw8(esp + 0x1acu, 0x2fu);
    { e.retslot(esp - 4, 0xa303b2u); CallRet r = e.call(0xa2c3d0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa303b2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiGroup_ReconRatio
    s0 = xmul<PC>(s0, e.r64f(0xd7a220u));
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x158u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa303cdu); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa303cdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x108u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x30u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa303ecu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa303ecu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x178u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x31u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30408u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30408u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0xbcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x32u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30427u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30427u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x148u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x33u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30443u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30443u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1a0u;
    e.sw8(esp + 0x1b0u, 0x34u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3045fu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3045fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.sr32(esp + 0x4cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x35u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3047bu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3047bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x180u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x1b4u, 0x36u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30493u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30493u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x190u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x37u);
    ecx = eax;
    e.sw8(esp + 0x1b4u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa304b0u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa304b0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    edi = e.sr32(esp + 0x1b4u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x38u);
    if (zf) goto L_a304e9;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa304d1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa304d1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a304e9;
    eax = e.r32(edi);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa304e6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa304e6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a304e9:;
    ecx = e.sr32(esp + 0x190u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, (u8)ebx);
    if (zf) goto L_a30515;
    eax = e.sr32(esp + 0x18cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3050eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3050eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30515u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30515u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30515:;
    ecx = e.sr32(esp + 0x180u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x36u);
    if (zf) goto L_a30542;
    eax = e.sr32(esp + 0x17cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3053bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3053bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30542u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30542u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30542:;
    ecx = e.sr32(esp + 0xe0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x35u);
    if (zf) goto L_a3056f;
    eax = e.sr32(esp + 0xdcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30568u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30568u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3056fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3056fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3056f:;
    ecx = e.sr32(esp + 0x1a0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x34u);
    if (zf) goto L_a3059c;
    eax = e.sr32(esp + 0x19cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30595u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30595u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3059cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3059cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3059c:;
    ecx = e.sr32(esp + 0x148u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x33u);
    if (zf) goto L_a305c9;
    eax = e.sr32(esp + 0x144u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa305c2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa305c2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa305c9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa305c9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a305c9:;
    ecx = e.sr32(esp + 0xf8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x32u);
    if (zf) goto L_a305f6;
    eax = e.sr32(esp + 0xf4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa305efu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa305efu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa305f6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa305f6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a305f6:;
    ecx = e.sr32(esp + 0x178u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x31u);
    if (zf) goto L_a30623;
    eax = e.sr32(esp + 0x174u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3061cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3061cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30623u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30623u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30623:;
    ecx = e.sr32(esp + 0x108u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x30u);
    if (zf) goto L_a30650;
    eax = e.sr32(esp + 0x104u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30649u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30649u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30650u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30650u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30650:;
    ecx = e.sr32(esp + 0x158u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2fu);
    if (zf) goto L_a3067d;
    eax = e.sr32(esp + 0x154u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30676u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30676u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3067du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3067du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3067d:;
    ecx = e.sr32(esp + 0x118u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2eu);
    if (zf) goto L_a306aa;
    eax = e.sr32(esp + 0x114u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa306a3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa306a3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa306aau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa306aau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a306aa:;
    ecx = e.sr32(esp + 0x198u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2du);
    if (zf) goto L_a306d7;
    eax = e.sr32(esp + 0x194u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa306d0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa306d0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa306d7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa306d7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a306d7:;
    ecx = e.sr32(esp + 0x128u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2cu);
    if (zf) goto L_a30704;
    eax = e.sr32(esp + 0x124u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa306fdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa306fdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30704u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30704u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30704:;
    ecx = e.sr32(esp + 0x168u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2bu);
    if (zf) goto L_a30731;
    eax = e.sr32(esp + 0x164u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3072au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3072au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30731u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30731u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30731:;
    ecx = e.sr32(esp + 0x138u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x2au);
    if (zf) goto L_a3075e;
    eax = e.sr32(esp + 0x134u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30757u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30757u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3075eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3075eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3075e:;
    ecx = e.sr32(esp + 0x188u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x29u);
    if (zf) goto L_a3078b;
    eax = e.sr32(esp + 0x184u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30784u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30784u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3078bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3078bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3078b:;
    ecx = e.sr32(esp + 0xe8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x28u);
    if (zf) goto L_a307b8;
    eax = e.sr32(esp + 0xe4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa307b1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa307b1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa307b8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa307b8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a307b8:;
    ecx = e.sr32(esp + 0xf0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x27u);
    if (zf) goto L_a307e5;
    eax = e.sr32(esp + 0xecu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa307deu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa307deu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa307e5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa307e5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a307e5:;
    ecx = e.sr32(esp + 0x100u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x26u);
    if (zf) goto L_a30812;
    eax = e.sr32(esp + 0xfcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3080bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3080bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30812u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30812u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30812:;
    ecx = e.sr32(esp + 0x110u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x25u);
    if (zf) goto L_a3083f;
    eax = e.sr32(esp + 0x10cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30838u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30838u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3083fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3083fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3083f:;
    ecx = e.sr32(esp + 0x120u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x24u);
    if (zf) goto L_a3086c;
    eax = e.sr32(esp + 0x11cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30865u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30865u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3086cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3086cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3086c:;
    ecx = e.sr32(esp + 0x130u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x23u);
    if (zf) goto L_a30899;
    eax = e.sr32(esp + 0x12cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30892u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30892u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30899u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30899u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30899:;
    ecx = e.sr32(esp + 0x140u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x22u);
    if (zf) goto L_a308c6;
    eax = e.sr32(esp + 0x13cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa308bfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa308bfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa308c6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa308c6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a308c6:;
    ecx = e.sr32(esp + 0x150u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x21u);
    if (zf) goto L_a308f3;
    eax = e.sr32(esp + 0x14cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa308ecu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa308ecu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa308f3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa308f3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a308f3:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x20u);
    if (zf) goto L_a3091a;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30913u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30913u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3091au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3091au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3091a:;
    ecx = e.sr32(esp + 0x160u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x1fu);
    if (zf) goto L_a30947;
    eax = e.sr32(esp + 0x15cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30940u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30940u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30947u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30947u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30947:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x1eu);
    if (zf) goto L_a3096e;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30967u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30967u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3096eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3096eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3096e:;
    ecx = e.sr32(esp + 0xb8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x1du);
    if (zf) goto L_a3099b;
    eax = e.sr32(esp + 0xb4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30994u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30994u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa3099bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa3099bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a3099b:;
    ecx = e.sr32(esp + 0xb0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x1cu);
    if (zf) goto L_a309c8;
    eax = e.sr32(esp + 0xacu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa309c1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa309c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa309c8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa309c8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a309c8:;
    ecx = e.sr32(esp + 0x90u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x1bu);
    if (zf) goto L_a309f5;
    eax = e.sr32(esp + 0x8cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa309eeu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa309eeu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa309f5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa309f5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a309f5:;
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x1au);
    if (zf) goto L_a30a22;
    eax = e.sr32(esp + 0x94u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30a1bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30a1bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30a22u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30a22u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30a22:;
    ecx = e.sr32(esp + 0xa8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x19u);
    if (zf) goto L_a30a4f;
    eax = e.sr32(esp + 0xa4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30a48u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30a48u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30a4fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30a4fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30a4f:;
    ecx = e.sr32(esp + 0x88u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x18u);
    if (zf) goto L_a30a7c;
    eax = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30a75u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30a75u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30a7cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30a7cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30a7c:;
    ecx = e.sr32(esp + 0xc8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x17u);
    if (zf) goto L_a30aa9;
    eax = e.sr32(esp + 0xc4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30aa2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30aa2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30aa9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30aa9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30aa9:;
    ecx = e.sr32(esp + 0xd8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x16u);
    if (zf) goto L_a30ad6;
    eax = e.sr32(esp + 0xd4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30acfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30acfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30ad6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30ad6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30ad6:;
    ecx = e.sr32(esp + 0xd0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x15u);
    if (zf) goto L_a30b03;
    eax = e.sr32(esp + 0xccu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30afcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30afcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30b03u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30b03u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30b03:;
    ecx = e.sr32(esp + 0xa0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x14u);
    if (zf) goto L_a30b30;
    eax = e.sr32(esp + 0x9cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30b29u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30b29u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30b30u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30b30u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30b30:;
    ecx = e.sr32(esp + 0xc0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x13u);
    if (zf) goto L_a30b5d;
    eax = e.sr32(esp + 0xbcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30b56u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30b56u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30b5du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30b5du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30b5d:;
    ecx = e.sr32(esp + 0x6cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x12u);
    if (zf) goto L_a30b84;
    eax = e.sr32(esp + 0x68u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30b7du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30b7du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30b84u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30b84u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30b84:;
    ebx = e.sr32(esp + 0x18u);
    { u8 A = (u8)ebx, B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1acu, 0x11u);
    if (zf) goto L_a30bbe;
    ecx = e.sr32(esp + 0x74u);
    ebx = (u32)(ebx & 0xffffffefu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_a30bbe;
    eax = e.sr32(esp + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30bb7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30bb7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30bbeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30bbeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30bbe:;
    { u8 A = (u8)ebx, B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1acu, 0x10u);
    if (zf) goto L_a30bfa;
    ecx = e.sr32(esp + 0x170u);
    ebx = (u32)(ebx & 0xfffffff7u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_a30bfa;
    eax = e.sr32(esp + 0x16cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30bf3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30bf3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30bfau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30bfau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30bfa:;
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1acu, 0xfu);
    if (zf) goto L_a30c30;
    ecx = e.sr32(esp + 0x58u);
    ebx = (u32)(ebx & 0xfffffffbu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_a30c30;
    eax = e.sr32(esp + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30c29u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30c29u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30c30u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30c30u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30c30:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1acu, 0xeu);
    if (zf) goto L_a30c66;
    ecx = e.sr32(esp + 0x40u);
    ebx = (u32)(ebx & 0xfffffffdu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_a30c66;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30c5fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30c5fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30c66u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30c66u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30c66:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x6u);
    if (zf) goto L_a30c8d;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30c86u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30c86u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30c8du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30c8du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30c8d:;
    eax = e.r32(ebp + 0x5640u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a30c9e;
    { e.retslot(esp - 4, 0xa30c9eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30c9eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a30c9e:;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a30f12;
    eax = e.r32(ebp + 0x5640u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a30cb9;
    { e.retslot(esp - 4, 0xa30cb9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30cb9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a30cb9:;
    edi = e.r32(esi + 0x8u);
    esi = 0u;
    ebp = 0u;
    e.sw32(esp + 0x1cu, esi);
    e.sw32(esp + 0x20u, ebp);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x114u);
    ecx = edi;
    e.sw8(esp + 0x1acu, 0x39u);
    { e.retslot(esp - 4, 0xa30cdcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30cdcu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a30ef3;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x114u);
    ecx = edi;
    { e.retslot(esp - 4, 0xa30cf0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30cf0u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xa30cf7u); CallRet r = e.call(0x71be40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30cf7u, 0); edx = r.edx; eax = r.eax; }   // BSP_WeaponDirector_CurrentCommand
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a30ef3;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x114u);
    ecx = edi;
    { e.retslot(esp - 4, 0xa30d0bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30d0bu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xa30d12u); CallRet r = e.call(0x71be40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30d12u, 0); edx = r.edx; eax = r.eax; }   // BSP_WeaponDirector_CurrentCommand
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x4u);
    { e.retslot(esp - 4, 0xa30d1bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30d1bu, 0); eax = r.eax; edx = r.edx; }   // 
    esi = eax;
    eax = 0u;
    e.sw32(esp + 0x10u, eax);
    e.sw32(esp + 0x14u, eax);
    eax = esi;
    edx = eax + 0x1u;
L_a30d30:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a30d30; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30d47u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30d47u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x14u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a30d61;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30d5eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30d5eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a30d61:;
    esi = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x1b4u, 0x3au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30d79u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30d79u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x20u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x1cu);
    if (zf) goto L_a30d90;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30d8du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30d8du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a30d90:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x39u);
    if (zf) goto L_a30db3;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30dacu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30dacu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30db3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30db3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30db3:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa30dbeu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa30dbeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a30ec9;
    ecx = edi;
    { e.retslot(esp - 4, 0xa30dcdu); CallRet r = e.call(0x7ed500u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa30dcdu, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneSquadron_LeaderFirstOrdnance
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4cu, eax);
    ecx = esp + 0x54u;
    if (zf) goto L_a30e60;
    { u32 V = 0xce42fcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa30de7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa30de7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = eax;
    edi = e.r32(ebx);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x3bu);
    if (zf) goto L_a30e1f;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = edi + esi;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30e06u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30e06u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.r32(ebx + 0x4u);
    ebp = e.sr32(esp + 0x20u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esi + ebp;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30e18u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30e18u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esi = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0xcu);
L_a30e1f:;
    ecx = e.sr32(esp + 0x58u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x39u);
    if (zf) goto L_a30e46;
    eax = e.sr32(esp + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30e3fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30e3fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30e46u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30e46u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30e46:;
    ecx = e.sr32(esp + 0x4cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x58u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa30e54u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa30e54u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = eax;
    e.sw8(esp + 0x1acu, 0x3cu);
    goto L_a30e74;
L_a30e60:;
    { u32 V = 0xd230d4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa30e6au); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa30e6au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebx = eax;
    e.sw8(esp + 0x1acu, 0x3du);
L_a30e74:;
    edi = e.r32(ebx);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a30ea2;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = edi + esi;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30e89u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30e89u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(ebx + 0x4u);
    ebp = e.sr32(esp + 0x20u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + ebp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30e9bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30e9bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esi = e.sr32(esp + 0x28u);
    esp = (u32)(esp + 0xcu);
L_a30ea2:;
    ecx = e.sr32(esp + 0x58u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x39u);
    if (zf) goto L_a30ec9;
    eax = e.sr32(esp + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30ec2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30ec2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30ec9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30ec9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30ec9:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a30ef3;
    ebx = e.sr32(esp + 0x1b4u);
    edi = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = edi + esi;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa30ee3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa30ee3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(ebx + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + edi);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30ef0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30ef0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a30ef3:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1acu, 0x6u);
    if (zf) goto L_a30f12;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30f0bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30f0bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30f12u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30f12u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30f12:;
    eax = e.sr32(esp + 0x60u);
    edx = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x1c0u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xa30f36u); CallRet r = e.call(0x58ad40u, ecx, A, 5, RET_EAX, edx); e.popchk(0xa30f36u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // STL_MissionScalarTree_EraseRange_0058ad40
    edx = e.sr32(esp + 0x60u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa30f40u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa30f40u, 0); eax = r.eax; edx = r.edx; }   // _free
    eax = e.sr32(esp + 0x4cu);
    edi = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, edi);
    e.sw32(esp + 0x64u, edi);
    e.sw8(esp + 0x1acu, 0x2u);
    if (zf) goto L_a30f74;
    ecx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30f6du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30f6du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30f74u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30f74u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30f74:;
    ecx = e.sr32(esp + 0x7cu);
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.sr32(esp + 0x7cu);
    e.w32(ecx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x7cu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x80u, edi);
    if (zf) goto L_a30faa;
L_a30f92:;
    esi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa30f9au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa30f9au, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x80u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) { e.tick(); goto L_a30f92; }
L_a30faa:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa30fb0u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa30fb0u, 0); eax = r.eax; edx = r.edx; }   // _free
    eax = e.sr32(esp + 0x3cu);
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x7cu, edi);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.sw8(esp + 0x1a0u, 0x0u);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_a30fe2;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30fdbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30fdbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa30fe2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa30fe2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a30fe2:;
    ecx = e.sr32(esp + 0x194u);
    eax = e.sr32(esp + 0x1a4u);
    ;
    esp = (u32)(esp + 0x1a0u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa31000 BSP_AiDebug_GroupOverlay: 433 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a31000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb2ceeu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xe198c4u);
    eax = e.r32(eax + 0x54u);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x5u));
    esp = (u32)(esp - 0x44u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a31480;
    x0 = X{{e.r32(0xd22cb4u), 0u, 0u, 0u}};
    x1 = X{{e.r32(eax + 0x558u), 0u, 0u, 0u}};
    ecx = e.r32(0xf8aa70u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(ecx);
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x554u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    e.sw32(esp + 0x18u, x1.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x1.u[0]);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    goto L_a31080;
L_a31080:;
    { u32 A = ebp, B = (u32)(e.r32(0xf8aa70u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a31147;
    esi = e.r32(ebp + 0x8u);
    { u32 A = e.r32(esi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a31132;
    ecx = esi;
    { e.retslot(esp - 4, 0xa310a3u); CallRet r = e.call(0xa2d580u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa310a3u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiDebug_GroupMembersOverlay
    { u32 A = e.r32(esi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a310b3;
    eax = 0xf87574u;
    goto L_a310dd;
L_a310b3:;
    edx = e.r32(esi + 0x5640u);
    edi = e.r32(edx);
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a310c4;
    { e.retslot(esp - 4, 0xa310c4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa310c4u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a310c4:;
    edi = e.r32(edi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a310d7;
    ecx = edi;
    { e.retslot(esp - 4, 0xa310d7u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa310d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a310d7:;
    eax = edi + 0xfcu;
L_a310dd:;
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a31132;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    ebx = esi;
    e.sw32(esp + 0x14u, x0.u[0]);
L_a31132:;
    { u32 A = ebp, B = (u32)(e.r32(0xf8aa70u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a3113f;
    { e.retslot(esp - 4, 0xa3113fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa3113fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a3113f:;
    ebp = e.r32(ebp);
    e.tick(); goto L_a31080;
L_a31147:;
    s0 = ld(e.srf(esp + 0x14u));
    e.sw32(esp + 0x10u, ebx);
    s1 = e.r64f(0xd23160u);
    ebp = 0xffffffffu;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a311fe;
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa31170u); CallRet r = e.call(0xa2f6f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa31170u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_DescribeDebug
    { u8 A = e.r8(0xf8aa94u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0x0u);
    if (!zf) goto L_a311b0;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8aa94u, (u32)(e.r32(0xf8aa94u) | 0x1u));
    e.w32(0xf8aa84u, x0.u[0]);
    e.w32(0xf8aa88u, x0.u[0]);
    e.w32(0xf8aa8cu, x0.u[0]);
    e.w32(0xf8aa90u, x0.u[0]);
L_a311b0:;
    { u32 A = e.r32(ebx + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a311db;
    eax = e.r32(ebx + 0x5640u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a311ca;
    { e.retslot(esp - 4, 0xa311cau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa311cau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a311ca:;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a311db;
    { e.retslot(esp - 4, 0xa311dbu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa311dbu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a311db:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebp);
    if (zf) goto L_a311fe;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa311f7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa311f7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa311feu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa311feu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a311fe:;
    { u8 A = e.r8(0xe0e350u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a3147c;
    esi = e.r32(0xf8bbf4u);
    eax = e.r32(esi + 0x94u);
    esi = (u32)(esi + 0x90u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3139f;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (zf) goto L_a3139f;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a31241;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); zf = R == 0; edx = R; }
    if (!zf) goto L_a31246;
L_a31241:;
    { e.retslot(esp - 4, 0xa31246u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa31246u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a31246:;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3139f;
    esi = e.r32(0xf8bbf4u);
    eax = e.r32(esi + 0x70u);
    esi = (u32)(esi + 0x6cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3126d;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_a31271;
L_a3126d:;
    esi = 0u;
    goto L_a31289;
L_a31271:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3127f;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); zf = R == 0; edx = R; }
    if (!zf) goto L_a31284;
L_a3127f:;
    { e.retslot(esp - 4, 0xa31284u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa31284u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a31284:;
    eax = e.r32(esi + 0x4u);
    esi = e.r32(eax);
L_a31289:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a312e9;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = 0x2au; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa3129au); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa3129au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a312ad;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = 0x36u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa312a9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa312a9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a312af;
L_a312ad:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
L_a312af:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa312bau); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa312bau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a312cc;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = 0x9du; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa312ccu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa312ccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a312cc:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = 0x38u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa312d7u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa312d7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a312e9;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = 0xb8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa312e9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa312e9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a312e9:;
    { u8 A = e.r8(edi + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a31307;
    { u8 A = e.r8(edi + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a31307;
    ecx = e.sr32(esp + 0x10u);
    e.w32(0xf8a9dcu, ecx);
    goto L_a3139f;
L_a31307:;
    ecx = e.r32(0xf8a9dcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a31518;
    { u8 A = e.r8(edi + 0xdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a31518;
    { u8 A = e.r8(edi + 0x10du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a31518;
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a314c1;
    eax = e.r32(ecx + 0x5638u);
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a314c1;
    edx = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = e.r32(esi + 0x5638u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a314c1;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3148f;
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa31369u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa31369u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0x1u);
    if (zf) goto L_a3138d;
    ecx = e.r32(0xf8a9dcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa3138bu); CallRet r = e.call(0xa109b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa3138bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiCommand_CautiousAttack_Construct
    goto L_a3138f;
L_a3138d:;
    eax = 0u;
L_a3138f:;
    e.sw32(esp + 0x5cu, ebp);
L_a31393:;
    ecx = e.r32(0xf8a9dcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa3139fu); CallRet r = e.call(0xa2bd00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa3139fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_SetCommand
L_a3139f:;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3140d;
    { u8 A = e.r8(0xf8aabcu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a313e2;
    x1 = X{{0u, 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8aabcu, (u32)(e.r32(0xf8aabcu) | 0x1u));
    e.w32(0xf8aaacu, x1.u[0]);
    e.w32(0xf8aab0u, x0.u[0]);
    e.w32(0xf8aab4u, x1.u[0]);
    e.w32(0xf8aab8u, x0.u[0]);
L_a313e2:;
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a3140d;
    ecx = e.r32(eax + 0x5640u);
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a313fc;
    { e.retslot(esp - 4, 0xa313fcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa313fcu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a313fc:;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a3140d;
    { e.retslot(esp - 4, 0xa3140du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa3140du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a3140d:;
    eax = e.r32(0xf8a9dcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a3147c;
    { u8 A = e.r8(0xf8aad0u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a31451;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8aad0u, (u32)(e.r32(0xf8aad0u) | 0x1u));
    e.w32(0xf8aac0u, x0.u[0]);
    e.w32(0xf8aac4u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8aac8u, x0.u[0]);
    e.w32(0xf8aaccu, x0.u[0]);
L_a31451:;
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a3147c;
    edx = e.r32(eax + 0x5640u);
    esi = e.r32(edx);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a3146b;
    { e.retslot(esp - 4, 0xa3146bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa3146bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a3146b:;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a3147c;
    { e.retslot(esp - 4, 0xa3147cu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa3147cu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a3147c:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_a31480:;
    ecx = e.sr32(esp + 0x44u);
    ;
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a3148f:;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa31496u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa31496u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0x2u);
    if (zf) { e.tick(); goto L_a3138d; }
    edx = e.r32(0xf8a9dcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa314bcu); CallRet r = e.call(0xa10890u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa314bcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiCommand_MoveToAttack_Construct
    e.tick(); goto L_a3138f;
L_a314c1:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a314f2;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa314ccu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa314ccu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a314eb;
    edx = e.r32(0xf8a9dcu);
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa314e6u); CallRet r = e.call(0xa102d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa314e6u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_AiCommand_CautiousMove_Construct
    e.tick(); goto L_a31393;
L_a314eb:;
    eax = 0u;
    e.tick(); goto L_a31393;
L_a314f2:;
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa314f9u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa314f9u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a314eb; }
    edx = e.r32(0xf8a9dcu);
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa31513u); CallRet r = e.call(0xa10240u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa31513u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_AiCommand_MoveTo_Construct
    e.tick(); goto L_a31393;
L_a31518:;
    { u8 A = e.r8(edi + 0xeu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a3139f; }
    { u8 A = e.r8(edi + 0x10eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a3139f; }
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a31550;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a31550;
    { u8 A = e.r8(eax + 0x5648u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.w8(eax + 0x5648u, (u8)ecx);
    e.tick(); goto L_a3139f;
L_a31550:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a3139f; }
    ecx = e.r32(ecx + 0x5634u);
    { e.retslot(esp - 4, 0xa31563u); CallRet r = e.call(0x9ffe50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa31563u, 0); edx = r.edx; eax = r.eax; }   // BSP_Ai_IsPartyAiEnabled
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_a31586;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa3156eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa3156eu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a315a3;
    edx = e.r32(0xf8a9dcu);
    e.w32(eax + 0x4u, edx);
    e.w32(eax, 0xd229e0u);
    goto L_a315a5;
L_a31586:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa3158bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa3158bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a315a3;
    ecx = e.r32(0xf8a9dcu);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0xd22990u);
    goto L_a315a5;
L_a315a3:;
    eax = 0u;
L_a315a5:;
    ecx = e.r32(0xf8a9dcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa315b1u); CallRet r = e.call(0xa2bd00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa315b1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_SetCommand
    esi = e.r32(0xf8a9dcu);
    edx = e.r32(esi + 0x5640u);
    edi = e.r32(edx);
    esi = (u32)(esi + 0x563cu);
    ebx = 0u;
    goto L_a315d0;
L_a315d0:;
    eax = e.r32(0xf8a9dcu);
    ebp = e.r32(eax + 0x5640u);
    eax = (u32)(eax + 0x563cu);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a315e8;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a315ed;
L_a315e8:;
    { e.retslot(esp - 4, 0xa315edu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa315edu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a315ed:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a3139f; }
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, x0.u[0]);
    x0 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw16(esp + 0x3cu, (u16)ebx);
    e.sw32(esp + 0x40u, ebx);
    e.sw8(esp + 0x3cu, 0x0u);
    e.sw16(esp + 0x3eu, (u16)ebx);
    e.sw32(esp + 0x50u, x0.u[0]);
    if (!zf) goto L_a31644;
    { e.retslot(esp - 4, 0xa31644u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa31644u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a31644:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a3164e;
    { e.retslot(esp - 4, 0xa3164eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa3164eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a3164e:;
    ecx = e.r32(edi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xe08f88u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa31662u); CallRet r = e.call(0x77d600u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa31662u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Entity_IssueCommand
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a3166c;
    { e.retslot(esp - 4, 0xa3166cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa3166cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a3166c:;
    edi = e.r32(edi);
    e.tick(); goto L_a315d0;
}

// 0xa06840 BSP_AiDebug_ParseClassEquipmentList: 790 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a06840(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1340u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xc8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    esi = ecx;
    eax = esp + 0x14u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, edi);
    e.sw32(esp + 0x6cu, edx);
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    if (zf) goto L_a068a8;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0688eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0688eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a068a8;
    ecx = e.sr32(esp + 0x14u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa068a5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa068a5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a068a8:;
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0xe0u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa068bdu); CallRet r = e.call(0x585eb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa068bdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_TrimLeftSet
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa068cbu); CallRet r = e.call(0x584110u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa068cbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_TrimRightSet
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a07287;
    goto L_a068e0;
L_a068e0:;
    ebx = e.sr32(esp + 0x18u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0x0u);
    if (zf) goto L_a0690e;
    esi = e.sr32(esp + 0x14u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0690e;
    { u32 V = 0xce4bfcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06903u); CallRet r = e.call(0xbf9a50u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06903u, 0); eax = r.eax; edx = r.edx; }   // _strcspn
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a06a96;
L_a0690e:;
    edi = (u32)(edi | 0xffffffffu);
L_a06911:;
    esi = esp + 0x14u;
L_a06915:;
    eax = 0u;
    edx = esp + 0x1cu;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x20u, eax);
    if (zf) goto L_a0694e;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06933u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06933u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0694e;
    eax = e.sr32(esp + 0x1cu);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0694bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0694bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0694e:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xdcu, 0x3u);
    if (zf) goto L_a0698a;
    ecx = e.sr32(esp + 0x84u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0698a;
    eax = e.sr32(esp + 0x80u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06983u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06983u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0698au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0698au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0698a:;
    esi = 0u;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a06ac9;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x78u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa069abu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa069abu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    edx = esp + 0x14u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x4u);
    if (zf) goto L_a069eb;
L_a069c2:;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa069d0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa069d0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x18u);
    if (zf) goto L_a069eb;
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa069e8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa069e8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a069eb:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xdcu, 0x4u);
    if (zf) goto L_a06a21;
    ecx = e.sr32(esp + 0x58u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06a21;
    eax = e.sr32(esp + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06a1au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06a1au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06a21u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06a21u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a06a21:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xdcu, 0x3u);
    if (zf) goto L_a06a57;
    ecx = e.sr32(esp + 0x74u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06a57;
    eax = e.sr32(esp + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06a50u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06a50u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06a57u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06a57u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a06a57:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06b7d;
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06a6au); CallRet r = e.call(0xbf9840u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06a6au, 0); eax = r.eax; edx = r.edx; }   // _strspn
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06b34;
    esi = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a06b14;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06a91u); CallRet r = e.call(0x5558f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06a91u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Erase_005558f0
    goto L_a06b30;
L_a06a96:;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) { e.tick(); goto L_a06911; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06ab5u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06ab5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x1u));
    e.sw8(esp + 0xdcu, 0x1u);
    e.tick(); goto L_a06915;
L_a06ac9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x5cu, esi);
    e.sw32(esp + 0x60u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06addu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06addu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x58u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06afb;
    ecx = e.sr32(esp + 0x54u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06af8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06af8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06afb:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4u));
    esi = esp + 0x54u;
    e.sw32(esp + 0xdcu, 0x5u);
    e.tick(); goto L_a069c2;
L_a06b14:;
    esi = (u32)(esi - eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = ebx + eax;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06b21u); CallRet r = e.call(0xbf87e0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06b21u, 0); eax = r.eax; edx = r.edx; }   // _memmove
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06b30u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06b30u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
L_a06b30:;
    ebx = e.sr32(esp + 0x18u);
L_a06b34:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06b7d;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06b7d;
    esi = ebx + eax - 0x1u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a06b6c;
    goto L_a06b50;
L_a06b50:;
    eax = (u32)(i32)(int8_t)e.r8(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06b5eu); CallRet r = e.call(0xbf86f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06b5eu, 0); eax = r.eax; edx = r.edx; }   // _strchr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06b6c;
    esi = (u32)(esi - 0x1u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) { e.tick(); goto L_a06b50; }
L_a06b6c:;
    esi = (u32)(esi - ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06b7du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06b7du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
L_a06b7d:;
    ebx = e.sr32(esp + 0x20u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x1cu);
    if (zf) goto L_a06c66;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a06c62;
    { u32 V = 0xceed40u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06ba0u); CallRet r = e.call(0xbf9a50u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06ba0u, 0); eax = r.eax; edx = r.edx; }   // _strcspn
    esi = eax;
    esp = (u32)(esp + 0x8u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06c62;
    { u32 A = esi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06c62;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06bcau); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06bcau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a06bd6;
    eax = 0xf8a728u;
L_a06bd6:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa06bdcu); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa06bdcu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0xc8u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, eax);
    if (zf) goto L_a06c08;
    eax = e.sr32(esp + 0xc0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06c01u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06c01u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06c08u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06c08u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a06c08:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x98u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06c22u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06c22u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a06c2e;
    eax = 0xf8a728u;
L_a06c2e:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa06c34u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa06c34u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x98u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, eax);
    if (zf) goto L_a06c78;
    eax = e.sr32(esp + 0x90u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06c59u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06c59u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06c60u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06c60u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_a06c78;
L_a06c62:;
    eax = ebx;
    goto L_a06c6b;
L_a06c66:;
    eax = 0xf8a728u;
L_a06c6b:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa06c71u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa06c71u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, eax);
L_a06c78:;
    ecx = e.sr32(esp + 0x24u);
    { e.retslot(esp - 4, 0xa06c81u); CallRet r = e.call(0x9653b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa06c81u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreateFromLuaIndex
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a06e38;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw32(esp + 0x6cu, esi);
    e.sw32(esp + 0x70u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06ca0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06ca0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x68u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06cbe;
    ecx = e.sr32(esp + 0x64u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06cbbu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06cbbu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06cbe:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0xe4u, 0x6u);
    e.sw32(esp + 0x4cu, esi);
    e.sw32(esp + 0x50u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06cdbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06cdbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x48u);
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06cf9;
    edx = e.sr32(esp + 0x44u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d3cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06cf6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06cf6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06cf9:;
    eax = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0xe4u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06d17u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06d17u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xe4u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06d33u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06d33u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edi = eax;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x9u);
    if (zf) goto L_a06d6d;
    ecx = e.sr32(ebp + 0xcu);
    ebx = e.r32(ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + ebx;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06d53u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06d53u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(ebp + 0xcu);
    eax = e.r32(edi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06d66u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06d66u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x54u);
    esp = (u32)(esp + 0xcu);
L_a06d6d:;
    ecx = e.sr32(esp + 0xb4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x8u);
    if (zf) goto L_a06d9a;
    eax = e.sr32(esp + 0xb0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06d93u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06d93u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06d9au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06d9au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a06d9a:;
    ecx = e.sr32(esp + 0xa4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x7u);
    if (zf) goto L_a06dc7;
    eax = e.sr32(esp + 0xa0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06dc0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06dc0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06dc7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06dc7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a06dc7:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x6u);
    if (zf) goto L_a06dea;
    eax = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06de3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06de3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06deau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06deau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a06dea:;
    ecx = e.sr32(esp + 0x68u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x3u);
    if (zf) goto L_a06e11;
    eax = e.sr32(esp + 0x64u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06e0au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06e0au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06e11u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06e11u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a06e11:;
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x0u);
    if (zf) goto L_a0727a;
    eax = e.sr32(esp + 0x1cu);
    eax = (u32)(eax + 0x1u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    goto L_a0726e;
L_a06e38:;
    ecx = esi;
    { e.retslot(esp - 4, 0xa06e3fu); CallRet r = e.call(0x951f10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa06e3fu, 0); edx = r.edx; eax = r.eax; }   // 
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a07240;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw32(esp + 0x64u, edi);
    e.sw32(esp + 0x68u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06e60u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06e60u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x60u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06e7e;
    ecx = e.sr32(esp + 0x5cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd18c14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06e7bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06e7bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06e7e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0xe4u, 0xau);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06e9bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06e9bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06eb9;
    edx = e.sr32(esp + 0x2cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd08b78u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06eb6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06eb6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06eb9:;
    esi = e.r32(esi + 0x54u);
    eax = esi;
    e.sw8(esp + 0xdcu, 0xbu);
    e.sw32(esp + 0x4cu, edi);
    e.sw32(esp + 0x50u, edi);
    edx = eax + 0x1u;
L_a06ed1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a06ed1; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06ee8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06ee8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x50u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06f02;
    ecx = e.sr32(esp + 0x4cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06effu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06effu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06f02:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw8(esp + 0xe4u, 0xcu);
    e.sw32(esp + 0x44u, edi);
    e.sw32(esp + 0x48u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06f1fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06f1fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06f3d;
    edx = e.sr32(esp + 0x3cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d24u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06f3au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06f3au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06f3d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x19u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0xe4u, 0xdu);
    e.sw32(esp + 0x3cu, edi);
    e.sw32(esp + 0x40u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06f5au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06f5au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x38u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a06f78;
    eax = e.sr32(esp + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa06f75u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa06f75u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a06f78:;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0xe4u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06f96u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06f96u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xbcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xe4u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06fb2u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06fb2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xacu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xe4u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06fceu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06fceu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x9cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xe4u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa06feau); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa06feau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = e.sr32(esp + 0x24u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xe4u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa07006u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa07006u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x7cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0xe4u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0701fu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0701fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edi = eax;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x14u);
    if (zf) goto L_a07059;
    ecx = e.sr32(ebp + 0xcu);
    ebx = e.r32(ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + ebx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0703fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0703fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edx = e.sr32(ebp + 0xcu);
    ecx = e.r32(edi + 0x4u);
    eax = e.r32(edx + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07052u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07052u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x44u);
    esp = (u32)(esp + 0xcu);
L_a07059:;
    ecx = e.sr32(esp + 0x7cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x13u);
    if (zf) goto L_a07080;
    eax = e.sr32(esp + 0x78u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07079u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07079u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07080u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07080u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07080:;
    ecx = e.sr32(esp + 0x8cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x12u);
    if (zf) goto L_a070ad;
    eax = e.sr32(esp + 0x88u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa070a6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa070a6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa070adu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa070adu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a070ad:;
    ecx = e.sr32(esp + 0x9cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x11u);
    if (zf) goto L_a070da;
    eax = e.sr32(esp + 0x98u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa070d3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa070d3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa070dau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa070dau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a070da:;
    ecx = e.sr32(esp + 0xacu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x10u);
    if (zf) goto L_a07107;
    eax = e.sr32(esp + 0xa8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07100u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07100u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07107u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07107u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07107:;
    ecx = e.sr32(esp + 0xbcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0xfu);
    if (zf) goto L_a07134;
    eax = e.sr32(esp + 0xb8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0712du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0712du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07134u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07134u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07134:;
    ecx = e.sr32(esp + 0xccu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0xeu);
    if (zf) goto L_a07161;
    eax = e.sr32(esp + 0xc8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0715au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0715au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07161u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07161u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07161:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0xdu);
    if (zf) goto L_a07184;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0717du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0717du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07184u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07184u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07184:;
    ecx = e.sr32(esp + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0xcu);
    if (zf) goto L_a071ab;
    eax = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa071a4u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa071a4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa071abu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa071abu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a071ab:;
    ecx = e.sr32(esp + 0x50u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0xbu);
    if (zf) goto L_a071d2;
    eax = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa071cbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa071cbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa071d2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa071d2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a071d2:;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0xau);
    if (zf) goto L_a071f9;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa071f2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa071f2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa071f9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa071f9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a071f9:;
    ecx = e.sr32(esp + 0x60u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x3u);
    if (zf) goto L_a07220;
    eax = e.sr32(esp + 0x5cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07219u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07219u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07220u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07220u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07220:;
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x0u);
    if (zf) goto L_a0727a;
    eax = e.sr32(esp + 0x1cu);
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    goto L_a0726e;
L_a07240:;
    ecx = e.sr32(esp + 0x6cu);
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0724eu); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0724eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.sr32(ebp + 0x8u);
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0725bu); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0725bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xdcu, 0x0u);
    if (zf) goto L_a0727a;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_a0726e:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07273u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07273u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0727au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0727au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0727a:;
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a068e0; }
    edi = 0u;
L_a07287:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xdcu, 0xffffffffu);
    if (zf) goto L_a072b1;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa072aau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa072aau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa072b1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa072b1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a072b1:;
    ecx = e.sr32(esp + 0xd4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xa0b420 BSP_AiDebug_WriteVsTableFrom: 1054 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a0b420(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1664u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x464u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1c4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x27u, 0x0u);
    eax = ecx;
    edx = (u32)(edx - ecx);
L_a0b455:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    e.w8(edx + eax, (u8)ecx);
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b455; }
    ecx = esp + 0x1c8u;
    edx = ecx + 0x1u;
    goto L_a0b470;
L_a0b470:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    ecx = (u32)(ecx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b470; }
    ecx = (u32)(ecx - edx);
    edx = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x20u);
    if ((zf||sf!=of)) goto L_a0b4a4;
L_a0b483:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + edx + 0x1c8u));
    { u8 A = (u8)eax, B = (u8)(0x28u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b496;
    { u8 A = (u8)eax, B = (u8)(0x29u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b496;
    { u8 A = (u8)eax, B = (u8)(0x2cu); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0b49d;
L_a0b496:;
    e.sw8(esp + edx + 0x1c8u, (u8)ebx);
L_a0b49d:;
    edx = (u32)(edx + 0x1u);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b483; }
L_a0b4a4:;
    eax = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a0c1cd;
    edi = edi;
L_a0b4b0:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0b4d6;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b4b0; }
    ecx = e.sr32(esp + 0x474u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a0b4d6:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0c1cd;
    edi = esp + eax + 0x1c8u;
L_a0b4e5:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b50b;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b4e5; }
    ecx = e.sr32(esp + 0x474u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a0b50b:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0c1cd;
    e.sw8(esp + eax + 0x1c8u, 0x0u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0c1cd;
L_a0b526:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0b54c;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b526; }
    ecx = e.sr32(esp + 0x474u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a0b54c:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0c1cd;
    ebp = esp + eax + 0x1c8u;
    e.sw32(esp + 0x38u, ebp);
L_a0b560:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b572;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b560; }
    goto L_a0b5b3;
L_a0b572:;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0b5b3;
    e.sw8(esp + eax + 0x1c8u, 0x0u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a0b5b3;
L_a0b585:;
    { u8 A = e.sr8(esp + eax + 0x1c8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0b595;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b585; }
L_a0b595:;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + eax + 0x1ccu;
    { u32 V = 0xce3954u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0b5a9u); CallRet r = e.call(0xbf75b3u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0b5a9u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x27u, (zf) ? 1 : 0);
L_a0b5b3:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi));
    { u8 A = (u8)eax, B = (u8)(0x30u); u8 R = (u8)(A - B); sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_a0b5c1;
    { u8 A = (u8)eax, B = (u8)(0x39u); u8 R = (u8)(A - B); zf = R == 0; sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_a0b5c1;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_a0b5c3;
L_a0b5c1:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_a0b5c3:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(ebp));
    { u8 A = (u8)eax, B = (u8)(0x30u); u8 R = (u8)(A - B); sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_a0b5d3;
    { u8 A = (u8)eax, B = (u8)(0x39u); u8 R = (u8)(A - B); zf = R == 0; sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    e.sw8(esp + 0x33u, 0x1u);
    if ((zf||sf!=of)) goto L_a0b5d8;
L_a0b5d3:;
    e.sw8(esp + 0x33u, 0x0u);
L_a0b5d8:;
    ecx = e.r32(0xe188a8u);
    edx = esp + 0xa0u;
    ecx = (u32)(ecx + 0x1a0cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b5f1u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b5f1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce5880u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x484u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b610u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b610u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xa0u;
    e.sw8(esp + 0x47cu, 0x2u);
    { e.retslot(esp - 4, 0xa0b624u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b624u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xb4u;
    { e.retslot(esp - 4, 0xa0b630u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b630u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0c1b6;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd0u;
    { u32 V = 0xd21ee0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0b64cu); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0b64cu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd8u;
    { u32 V = 0xd15b38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b65eu); CallRet r = e.call(0xbf838eu, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b65eu, 0); eax = r.eax; edx = r.edx; }   // _fopen
    esi = eax;
    eax = 0u;
    e.sw32(esp + 0x94u, esi);
    e.sw32(esp + 0x88u, eax);
    e.sw32(esp + 0x8cu, eax);
    e.sw32(esp + 0x90u, eax);
    e.sw32(esp + 0x6cu, eax);
    e.sw32(esp + 0x70u, eax);
    e.sw32(esp + 0x74u, eax);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xe8u;
    { u32 V = 0xd21e80u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x4a4u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0b6aeu); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0b6aeu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xf0u;
    esp = (u32)(esp + 0x28u);
    ecx = eax + 0x1u;
    goto L_a0b6c0;
L_a0b6c0:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b6c0; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax - ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0b6dcu); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0b6dcu, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b703;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b6e9u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b6e9u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x3cu, eax);
    esp = (u32)(esp + 0x4u);
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b6feu); CallRet r = e.call(0x442190u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b6feu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_a0b8c8;
L_a0b703:;
    eax = edi;
    edx = eax + 0x1u;
L_a0b708:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b708; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; eax = R; (void)R; }
    esi = eax;
    if (sf) goto L_a0b740;
    ecx = esp + 0x2c8u;
    edi = (u32)(edi - ecx);
L_a0b720:;
    edx = edi + esi;
    eax = (u32)(i32)(int8_t)e.sr8(esp + edx + 0x2c8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b731u); CallRet r = e.call(0xbf924eu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b731u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; esi = R; (void)R; }
    e.sw8(esp + esi + 0x2c9u, (u8)eax);
    if (!sf) { e.tick(); goto L_a0b720; }
L_a0b740:;
    esi = 0u;
    goto L_a0b750;
L_a0b750:;
    ecx = e.r32(esi * 4 + 0xe0cd80u);
    eax = esp + 0x2c8u;
    edi = edi;
L_a0b760:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0b780;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b77c;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x1u));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx + 0x1u)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0b780;
    eax = (u32)(eax + 0x2u);
    ecx = (u32)(ecx + 0x2u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b760; }
L_a0b77c:;
    eax = 0u;
    goto L_a0b785;
L_a0b780:;
    { u32 A = eax, B = (u32)(eax); u32 C = cf ? 1 : 0; u32 R = (u32)(A - B - C); cf = (u64)A < (u64)B + C; eax = R; (void)R; }
    eax = (u32)(eax - 0xffffffffu - (cf ? 1u : 0u));
L_a0b785:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b796;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x61u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b750; }
    goto L_a0b8c8;
L_a0b796:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = esi;
    if ((sf!=of)) goto L_a0b8c8;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0xa0b7a9u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b7a9u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebp = 0u;
    e.sw8(esp + 0x47cu, 0x6u);
    e.sw32(esp + 0x34u, ebp);
L_a0b7b7:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0b7ccu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0b7ccu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x480u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b7deu); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b7deu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0xa0u;
    e.sw8(esp + 0x47cu, 0x6u);
    { e.retslot(esp - 4, 0xa0b7f2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b7f2u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0xa0b7fbu); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b7fbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b8a0;
    { u8 A = e.sr8(esp + 0x27u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0b837;
    { e.retslot(esp - 4, 0xa0b80fu); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b80fu, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    esi = e.r32(eax + ebp * 4 + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = eax + 0x4u;
    if ((sf!=of)) goto L_a0b826;
    edx = esi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b826u); CallRet r = e.call(0x437bd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b826u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClassRegistry_ResizeCache
L_a0b826:;
    eax = e.r32(edi);
    ecx = e.r32(eax + esi * 4);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xf8a0bdu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b8a0;
L_a0b837:;
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = ebp;
    { e.retslot(esp - 4, 0xa0b840u); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b840u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b84au); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b84au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b8a0;
    esi = e.sr32(esp + 0x70u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x74u);
    if (zf) goto L_a0b87b;
    ecx = e.sr32(esp + 0x78u);
    eax = edx;
    eax = (u32)(eax - esi);
    ecx = (u32)(ecx - esi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0b87b;
    eax = edx;
    eax = (u32)(eax + 0x4u);
    e.w32(edx, ebp);
    e.sw32(esp + 0x74u, eax);
    goto L_a0b8a0;
L_a0b87b:;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = edx;
    if ((cf||zf)) goto L_a0b886;
    { e.retslot(esp - 4, 0xa0b886u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b886u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0b886:;
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x70u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0b8a0u); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0b8a0u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_a0b8a0:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(0x100u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x34u, ebp);
    if ((sf!=of)) { e.tick(); goto L_a0b7b7; }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x47cu, 0x5u);
    { e.retslot(esp - 4, 0xa0b8c4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b8c4u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebp = e.sr32(esp + 0x38u);
L_a0b8c8:;
    { u8 A = e.sr8(esp + 0x33u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b934;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b8d5u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b8d5u, 0); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp + 0x58u);
    edi = e.sr32(esp + 0x5cu);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, eax);
    if (zf) goto L_a0b90c;
    edx = e.sr32(esp + 0x5cu);
    ecx = edi;
    ecx = (u32)(ecx - esi);
    edx = (u32)(edx - esi);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0b90c;
    ecx = edi;
    ecx = (u32)(ecx + 0x4u);
    e.w32(edi, eax);
    e.sw32(esp + 0x58u, ecx);
    goto L_a0bb0c;
L_a0b90c:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a0b915;
    { e.retslot(esp - 4, 0xa0b915u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b915u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0b915:;
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x54u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0b92fu); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0b92fu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    goto L_a0bb0c;
L_a0b934:;
    eax = ebp;
    edx = eax + 0x1u;
L_a0b940:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b940; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; eax = R; (void)R; }
    esi = eax;
    if (sf) goto L_a0b980;
    edi = ebp;
    eax = esp + 0x2c8u;
    edi = (u32)(edi - eax);
    ebx = ebx;
L_a0b960:;
    ecx = edi + esi;
    edx = (u32)(i32)(int8_t)e.sr8(esp + ecx + 0x2c8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0b971u); CallRet r = e.call(0xbf924eu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0b971u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; esi = R; (void)R; }
    e.sw8(esp + esi + 0x2c9u, (u8)eax);
    if (!sf) { e.tick(); goto L_a0b960; }
L_a0b980:;
    esi = 0u;
    goto L_a0b990;
L_a0b990:;
    ecx = e.r32(esi * 4 + 0xe0cd80u);
    eax = esp + 0x2c8u;
    edi = edi;
L_a0b9a0:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0b9c0;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b9bc;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x1u));
    { u8 A = (u8)edx, B = (u8)(e.r8(ecx + 0x1u)); u8 R = (u8)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!zf) goto L_a0b9c0;
    eax = (u32)(eax + 0x2u);
    ecx = (u32)(ecx + 0x2u);
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0b9a0; }
L_a0b9bc:;
    eax = 0u;
    goto L_a0b9c5;
L_a0b9c0:;
    { u32 A = eax, B = (u32)(eax); u32 C = cf ? 1 : 0; u32 R = (u32)(A - B - C); cf = (u64)A < (u64)B + C; eax = R; (void)R; }
    eax = (u32)(eax - 0xffffffffu - (cf ? 1u : 0u));
L_a0b9c5:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0b9d6;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x61u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a0b990; }
    goto L_a0bb0c;
L_a0b9d6:;
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebx = esi;
    if ((sf!=of)) goto L_a0bb0e;
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0xa0b9ebu); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0b9ebu, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ebp = 0u;
    e.sw8(esp + 0x47cu, 0x8u);
    e.sw32(esp + 0x34u, ebp);
L_a0ba00:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xa4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0ba15u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0ba15u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x480u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0ba27u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0ba27u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0xa0u;
    e.sw8(esp + 0x47cu, 0x8u);
    { e.retslot(esp - 4, 0xa0ba3bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ba3bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0xa0ba44u); CallRet r = e.call(0xb661b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ba44u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsTable
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bae8;
    { u8 A = e.sr8(esp + 0x27u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0ba7f;
    { e.retslot(esp - 4, 0xa0ba58u); CallRet r = e.call(0x437f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ba58u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClassRegistry_GetSingleton
    esi = e.r32(eax + ebp * 4 + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = eax + 0x4u;
    if ((sf!=of)) goto L_a0ba6f;
    ecx = esi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0ba6fu); CallRet r = e.call(0x437bd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0ba6fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClassRegistry_ResizeCache
L_a0ba6f:;
    edx = e.r32(edi);
    eax = e.r32(edx + esi * 4);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xf8a0bdu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bae8;
L_a0ba7f:;
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = ebp;
    { e.retslot(esp - 4, 0xa0ba88u); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0ba88u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0ba92u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0ba92u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bae8;
    esi = e.sr32(esp + 0x54u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.sr32(esp + 0x58u);
    if (zf) goto L_a0bac3;
    ecx = e.sr32(esp + 0x5cu);
    eax = edx;
    eax = (u32)(eax - esi);
    ecx = (u32)(ecx - esi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0bac3;
    eax = edx;
    eax = (u32)(eax + 0x4u);
    e.w32(edx, ebp);
    e.sw32(esp + 0x58u, eax);
    goto L_a0bae8;
L_a0bac3:;
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = edx;
    if ((cf||zf)) goto L_a0bace;
    { e.retslot(esp - 4, 0xa0baceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0baceu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0bace:;
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x54u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0bae8u); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0bae8u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_a0bae8:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(0x100u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x34u, ebp);
    if ((sf!=of)) { e.tick(); goto L_a0ba00; }
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x47cu, 0x5u);
    { e.retslot(esp - 4, 0xa0bb0cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bb0cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_a0bb0c:;
    edi = 0u;
L_a0bb0e:;
    esi = 0u;
    e.sw32(esp + 0x34u, esi);
L_a0bb14:;
    ecx = e.sr32(esp + 0x70u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0c148;
    eax = e.sr32(esp + 0x74u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0c148;
    ecx = e.r32(ecx + esi * 4);
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    { e.retslot(esp - 4, 0xa0bb3bu); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bb3bu, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edx = e.r32(eax);
    e.sw32(esp + 0x8cu, eax);
    ecx = eax;
    eax = e.r32(edx + 0x18u);
    esi = 0x1u;
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8cu, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0bb59u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0bb59u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bb69;
    esi = 0x2u;
    e.sw32(esp + 0x88u, esi);
L_a0bb69:;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x64u, edi);
    if ((zf||sf!=of)) goto L_a0c138;
L_a0bb75:;
    { u32 A = e.sr32(esp + 0x88u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a0bb94;
    { u32 A = e.sr32(esp + 0x64u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0bb8d;
    eax = 0xd08e64u;
    goto L_a0bb99;
L_a0bb8d:;
    eax = 0xce5604u;
    goto L_a0bb99;
L_a0bb94:;
    eax = 0xce3a0cu;
L_a0bb99:;
    ecx = e.sr32(esp + 0x8cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0bba6u); CallRet r = e.call(0xa02010u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0bba6u, 0); edx = r.edx; eax = r.eax; }   // BSP_AiDebug_NameOrEmpty
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd0u;
    { u32 V = 0xd21ec0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0bbb9u); CallRet r = e.call(0xbf7a6au, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0bbb9u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd8u;
    esp = (u32)(esp + 0x10u);
    edx = eax + 0x1u;
L_a0bbc6:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0bbc6; }
    ebx = e.sr32(esp + 0x28u);
    eax = (u32)(eax - edx);
    esi = eax;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bd6e;
    ebp = 0u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0bd2d;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bc04;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bbfdu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bbfdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bc04u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bc04u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0bc04:;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x28u, ebp);
L_a0bc0c:;
    eax = 0xf8a728u;
L_a0bc11:;
    ecx = e.sr32(esp + 0x7cu);
    ebx = e.sr32(esp + 0x28u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0bc23u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0bc23u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp + 0x10u);
    ebp = 0u;
    e.sw32(esp + 0x40u, ebp);
    e.sw32(esp + 0x44u, ebp);
    e.sw32(esp + 0x48u, ebp);
    e.sw8(esp + 0x47cu, 0xau);
L_a0bc40:;
    ecx = e.sr32(esp + 0x54u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bd93;
    eax = e.sr32(esp + 0x58u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0bd93;
    ecx = e.r32(ecx + ebp * 4);
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    { e.retslot(esp - 4, 0xa0bc67u); CallRet r = e.call(0x964790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bc67u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreate
    edx = esp + 0x3c8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    edi = eax;
    e.sw8(esp + 0x3ccu, 0x0u);
    e.sw32(esp + 0x400u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0bc8du); CallRet r = e.call(0xa07b60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0bc8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x44u);
    { u32 A = e.sr32(esp + 0x40u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = eax;
    if ((cf||zf)) goto L_a0bca2;
    { e.retslot(esp - 4, 0xa0bc9eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bc9eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x44u);
L_a0bca2:;
    ecx = esp + 0x3cu;
    ebx = ecx;
    ecx = esi - 0x78u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x9cu, esi);
    if (!(cf||zf)) goto L_a0bcbc;
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x40u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a0bcc1;
L_a0bcbc:;
    { e.retslot(esp - 4, 0xa0bcc1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bcc1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0bcc1:;
    esi = (u32)(esi + 0xffffff88u);
    { u32 A = esi, B = (u32)(e.r32(ebx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a0bcce;
    { e.retslot(esp - 4, 0xa0bcceu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bcceu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0bcce:;
    eax = e.r32(edi + 0x5cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0bcda;
    eax = 0xf8a728u;
L_a0bcda:;
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bce3u); CallRet r = e.call(0xbf9280u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bce3u, 0); eax = r.eax; edx = r.edx; }   // _strncpy
    ebx = e.sr32(esp + 0x98u);
    eax = 0u;
    e.w32(esi + 0x34u, eax);
    e.w32(esi + 0x4cu, eax);
    eax = e.sr32(esp + 0x70u);
    edx = e.r32(edi + 0x134u);
    esp = (u32)(esp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0bd08u); CallRet r = e.call(0xa08460u, ecx, A, 2, RET_ST0, edx); e.popchk(0xa0bd08u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Ai_TargetWeight
    e.wf(esi + 0x50u, st32(s0));
    edx = e.r32(ebx);
    eax = e.r32(edx + 0x1cu);
    ecx = ebx;
    { e.retslot(esp - 4, 0xa0bd14u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bd14u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xa0bd1bu); CallRet r = e.call(0x9fdf30u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa0bd1bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Ai_ClassWeightForClassId
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x50u)));
    ebx = e.sr32(esp + 0x28u);
    ebp = (u32)(ebp + 0x1u);
    e.wf(esi + 0x64u, st32(s0));
    e.tick(); goto L_a0bc40;
L_a0bd2d:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa0bd35u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bd35u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0bd3fu); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0bd3fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_a0bd5c;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bd55u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bd55u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bd5cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bd5cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0bd5c:;
    ebp = edi;
    ebx = esi;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x28u, ebx);
    e.w8(esi + edi, 0x0u);
    goto L_a0bd72;
L_a0bd6e:;
    ebp = e.sr32(esp + 0x2cu);
L_a0bd72:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a0bc0c; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bd89u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bd89u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    eax = ebp;
    e.tick(); goto L_a0bc11;
L_a0bd93:;
    edi = e.sr32(esp + 0x44u);
    { u32 A = e.sr32(esp + 0x40u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a0bda2;
    { e.retslot(esp - 4, 0xa0bda2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bda2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0bda2:;
    esi = e.sr32(esp + 0x40u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x44u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a0bdb1;
    { e.retslot(esp - 4, 0xa0bdb1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0bdb1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a0bdb1:;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    ecx = edx;
    { u32 A = ecx; u32 R = A >> 31; ecx = R; }
    ecx = (u32)(ecx + edx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0bdd2u); CallRet r = e.call(0xa04b40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0bdd2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.sr32(esp + 0x40u);
    edi = e.sr32(esp + 0x44u);
    ebp = 0u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0bde4;
    eax = 0u;
    goto L_a0bdfb;
L_a0bde4:;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
L_a0bdfb:;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x38u, eax);
    e.sw32(esp + 0x68u, ebp);
    if ((zf||sf!=of)) goto L_a0c0ff;
    e.sw32(esp + 0x60u, ebp);
    ebp = e.sr32(esp + 0x2cu);
L_a0be13:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0be34;
    ecx = edi;
    ecx = (u32)(ecx - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = e.sr32(esp + 0x68u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a0be41;
L_a0be34:;
    { e.retslot(esp - 4, 0xa0be39u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0be39u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edi = e.sr32(esp + 0x44u);
    esi = e.sr32(esp + 0x40u);
L_a0be41:;
    edx = e.sr32(esp + 0x60u);
    x0 = X{{e.r32(esi + edx + 0x50u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a23cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    eax = esi + edx;
    e.sw32(esp + 0x98u, eax);
    if ((cf||zf)) goto L_a0c0e3;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0be81;
    edi = (u32)(edi - esi);
    eax = 0x88888889u;
    { i64 P = (i64)(i32)eax * (i32)(edi); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    edx = (u32)(edx + edi);
    { u32 A = edx; u32 R = (u32)((i32)A >> 6); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = e.sr32(esp + 0x68u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_a0be8a;
L_a0be81:;
    { e.retslot(esp - 4, 0xa0be86u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0be86u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    esi = e.sr32(esp + 0x40u);
L_a0be8a:;
    eax = e.sr32(esp + 0x60u);
    esi = (u32)(esi + eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xccu;
    { u32 V = 0xd21db8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bea3u); CallRet r = e.call(0xbf7a6au, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bea3u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xd4u;
    esp = (u32)(esp + 0xcu);
    e.sw8(esp + 0xf0u, 0x0u);
    edx = eax + 0x1u;
L_a0beb8:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0beb8; }
    eax = (u32)(eax - edx);
    esi = eax;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bf2d;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0bef2;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bee4;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0beddu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0beddu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bee4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bee4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0bee4:;
    ebp = 0u;
    ebx = 0u;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x28u, ebx);
    goto L_a0bf43;
L_a0bef2:;
    edi = esi + 0x1u;
    { e.retslot(esp - 4, 0xa0befau); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0befau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0bf04u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0bf04u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_a0bf1d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bf16u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bf16u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bf1du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bf1du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0bf1d:;
    ebp = edi;
    ebx = esi;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x28u, ebx);
    e.w8(esi + edi, 0x0u);
L_a0bf2d:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0bf43;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bf40u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bf40u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0bf43:;
    eax = e.sr32(esp + 0x98u);
    s0 = ld(e.rf(eax + 0x64u));
    esp = (u32)(esp - 0x10u);
    e.sw64f(esp + 0x8u, s0);
    s0 = ld(e.rf(eax + 0x50u));
    eax = esp + 0xd8u;
    e.sw64f(esp, s0);
    { u32 V = 0xd21eacu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xa0bf6cu); CallRet r = e.call(0xbf7a6au, ecx, A, 6, RET_EAX, edx); e.popchk(0xa0bf6cu, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    eax = esp + 0xe0u;
    esp = (u32)(esp + 0x18u);
    e.sw32(esp + 0x90u, 0x0u);
    e.sw32(esp + 0x94u, 0x0u);
    edx = eax + 0x1u;
L_a0bf90:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a0bf90; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0bfaau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0bfaau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x94u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x90u);
    if (zf) goto L_a0bfd1;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bfceu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bfceu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0bfd1:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xbu);
    if (zf) goto L_a0c007;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + ebx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    ebp = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0bfeeu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0bfeeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebp);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0bffcu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0bffcu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x34u);
    ebp = e.sr32(esp + 0x38u);
    esp = (u32)(esp + 0xcu);
L_a0c007:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xau);
    if (zf) goto L_a0c026;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c01fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c01fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c026u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c026u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0c026:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    e.sw32(esp + 0x88u, esi);
    e.sw32(esp + 0x8cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0c046u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0c046u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x84u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp + 0x80u);
    if (zf) goto L_a0c06a;
    edx = esi + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c067u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c067u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0c06a:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xcu);
    if (zf) goto L_a0c0a0;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + ebx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    ebp = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0c087u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0c087u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebp);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c095u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c095u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x34u);
    ebp = e.sr32(esp + 0x38u);
    esp = (u32)(esp + 0xcu);
L_a0c0a0:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0xau);
    if (zf) goto L_a0c0bf;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c0b8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c0b8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c0bfu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c0bfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0c0bf:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = ebp;
    if (!zf) goto L_a0c0ca;
    eax = 0xf8a728u;
L_a0c0ca:;
    edx = e.sr32(esp + 0x7cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa0c0d8u); CallRet r = e.call(0xbfb08bu, ecx, A, 4, RET_EAX, edx); e.popchk(0xa0c0d8u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x54u);
    esi = e.sr32(esp + 0x50u);
    esp = (u32)(esp + 0x10u);
L_a0c0e3:;
    eax = e.sr32(esp + 0x68u);
    e.sw32(esp + 0x60u, (u32)(e.sr32(esp + 0x60u) + 0x78u));
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x38u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x68u, eax);
    if ((sf!=of)) { e.tick(); goto L_a0be13; }
    ebp = 0u;
L_a0c0ff:;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0x5u);
    if (zf) goto L_a0c114;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0c111u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0c111u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a0c114:;
    eax = e.sr32(esp + 0x64u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x88u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x40u, ebp);
    e.sw32(esp + 0x44u, ebp);
    e.sw32(esp + 0x48u, ebp);
    e.sw32(esp + 0x64u, eax);
    if ((sf!=of)) { e.tick(); goto L_a0bb75; }
L_a0c138:;
    e.sw32(esp + 0x34u, (u32)(e.sr32(esp + 0x34u) + 0x1u));
    esi = e.sr32(esp + 0x34u);
    edi = 0u;
    e.tick(); goto L_a0bb14;
L_a0c148:;
    eax = e.sr32(esp + 0x7cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0c152u); CallRet r = e.call(0xbf8081u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0c152u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x30u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x47cu, 0x4u);
    if (zf) goto L_a0c17c;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c175u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c175u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0c17cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0c17cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0c17c:;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0c18d;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0c18au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0c18au, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a0c18d:;
    eax = e.sr32(esp + 0x70u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, edi);
    e.sw32(esp + 0x58u, edi);
    e.sw32(esp + 0x5cu, edi);
    if (zf) goto L_a0c1aa;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0c1a7u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0c1a7u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a0c1aa:;
    e.sw32(esp + 0x70u, edi);
    e.sw32(esp + 0x74u, edi);
    e.sw32(esp + 0x78u, edi);
L_a0c1b6:;
    ecx = esp + 0xb4u;
    e.sw32(esp + 0x47cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xa0c1cdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa0c1cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_a0c1cd:;
    ecx = e.sr32(esp + 0x474u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9fec40 BSP_AiKey4_Less: 27 lenh exe, ret 0x8
template <int PC, class E> CallRet l_9fec40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    ecx = e.sr32(esp + 0x8u);
    edx = e.r32(eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx);
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!cf) goto L_9fec57;
L_9fec51:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_9fec57:;
    if (!(cf||zf)) goto L_9fec79;
    edx = e.r32(eax + 0x4u);
    esi = e.r32(ecx + 0x4u);
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_9fec51; }
    if ((!zf&&sf==of)) goto L_9fec79;
    edx = e.r32(eax + 0x8u);
    esi = e.r32(ecx + 0x8u);
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_9fec51; }
    if (!(cf||zf)) goto L_9fec79;
    eax = e.r32(eax + 0xcu);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0xcu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_9fec51; }
L_9fec79:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9c1fd0 BSP_BotStateFollow_Tick: 229 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9c1fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x68u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    eax = e.r32(ebp + 0x4u);
    ecx = e.r32(eax + 0x18u);
    ebx = 0x2u;
    e.w8(ecx + 0x26cu, (u8)ebx);
    ecx = ebp;
    { e.retslot(esp - 4, 0x9c1fefu); CallRet r = e.call(0x9bfd70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1fefu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateFollow_UpdateStationPoint
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c234e;
    eax = e.r32(ebp + 0x4u);
    ecx = e.r32(eax + 0x4u);
    { u8 A = e.r8(ecx + 0xc25u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c200f;
    { u32 A = e.r32(ecx + 0xc20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_9c2066;
L_9c200f:;
    eax = e.r32(eax + 0x18u);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x2d0u, ebx);
    e.w32(eax + 0x2bcu, x0.u[0]);
    edx = e.r32(ebp + 0x4u);
    eax = e.r32(edx + 0x18u);
    e.w32(eax + 0x2c4u, x0.u[0]);
    ecx = 0x1u;
    e.w32(eax + 0x2ccu, ecx);
    ebp = e.r32(ebp + 0x4u);
    edx = e.r32(ebp + 0x8u);
    eax = e.r32(ebp + 0x18u);
    s0 = ld(e.rf(edx + 0x190u));
    ebp = e.sr32(esp); esp += 4;
    e.wf(eax + 0x2b4u, st32(s0));
    e.w8(eax + 0x2b0u, 0x0u);
    e.w32(eax + 0x2d8u, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x68u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9c2066:;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9c206du); CallRet r = e.call(0x9bfee0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c206du, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateFollow_SteerGeometry
    s0 = ld(e.srf(esp + 0x74u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c207cu); CallRet r = e.call(0x9bee30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c207cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotStateFollow_CommandStep
    { u8 A = e.r8(ebp + 0x85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    x2 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_9c211d;
    eax = e.r32(ebp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c211d;
    x1 = X{{e.r32(eax + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c20a9;
    x0 = x1;
    goto L_9c20b5;
L_9c20a9:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x1.u[0]));
L_9c20b5:;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce3800u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x8u, x0.u[0]);
    if (!(cf||zf)) goto L_9c2102;
    ecx = (u32)e.r16(0xf876b8u);
    { u8 A = e.r8(eax + ecx * 8 + 0x9c2u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c2102;
    s0 = ld(e.srf(esp + 0x8u));
    edx = e.r32(ebp + 0x4u);
    eax = e.r32(edx + 0x4u);
    s0 = xadd<PC>(s0, s0);
    s1 = 1.0;
    e.w8(eax + 0x844u, 0x1u);
    ecx = e.r32(ebp + 0x4u);
    s0 = xsub<PC>(s1, s0);
    edx = e.r32(ecx + 0x4u);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(edx + 0x840u, st32(s0));
    goto L_9c211d;
L_9c2102:;
    eax = e.r32(ebp + 0x4u);
    ecx = e.r32(eax + 0x4u);
    e.w8(ecx + 0x844u, 0x0u);
    edx = e.r32(ebp + 0x4u);
    eax = e.r32(edx + 0x4u);
    e.w32(eax + 0x840u, x2.u[0]);
L_9c211d:;
    s0 = ld(e.rf(ebp + 0x74u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0x74u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_9c22ba;
    s1 = xsub<PC>(ld(e.rf(ebp + 0x70u)), s1);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    s0 = xadd<PC>(s0, s1);
    e.wf(ebp + 0x74u, st32(s0));
    { u8 A = e.r8(ebp + 0x85u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9c22f3;
    { u8 A = e.r8(ebp + 0x84u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_9c2170;
    ecx = e.r32(ebp + 0x4u);
    edx = e.r32(ecx + 0xcu);
    ecx = e.r32(edx + 0x3d0u);
    { e.retslot(esp - 4, 0x9c2165u); CallRet r = e.call(0x7b8ee0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c2165u, 0); edx = r.edx; eax = r.eax; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c22ee;
    x2 = X{{0u, 0u, 0u, 0u}};
L_9c2170:;
    eax = e.r32(ebp + 0x4u);
    e.w32(ebp + 0x7cu, x2.u[0]);
    e.w32(ebp + 0x78u, x2.u[0]);
    ecx = e.r32(eax + 0xcu);
    ecx = e.r32(ecx + 0x3d0u);
    e.sw32(esp + 0x10u, x2.u[0]);
    { e.retslot(esp - 4, 0x9c2191u); CallRet r = e.call(0x414e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c2191u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetDerivedAffineInverse
    edx = e.r32(ebp + 0x4u);
    esi = eax;
    eax = e.r32(edx + 0x4u);
    ecx = 0x10u;
    edi = esp + 0x38u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.r32(eax + 0x54u);
    { e.retslot(esp - 4, 0x9c21acu); CallRet r = e.call(0x8053c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c21acu, 0); eax = r.eax; edx = r.edx; }   // BSP_Recon_EnsureSlot
    edi = e.r32(eax + 0xde8u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c22ee;
    ebx = ebx;
L_9c21c0:;
    ecx = e.r32(edi + 0x8u);
    esi = e.r32(ecx + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c22e3;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c21d9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c21d9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c22e3;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c21f1;
    ecx = esi;
    { e.retslot(esp - 4, 0x9c21f1u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c21f1u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c21f1:;
    x0 = X{{e.r32(esi + 0xfcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x100u), 0u, 0u, 0u}};
    ecx = esp + 0x38u;
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x104u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    ecx = esp + 0x30u;
    e.sw32(esp + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c222du); CallRet r = e.call(0x414d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c222du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_TransformAffinePointViaScratch
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x1cu, x0.u[0]);
    if ((cf||zf)) goto L_9c22e3;
    edx = e.r32(ebp + 0x4u);
    s0 = ld(e.srf(esp + 0x1cu));
    esi = e.r32(edx + 0x1cu);
    s1 = ld(e.rf(esi + 0x34u));
    s1 = xmul<PC>(s1, e.r64f(0xcec160u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c22e1;
    s1 = ld(e.srf(esp + 0x14u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = xdiv<PC>(s1, s0);
    ecx = esp + 0x20u;
    e.sw32(esp + 0x28u, x0.u[0]);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x18u)), s0);
    e.swf(esp + 0x24u, st32(s0));
    { e.retslot(esp - 4, 0x9c2295u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c2295u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s1 = ld(e.rf(esi + 0x38u));
    s1 = xmul<PC>(s1, e.r64f(0xce3d78u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c22e1;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c22c1;
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c22dd;
    goto L_9c22c3;
L_9c22ba:;
    s0 = xsub<PC>(s0, s1);
    e.wf(ebp + 0x74u, st32(s0));
    goto L_9c2313;
L_9c22c1:;
L_9c22c3:;
    x0 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(ebp + 0x80u, x0.u[0]);
L_9c22dd:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_9c22e3;
L_9c22e1:;
L_9c22e3:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_9c21c0; }
L_9c22ee:;
    x2 = X{{0u, 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
L_9c22f3:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w8(ebp + 0x84u, (u8)ebx);
    if (zf) goto L_9c2313;
    eax = e.r32(ebp + 0x4u);
    ecx = e.r32(eax + 0x4u);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(ecx + 0x914u, x0.u[0]);
L_9c2313:;
    { u8 A = e.r8(ebp + 0x84u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edx = e.r32(ebp + 0x4u);
    eax = e.r32(edx + 0x1cu);
    if (zf) goto L_9c232a;
    x2 = X{{e.r32(0xce3958u), 0u, 0u, 0u}};
L_9c232a:;
    e.w32(eax + 0x4cu, x2.u[0]);
    { u8 A = e.r8(ebp + 0x85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9c234e;
    eax = e.r32(ebp + 0x4u);
    eax = e.r32(eax + 0x18u);
    { u8 A = e.r8(eax + 0x268u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c234e;
    e.w8(eax + 0x2e5u, 0x0u);
L_9c234e:;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x68u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa10000 BSP_AiCommand_Idle_CloneForGroup: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a10000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa10007u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa10007u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a1001e;
    ecx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x4u, ecx);
    e.w32(eax, 0xd229e0u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_a1001e:;
    eax = 0u;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa2be70 BSP_AiGroup_OrderRetreat: 31 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a2be70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x564cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x8u);
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2be82u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2be82u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bebd;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2be8eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2be8eu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2bea2;
    e.w32(eax + 0x4u, esi);
    e.w32(eax, 0xd22a60u);
    edi = eax;
    goto L_a2bea4;
L_a2bea2:;
    edi = 0u;
L_a2bea4:;
    ecx = e.r32(esi + 0x564cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2beb6;
    eax = e.r32(ecx);
    edx = e.r32(eax);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2beb6u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2beb6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a2beb6:;
    e.w32(esi + 0x564cu, edi);
    edi = e.sr32(esp); esp += 4;
L_a2bebd:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9fc000 BSP_BotPathLegManager_Register: 136 lenh exe, ret 0x8
template <int PC, class E> CallRet l_9fc000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb0fd8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x9fc021u); CallRet r = e.call(0x9fb010u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fc021u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotPathLegLock_Get
    ebp = e.r32(eax + 0x4u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, ebp);
    e.sw32(esp + 0xcu, 0xce37fcu);
    e.sw32(esp + 0x10u, ebp);
    if (zf) goto L_9fc043;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fc03fu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x9fc03fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebp + 0x18u, (u32)(e.r32(ebp + 0x18u) + 0x1u));
L_9fc043:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 A = e.sr32(esp + 0x3cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(esi + 0x8u);
    ecx = e.r32(esi + 0x4u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    eax = (u32)(eax + ecx);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x0u);
    if (zf) goto L_9fc0b8;
    edx = ecx + 0xcu;
L_9fc067:;
    eax = e.r32(ecx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fc085;
    { u8 A = e.r8(eax + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9fc085;
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x3cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9fc190;
    ecx = (u32)(ecx + 0x10u);
    edx = (u32)(edx + 0x10u);
    goto L_9fc0ab;
L_9fc085:;
    eax = e.r32(esi + 0x8u);
    edi = e.r32(esi + 0x4u);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    eax = eax + edi - 0x10u;
    edi = e.r32(eax);
    e.w32(ecx, edi);
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(edx - 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edx - 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(edx, st32(s0));
    e.w32(esi + 0x8u, (u32)(e.r32(esi + 0x8u) + 0xffffffffu));
L_9fc0ab:;
    eax = e.r32(esi + 0x8u);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    eax = (u32)(eax + e.r32(esi + 0x4u));
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_9fc067; }
L_9fc0b8:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fc190;
    eax = e.sr32(esp + 0x40u);
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = e.r32(esi + 0xcu);
    { u32 A = e.r32(esi + 0x8u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, x0.u[0]);
    if (!zf) goto L_9fc15a;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0xcu, eax);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fc0fcu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fc0fcu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x8u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    if ((cf||zf)) goto L_9fc147;
    edi = 0xfffffff4u;
    ecx = ebx + 0xcu;
    edi = (u32)(edi - ebx);
L_9fc112:;
    eax = ecx - 0xcu;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fc13c;
    eax = e.r32(esi + 0x4u);
    eax = (u32)(eax + edi);
    s0 = ld(e.rf(eax + ecx + 0x4u));
    ebp = e.r32(eax + ecx);
    eax = (u32)(eax + ecx);
    e.wf(ecx - 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.w32(ecx - 0xcu, ebp);
    ebp = e.sr32(esp + 0x10u);
    e.wf(ecx - 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(ecx, st32(s0));
L_9fc13c:;
    edx = (u32)(edx + 0x1u);
    ecx = (u32)(ecx + 0x10u);
    { u32 A = edx, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_9fc112; }
L_9fc147:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fc157;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fc154u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fc154u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_9fc157:;
    e.w32(esi + 0x4u, ebx);
L_9fc15a:;
    eax = e.r32(esi + 0x8u);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_9fc18c;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x3cu);
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(eax, ecx);
    e.w32(eax + 0xcu, x0.u[0]);
L_9fc18c:;
    e.w32(esi + 0x8u, (u32)(e.r32(esi + 0x8u) + 0x1u));
L_9fc190:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_9fc1a1;
    e.w32(ebp + 0x18u, (u32)(e.r32(ebp + 0x18u) + 0xffffffffu));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fc1a1u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x9fc1a1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_9fc1a1:;
    ecx = e.sr32(esp + 0x24u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xa07fb0 BSP_AiGroup_MinSpeed: 30 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_a07fb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb1408u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    e.sw32(esp + 0xcu, esi);
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x14u, esi);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa07fe5u); CallRet r = e.call(0xa07e40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa07fe5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_BuildEntityRecords
    ecx = esp + 0x8u;
    { e.retslot(esp - 4, 0xa07feeu); CallRet r = e.call(0xa07c10u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa07feeu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiGroupRecords_MinSpeed
    e.swf(esp + 0x4u, st32(s0));
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.sr32(esp); esp += 4;
    if (zf) goto L_a08004;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa08001u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa08001u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a08004:;
    ecx = e.sr32(esp + 0x14u);
    s0 = ld(e.srf(esp));
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0xa2e720 BSP_AiGroups_ComposePass: 540 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a2e720(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb28f6u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xb4u);
    { u32 A = e.r32(0xf8aa80u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0x1u;
    if ((cf||zf)) goto L_a2e7e8;
L_a2e757:;
    eax = e.r32(0xf8aa7cu);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e767;
    { e.retslot(esp - 4, 0xa2e767u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e767u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2e767:;
    eax = e.r32(0xf8aa70u);
    ebp = e.r32(esi + 0x8u);
    edi = e.r32(eax);
L_a2e771:;
    { u32 A = edi, B = (u32)(e.r32(0xf8aa70u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e79a;
    eax = e.r32(edi + 0x8u);
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e789;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e789u); CallRet r = e.call(0xa2b8f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e789u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_ScoreList_Remove
L_a2e789:;
    { u32 A = edi, B = (u32)(e.r32(0xf8aa70u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e796;
    { e.retslot(esp - 4, 0xa2e796u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e796u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2e796:;
    edi = e.r32(edi);
    e.tick(); goto L_a2e771;
L_a2e79a:;
    { u32 A = esi, B = (u32)(e.r32(0xf8aa7cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e7af;
    { e.retslot(esp - 4, 0xa2e7a7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e7a7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    { u32 A = esi, B = (u32)(e.r32(0xf8aa7cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e7cd;
L_a2e7af:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    e.w32(eax, ecx);
    edx = e.r32(esi);
    eax = e.r32(esi + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.w32(edx + 0x4u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e7c4u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e7c4u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(0xf8aa80u, (u32)(e.r32(0xf8aa80u) - ebx));
L_a2e7cd:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e7db;
    edx = e.sr32(ebp);
    eax = e.r32(edx);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e7dbu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e7dbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a2e7db:;
    { u32 A = e.r32(0xf8aa80u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) { e.tick(); goto L_a2e757; }
L_a2e7e8:;
    ecx = e.r32(0xf8aa70u);
    esi = e.r32(ecx);
L_a2e7f0:;
    { u32 A = esi, B = (u32)(e.r32(0xf8aa70u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e81a;
    edi = e.r32(esi + 0x8u);
    ecx = edi;
    { e.retslot(esp - 4, 0xa2e802u); CallRet r = e.call(0xa2dde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e802u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_EvictInvalidMembers
    ecx = edi;
    { e.retslot(esp - 4, 0xa2e809u); CallRet r = e.call(0xa2e260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e809u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_SplitDetachedMembers
    { u32 A = esi, B = (u32)(e.r32(0xf8aa70u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e816;
    { e.retslot(esp - 4, 0xa2e816u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2e816u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2e816:;
    esi = e.r32(esi);
    e.tick(); goto L_a2e7f0;
L_a2e81a:;
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x19ccu);
    edi = e.r32(eax + 0x64u);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = 0x2u;
    if (zf) goto L_a2e894;
L_a2e835:;
    esi = e.r32(edi + 0x8u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e88d;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e88d;
    { u8 A = e.r8(esi + 0x60u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e88d;
    { u8 A = e.r8(esi + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e88d;
    { u32 A = e.r32(esi + 0x16cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e88d;
    { u32 A = e.r32(esi + 0x54u), B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a2e88d;
    { u32 V = 0x5660u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e868u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e868u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xccu, 0x0u);
    if (zf) goto L_a2e886;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e886u); CallRet r = e.call(0xa2dfa0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e886u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Construct
L_a2e886:;
    e.sw32(esp + 0xccu, ebx);
L_a2e88d:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2e835; }
L_a2e894:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ecx + 0x19ccu);
    edi = e.r32(edx + 0x13cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e90f;
    ebx = ebx;
L_a2e8b0:;
    esi = e.r32(edi + 0x8u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e908;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e908;
    { u8 A = e.r8(esi + 0x60u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e908;
    { u8 A = e.r8(esi + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e908;
    { u32 A = e.r32(esi + 0x16cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e908;
    { u32 A = e.r32(esi + 0x54u), B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_a2e908;
    { u32 V = 0x5660u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e8e3u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e8e3u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xccu, 0x1u);
    if (zf) goto L_a2e901;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e901u); CallRet r = e.call(0xa2dfa0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e901u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Construct
L_a2e901:;
    e.sw32(esp + 0xccu, ebx);
L_a2e908:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2e8b0; }
L_a2e90f:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19ccu);
    edi = e.r32(ecx + 0x358u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e97a;
L_a2e924:;
    esi = e.r32(edi + 0x8u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e973;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e973;
    { u8 A = e.r8(esi + 0x60u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e973;
    { u8 A = e.r8(esi + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e973;
    { u32 A = e.r32(esi + 0x16cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e973;
    { u32 V = 0x5660u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e952u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e952u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xccu, ebp);
    if (zf) goto L_a2e96c;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e96cu); CallRet r = e.call(0xa2dfa0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e96cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Construct
L_a2e96c:;
    e.sw32(esp + 0xccu, ebx);
L_a2e973:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2e924; }
L_a2e97a:;
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x19ccu);
    edi = e.r32(eax + 0x364u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = 0x3u;
    if (zf) goto L_a2e9eb;
L_a2e995:;
    esi = e.r32(edi + 0x8u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2e9e4;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e9e4;
    { u8 A = e.r8(esi + 0x60u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e9e4;
    { u8 A = e.r8(esi + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e9e4;
    { u32 A = e.r32(esi + 0x16cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2e9e4;
    { u32 V = 0x5660u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e9c3u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e9c3u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xccu, ebp);
    if (zf) goto L_a2e9dd;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2e9ddu); CallRet r = e.call(0xa2dfa0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2e9ddu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Construct
L_a2e9dd:;
    e.sw32(esp + 0xccu, ebx);
L_a2e9e4:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2e995; }
L_a2e9eb:;
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ecx + 0x19ccu);
    edi = e.r32(edx + 0x160u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ea5c;
    ebp = 0x4u;
L_a2ea06:;
    esi = e.r32(edi + 0x8u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ea55;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ea55;
    { u8 A = e.r8(esi + 0x60u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ea55;
    { u8 A = e.r8(esi + 0x5eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ea55;
    { u32 A = e.r32(esi + 0x16cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ea55;
    { u32 V = 0x5660u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ea34u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2ea34u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xccu, ebp);
    if (zf) goto L_a2ea4e;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ea4eu); CallRet r = e.call(0xa2dfa0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2ea4eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Construct
L_a2ea4e:;
    e.sw32(esp + 0xccu, ebx);
L_a2ea55:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2ea06; }
L_a2ea5c:;
    ebp = 0xf8a9ecu;
L_a2ea61:;
    ecx = e.sr32(ebp);
    ebx = e.r32(ecx);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.sw8(esp + 0x17u, (u8)eax);
L_a2ea70:;
    { u32 A = ebx, B = (u32)(e.sr32(ebp)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2eae6;
    eax = e.r32(ebx + 0x8u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if (zf) goto L_a2eacd;
    { u8 A = e.sr8(esp + 0x17u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edx = e.sr32(ebp);
    esi = e.r32(edx);
    if (!zf) goto L_a2eacd;
L_a2ea91:;
    { u32 A = esi, B = (u32)(e.sr32(ebp)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2eacd;
    edi = e.r32(esi + 0x8u);
    { u32 A = e.r32(edi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2eab0;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2eaacu); CallRet r = e.call(0xa2c8d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2eaacu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_CanAutoMerge
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2eabe;
L_a2eab0:;
    { u32 A = esi, B = (u32)(e.sr32(ebp)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2eaba;
    { e.retslot(esp - 4, 0xa2eabau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2eabau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2eaba:;
    esi = e.r32(esi);
    e.tick(); goto L_a2ea91;
L_a2eabe:;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2eac8u); CallRet r = e.call(0xa2db80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2eac8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Merge
    e.sw8(esp + 0x17u, 0x1u);
L_a2eacd:;
    { u32 A = ebx, B = (u32)(e.sr32(ebp)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ead7;
    { e.retslot(esp - 4, 0xa2ead7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ead7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2ead7:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x17u));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(ebx);
    if (zf) { e.tick(); goto L_a2ea70; }
    e.tick(); goto L_a2ea61;
L_a2eae6:;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2ea61; }
    ebp = (u32)(ebp + 0xcu);
    { u32 A = ebp, B = (u32)(0xf8aa4cu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a2ea61; }
    ecx = e.r32(0xe188a8u);
    { e.retslot(esp - 4, 0xa2eb08u); CallRet r = e.call(0x4bca50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2eb08u, 0); edx = r.edx; eax = r.eax; }   // BSP_Game_GetEffectiveGameMode
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_a2ee7e;
    eax = e.r32(0xf8aa64u);
L_a2eb16:;
    edi = e.r32(eax);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0u);
    e.sw8(esp + 0x17u, (u8)ecx);
    e.sw32(esp + 0x28u, edi);
L_a2eb22:;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ee76;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    esi = e.r32(eax);
    ebx = e.r32(edi + 0x8u);
    e.sw32(esp + 0x30u, esi);
    if (!zf) goto L_a2ee51;
    goto L_a2eb40;
L_a2eb40:;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ee51;
    ebp = e.r32(esi + 0x8u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ee18;
    { u32 A = e.r32(ebx + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ee18;
    { u32 A = e.sr32(ebp + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ee18;
    eax = e.r32(ebx + 0x5640u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2eb7e;
    { e.retslot(esp - 4, 0xa2eb7eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2eb7eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2eb7e:;
    ecx = e.sr32(ebp + 0x5640u);
    edi = e.r32(esi + 0x8u);
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2eb92;
    { e.retslot(esp - 4, 0xa2eb92u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2eb92u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2eb92:;
    esi = e.r32(esi + 0x8u);
    ecx = edi;
    { e.retslot(esp - 4, 0xa2eb9cu); CallRet r = e.call(0x9ffd70u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa2eb9cu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Entity_AiClassWeight
    e.sw64f(esp + 0x18u, s0);
    ecx = esi;
    { e.retslot(esp - 4, 0xa2eba7u); CallRet r = e.call(0x9ffd70u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa2eba7u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Entity_AiClassWeight
    s1 = e.sr64f(esp + 0x18u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a2ee13;
    { u32 A = e.sr32(ebp + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ebc8;
    edi = 0xf87574u;
    goto L_a2ecb7;
L_a2ebc8:;
    edx = e.sr32(ebp + 0x5640u);
    esi = e.r32(edx);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ebd9;
    { e.retslot(esp - 4, 0xa2ebd9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ebd9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2ebd9:;
    esi = e.r32(esi + 0x8u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ecb1;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ebf5;
    { e.retslot(esp - 4, 0xa2ebf5u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ebf5u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a2ebf5:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ec11;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2ec0fu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2ec0fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_a2ec14;
L_a2ec11:;
    eax = esi + 0x74u;
L_a2ec14:;
    s0 = ld(e.rf(eax));
    e.wf(esi + 0xccu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0xd0u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0xd4u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(esi + 0xd8u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(esi + 0xdcu, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(esi + 0xe0u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(esi + 0xe4u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(esi + 0xe8u, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(esi + 0xecu, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(esi + 0xf0u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(esi + 0xf4u, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(esi + 0xf8u, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(esi + 0xfcu, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(esi + 0x100u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(esi + 0x104u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    e.wf(esi + 0x108u, st32(s0));
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_a2ecb1:;
    edi = esi + 0xfcu;
L_a2ecb7:;
    { u32 A = e.r32(ebx + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ecca;
    eax = 0xf87574u;
    goto L_a2edbc;
L_a2ecca:;
    ecx = e.r32(ebx + 0x5640u);
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ecdb;
    { e.retslot(esp - 4, 0xa2ecdbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ecdbu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2ecdb:;
    esi = e.r32(esi + 0x8u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2edb6;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ecf7;
    { e.retslot(esp - 4, 0xa2ecf7u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ecf7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a2ecf7:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2ed16;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2ed14u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2ed14u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_a2ed19;
L_a2ed16:;
    eax = esi + 0x74u;
L_a2ed19:;
    s0 = ld(e.rf(eax));
    e.wf(esi + 0xccu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0xd0u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0xd4u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(esi + 0xd8u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(esi + 0xdcu, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(esi + 0xe0u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(esi + 0xe4u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(esi + 0xe8u, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(esi + 0xecu, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(esi + 0xf0u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(esi + 0xf4u, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(esi + 0xf8u, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(esi + 0xfcu, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(esi + 0x100u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(esi + 0x104u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    e.wf(esi + 0x108u, st32(s0));
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
L_a2edb6:;
    eax = esi + 0xfcu;
L_a2edbc:;
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.rf(edi)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x8u)));
    e.swf(esp + 0x3cu, st32(s0));
    { e.retslot(esp - 4, 0xa2edd3u); CallRet r = e.call(0xa371a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2edd3u, 0); eax = r.eax; edx = r.edx; }   // BSP_Ai_ActiveModeTuning
    s0 = ld(e.rf(eax + 0x208u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = ld(e.srf(esp + 0x18u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a2ee3b;
L_a2ee13:;
    eax = e.r32(0xf8aa64u);
L_a2ee18:;
    esi = e.sr32(esp + 0x30u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ee2a;
    { e.retslot(esp - 4, 0xa2ee25u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ee25u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xf8aa64u);
L_a2ee2a:;
    ecx = e.r32(esi);
    edi = e.sr32(esp + 0x28u);
    e.sw32(esp + 0x30u, ecx);
    esi = ecx;
    e.tick(); goto L_a2eb40;
L_a2ee3b:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2ee43u); CallRet r = e.call(0xa2db80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2ee43u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_Merge
    eax = e.r32(0xf8aa64u);
    edi = e.sr32(esp + 0x28u);
    e.sw8(esp + 0x17u, 0x1u);
L_a2ee51:;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2ee5f;
    { e.retslot(esp - 4, 0xa2ee5au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ee5au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.r32(0xf8aa64u);
L_a2ee5f:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x17u));
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(edi);
    e.sw32(esp + 0x28u, edi);
    if (zf) { e.tick(); goto L_a2eb22; }
    e.tick(); goto L_a2eb16;
L_a2ee76:;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2eb16; }
L_a2ee7e:;
    ebp = 0u;
    esi = 0xf8a9ecu;
L_a2ee85:;
    edx = e.r32(esi);
    e.w32(0xe0e344u, ebp);
    edi = e.r32(edx);
L_a2ee90:;
    { u32 A = edi, B = (u32)(e.r32(esi)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2eea9;
    ecx = e.r32(edi + 0x8u);
    { e.retslot(esp - 4, 0xa2ee9cu); CallRet r = e.call(0xa2c790u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2ee9cu, 0); eax = r.eax; edx = r.edx; }   // BSP_AiGroup_MemberPass
    { u32 A = edi, B = (u32)(e.r32(esi)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2eea5;
    { e.retslot(esp - 4, 0xa2eea5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2eea5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2eea5:;
    edi = e.r32(edi);
    e.tick(); goto L_a2ee90;
L_a2eea9:;
    esi = (u32)(esi + 0xcu);
    ebp = (u32)(ebp + 0x1u);
    { u32 A = esi, B = (u32)(0xf8aa4cu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a2ee85; }
    ecx = e.sr32(esp + 0xc4u);
    edi = e.sr32(esp); esp += 4;
    e.w32(0xe0e344u, 0xffffffffu);
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa11530 BSP_AiCommand_RetreatPickDirection: 95 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a11530(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x2cu);
    s0 = 0.0;
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, e.r64f(0xd22c70u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x34u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x28u, st32(s0));
    edi = ecx;
    eax = e.r32(edi + 0x4u);
    ecx = 0u;
    { u32 A = e.r32(eax + 0x5638u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = (ecx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw32(esp + 0x10u, x0.u[0]);
    ebp = ecx;
L_a11570:;
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(edi + 0x4u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s1 = e.r64f(0xd22c70u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x2cu, st32(s0));
    if (!zf) goto L_a115b9;
    eax = 0xf87574u;
    goto L_a115e3;
L_a115b9:;
    edx = e.r32(eax + 0x5640u);
    esi = e.r32(edx);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a115ca;
    { e.retslot(esp - 4, 0xa115cau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa115cau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a115ca:;
    esi = e.r32(esi + 0x8u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a115dd;
    ecx = esi;
    { e.retslot(esp - 4, 0xa115ddu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa115ddu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a115dd:;
    eax = esi + 0xfcu;
L_a115e3:;
    s0 = ld(e.rf(eax + 0x4u));
    edx = ebp;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    ecx = esp + 0x30u;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(eax));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x38u, st32(s0));
    { e.retslot(esp - 4, 0xa1161eu); CallRet r = e.call(0xa01230u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa1161eu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Ai_NetDangerAtPoint
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a1165c;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(ebx, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(ebx + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.w32(ebx + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
L_a1165c:;
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, e.r64f(0xcec730u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = e.r64f(0xce3828u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) { e.tick(); goto L_a11570; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    eax = ebx;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa04910 BSP_AiPowerup_ScoreForTeam: 40 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_a04910(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(0xe188a8u);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ecx = e.r32(eax + 0x19ccu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = edx;
    e.sw32(esp + 0xcu, x0.u[0]);
    if (zf) goto L_a04962;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_a04934:;
    edi = e.r32(esi + 0x8u);
    { u32 A = e.r32(edi + 0x54u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a0495a;
    edx = ebx;
    ecx = edi;
    { e.retslot(esp - 4, 0xa04945u); CallRet r = e.call(0x8e35f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa04945u, 0); eax = r.eax; edx = r.edx; }   // BSP_PowerupClass_ScopeAcceptsUnit
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0495a;
    edx = ebx;
    ecx = edi;
    { e.retslot(esp - 4, 0xa04952u); CallRet r = e.call(0xa046c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa04952u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiPowerup_ScoreForUnit
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s0));
L_a0495a:;
    esi = e.r32(esi + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a04934; }
    edi = e.sr32(esp); esp += 4;
L_a04962:;
    s0 = ld(e.srf(esp + 0xcu));
    esi = e.sr32(esp); esp += 4;
    s0 = xmul<PC>(s0, e.r64f(0xd04380u));
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp));
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0x9c18c0 BSP_BotStateMoveTo_Tick: 201 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9c18c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x28u);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esi = e.r32(edi + 0x2cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, x0.u[0]);
    if (zf) goto L_9c198a;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c18ec;
    ecx = esi;
    { e.retslot(esp - 4, 0x9c18ecu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c18ecu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c18ec:;
    x0 = X{{e.r32(esi + 0xfcu), 0u, 0u, 0u}};
    eax = e.r32(edi + 0x4u);
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x100u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x104u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    esi = e.r32(eax + 0x4u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c192c;
    ecx = esi;
    { e.retslot(esp - 4, 0x9c192cu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c192cu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c192c:;
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0xfcu)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x104u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c197f;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0xcu, st32(s0));
    goto L_9c198a;
L_9c197f:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
L_9c198a:;
    edx = e.r32(edi);
    s0 = ld(e.srf(esp + 0xcu));
    eax = e.r32(edx + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c199bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c199bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(edi + 0x4u);
    ebx = e.r32(ecx + 0x4u);
    { u8 A = e.r8(ebx + 0xc25u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = edi + 0x4u;
    if (zf) goto L_9c19e7;
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = ecx;
    eax = e.r32(edx + 0x18u);
    e.w32(eax + 0x2bcu, x0.u[0]);
    e.w32(eax + 0x2d0u, 0x2u);
    eax = e.r32(esi);
    eax = e.r32(eax + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x2c4u, x0.u[0]);
    e.w32(eax + 0x2ccu, 0x1u);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9c19e7:;
    { u32 A = e.r32(edi + 0x2cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9c1b69;
    s0 = ld(e.rf(edi + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edi + 0x30u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c1a19;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    goto L_9c1a1f;
L_9c1a19:;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
L_9c1a1f:;
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, x0.u[0]);
    if (!zf) goto L_9c1a35;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9c1a35u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1a35u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1a35:;
    s0 = ld(e.rf(ebx + 0x100u));
    x0 = X{{e.r32(0xceb4d4u), 0u, 0u, 0u}};
    s0 = xsub<PC>(e.r64f(0xd1f8d0u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = e.r64f(0xce3938u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c1a65;
    e.sw32(esp + 0x10u, x0.u[0]);
    goto L_9c1a71;
L_9c1a65:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x1.u[0]);
L_9c1a71:;
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xsub<PC>(s1, e.r64f(0xce47a0u));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c1a91;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
L_9c1a91:;
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s1 = e.r64f(0xcf0dd8u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c1aaf;
    x0 = X{{e.r32(0xcffd60u), 0u, 0u, 0u}};
L_9c1aaf:;
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x14u)));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xd06bb4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce7804u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xcf6560u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce7638u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9c1af8u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9c1af8u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(edi + 0x38u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9c1b1cu); CallRet r = e.call(0x9fba50u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9c1b1cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PilotBot_CommandCruiseAltitude
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c1b28u); CallRet r = e.call(0x9f9e40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c1b28u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PilotBot_CommandHeadingToPoint
    { e.retslot(esp - 4, 0x9c1b2du); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1b2du, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x670u));
    edx = e.r32(esi);
    ecx = e.r32(edx + 0x1cu);
    e.wf(ecx + 0x40u, st32(s0));
    esi = e.r32(esi);
    edi = e.r32(esi + 0x18u);
    esi = e.r32(esi + 0x1cu);
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1b4au); CallRet r = e.call(0x99b630u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c1b4au, 0); edx = r.edx; eax = r.eax; s0 = r.st0; }   // BSP_PilotCommand_GetPitchTargetOrLive
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c1b55u); CallRet r = e.call(0x9a1a20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c1b55u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotTask_CommandedHeading
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c1b60u); CallRet r = e.call(0x9fabe0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9c1b60u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Bot_SetDirectionFromHeadingPitch
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9c1b69:;
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = ecx;
    eax = e.r32(edx + 0x18u);
    e.w32(eax + 0x2c4u, x0.u[0]);
    ecx = 0x1u;
    e.w32(eax + 0x2ccu, ecx);
    eax = e.r32(esi);
    eax = e.r32(eax + 0x18u);
    e.w32(eax + 0x2bcu, x0.u[0]);
    e.w32(eax + 0x2d0u, 0x2u);
    edx = e.r32(esi);
    { u32 A = e.r32(edx + 0x10u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9c1bab;
    eax = edx;
    edx = e.r32(eax + 0x10u);
    e.w8(edx + 0x7cu, (u8)ecx);
L_9c1bab:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9c1c30 BSP_BotApproachMoveTo_Construct: 111 lenh exe, ret 0x8
template <int PC, class E> CallRet l_9c1c30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcaf71bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x9c1c57u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1c57u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x37cu));
    ebp = e.sr32(esp + 0x38u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c1c6du); CallRet r = e.call(0x9f9ce0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9c1c6du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotApproach_ConstructSpeedReference
    e.w32(esi, 0xd209ccu);
    { e.retslot(esp - 4, 0x9c1c78u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1c78u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x540u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c1c94u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9c1c94u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x2cu, st32(s0));
    edi = e.sr32(esp + 0x3cu);
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1ca3u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1ca3u, 0); eax = r.eax; edx = r.edx; }   // 
    ebx = esi + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c1caeu); CallRet r = e.call(0x4bef00u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c1caeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_InterfaceRequest_Construct
    e.w32(ebx, 0xce3cf0u);
    s0 = ld(e.rf(edi + 0x4u));
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    esp = (u32)(esp - 0x8u);
    e.wf(esi + 0x4cu, st32(s0));
    ebx = 0u;
    s0 = ld(e.rf(edi + 0xcu));
    ecx = ebx + 0x1u;
    e.wf(esi + 0x50u, st32(s0));
    e.sw32(esp + 0x38u, ebx);
    s0 = ld(e.rf(0xce3800u));
    e.w32(esi + 0x54u, x0.u[0]);
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c1cf3u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9c1cf3u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = -s0;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.wf(esi + 0x58u, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x60u, x0.u[0]);
    x0 = X{{e.r32(0xceb4d4u), 0u, 0u, 0u}};
    e.w8(esi + 0x5cu, (u8)ebx);
    e.w32(esi + 0x68u, x0.u[0]);
    if (zf) goto L_9c1d9d;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9c1d1fu); CallRet r = e.call(0x7b8ad0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1d1fu, 0); edx = r.edx; eax = r.eax; }   // BSP_Unit_IsSquadronFlightLeader
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c1d9d;
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c1d32;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9c1d32u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1d32u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1d32:;
    s0 = ld(e.rf(ebp + 0xfcu));
    ecx = esp + 0x14u;
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x48u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(ebp + 0x104u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x50u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0x9c1d65u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c1d65u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    ecx = e.r32(esi + 0x8u);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(ecx + 0x268u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x3cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c1d90;
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
L_9c1d90:;
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xdiv<PC>(s0, ld(e.rf(ecx + 0x18cu)));
    e.wf(esi + 0x60u, st32(s0));
L_9c1d9d:;
    ecx = esi;
    { e.retslot(esp - 4, 0x9c1da4u); CallRet r = e.call(0x9beba0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1da4u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotApproach_RefreshTarget
    ecx = e.sr32(esp + 0x28u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9c9990 BSP_BotStateRetreatLeave_Tick: 58 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9c9990(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x4u);
    s0 = ld(e.rf(eax + 0x5cu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s1 = ld(e.rf(eax + 0x58u));
    esi = ecx + 0x4u;
    eax = (u32)(eax + 0x58u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c99cf;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x8u, st32(s0));
    goto L_9c99d1;
L_9c99cf:;
L_9c99d1:;
    ecx = e.r32(esi);
    eax = e.r32(ecx + 0x18u);
    ecx = e.r32(ecx + 0x8u);
    s0 = ld(e.rf(ecx + 0x190u));
    e.w8(eax + 0x2b0u, 0x0u);
    e.wf(eax + 0x2b4u, st32(s0));
    e.w32(eax + 0x2d8u, 0x1u);
    s0 = 1.0;
    edx = e.r32(esi);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(edx + 0x2cu));
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c9a0eu); CallRet r = e.call(0x9fb800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9c9a0eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchFromAltitude
    eax = e.r32(esi);
    eax = e.r32(eax + 0x18u);
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.w32(eax + 0x2c0u, x0.u[0]);
    e.w32(eax + 0x2ccu, 0x2u);
    { e.retslot(esp - 4, 0x9c9a30u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c9a30u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x66cu));
    esi = e.r32(esi);
    edi = e.r32(esi + 0x1cu);
    ecx = e.r32(esi + 0x18u);
    e.wf(edi + 0x40u, st32(s0));
    { e.retslot(esp - 4, 0x9c9a46u); CallRet r = e.call(0x99b630u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c9a46u, 0); edx = r.edx; eax = r.eax; s0 = r.st0; }   // BSP_PilotCommand_GetPitchTargetOrLive
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = edi;
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c9a5bu); CallRet r = e.call(0x9fabe0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9c9a5bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Bot_SetDirectionFromHeadingPitch
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa03760 BSP_AiCapture_UnitArrivalValue: 99 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_a03760(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = edx;
    esi = ecx;
    { e.retslot(esp - 4, 0xa0376eu); CallRet r = e.call(0xa03510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa0376eu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Ai_UnitCaptureWeight
    e.swf(esp + 0xcu, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a03782;
    ecx = edi;
    { e.retslot(esp - 4, 0xa03782u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa03782u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a03782:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a03792;
    ecx = esi;
    { e.retslot(esp - 4, 0xa03792u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa03792u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a03792:;
    s0 = ld(e.rf(esi + 0xfcu));
    ecx = esp + 0x18u;
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x100u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x100u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0xa037cbu); CallRet r = e.call(0x9ffc10u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa037cbu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Math_HorizontalLength
    e.swf(esp + 0x10u, st32(s0));
    s0 = (double)(i32)e.r32(edi + 0x7a0u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a038ac;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa037f6u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa037f6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0380a;
    eax = e.r32(esi + 0x538u);
    x0 = X{{e.r32(eax + 0x500u), 0u, 0u, 0u}};
    goto L_a0382c;
L_a0380a:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa03815u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa03815u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a03829;
    ecx = e.r32(esi + 0x35cu);
    x0 = X{{e.r32(ecx + 0x188u), 0u, 0u, 0u}};
    goto L_a0382c;
L_a03829:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_a0382c:;
    s0 = e.r64f(0xd7a3a0u);
    e.sw32(esp + 0x8u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_a03896;
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x14u)));
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    { e.retslot(esp - 4, 0xa03855u); CallRet r = e.call(0xa371a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa03855u, 0); eax = r.eax; edx = r.edx; }   // BSP_Ai_ActiveModeTuning
    s0 = ld(e.rf(eax + 0x198u));
    eax = (u32)(eax + 0x198u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 1.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_a0387a;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_a03880;
L_a0387a:;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
L_a03880:;
    e.sw32(esp + 0x14u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_a038a0;
    s0 = s2;
    s0 = s1;
L_a03896:;
    edi = e.sr32(esp); esp += 4;
    s0 = 0.0;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
L_a038a0:;
    s1 = xdiv<PC>(s2, s1);
    s0 = xsub<PC>(s0, s1);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0xcu, st32(s0));
L_a038ac:;
    s0 = ld(e.srf(esp + 0xcu));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0xa07f60 BSP_AiHintWeight_SetGlobal: 10 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a07f60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = esp;
    e.sw32(esp, ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = 0xf8a740u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa07f72u); CallRet r = e.call(0x975c40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa07f72u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.w32(eax, x0.u[0]);
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa0fea0 BSP_AiCommand_DefendPosition_IsType: 9 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a0fea0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(0xbu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0feb3;
    { u32 A = eax, B = (u32)(0xau); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0feb3;
    eax = 0u;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_a0feb3:;
    eax = 0x1u;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa105c0 BSP_AiCommand_PatrolTo_CloneForGroup: 21 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a105c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa105cau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa105cau, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a105f4;
    s0 = ld(e.rf(esi + 0x8u));
    ecx = e.sr32(esp + 0x8u);
    e.wf(eax + 0x8u, st32(s0));
    e.w32(eax + 0x4u, ecx);
    s0 = ld(e.rf(esi + 0xcu));
    e.w32(eax, 0xd22b3cu);
    e.wf(eax + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x10u));
    esi = e.sr32(esp); esp += 4;
    e.wf(eax + 0x10u, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_a105f4:;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa13080 BSP_AiCommand_FindNearestEnemyGroup: 143 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a13080(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x30u);
    eax = e.r32(ecx + 0x4u);
    e.sw32(esp + 0x8u, ecx);
    ecx = 0u;
    { u32 A = e.r32(eax + 0x5638u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_a130ab;
    eax = 0xf87574u;
    goto L_a130d5;
L_a130ab:;
    edx = e.r32(eax + 0x5640u);
    edi = e.r32(edx);
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a130bc;
    { e.retslot(esp - 4, 0xa130bcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa130bcu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a130bc:;
    edi = e.r32(edi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a130cf;
    ecx = edi;
    { e.retslot(esp - 4, 0xa130cfu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa130cfu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a130cf:;
    eax = edi + 0xfcu;
L_a130d5:;
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, x0.u[0]);
    if (zf) goto L_a13131;
    s0 = ld(e.rf(eax));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x30u, st32(s0));
L_a13131:;
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    eax = esi + esi * 2;
    ebx = eax * 4 + 0xf8aa48u;
    eax = e.r32(ebx + 0x4u);
    eax = e.r32(eax);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x10u, 0x0u);
    ebp = eax;
L_a13158:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.r32(ebx + 0x4u);
    e.sw32(esp + 0x20u, ebp);
    if (zf) goto L_a13167;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1316c;
L_a13167:;
    { e.retslot(esp - 4, 0xa1316cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1316cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1316c:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1325b;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1317d;
    { e.retslot(esp - 4, 0xa1317du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1317du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1317d:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a13187;
    { e.retslot(esp - 4, 0xa13187u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa13187u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a13187:;
    esi = e.r32(ebp + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0xa13191u); CallRet r = e.call(0xa2c3d0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa13191u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AiGroup_ReconRatio
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_a13249;
    { u32 A = e.r32(esi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a131ad;
    eax = 0xf87574u;
    goto L_a131df;
L_a131ad:;
    ecx = e.r32(esi + 0x5640u);
    edi = e.r32(ecx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a131c2;
    { e.retslot(esp - 4, 0xa131beu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa131beu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ebp = e.sr32(esp + 0x20u);
L_a131c2:;
    edi = e.r32(edi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a131d9;
    ecx = edi;
    { e.retslot(esp - 4, 0xa131d5u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa131d5u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    ebp = e.sr32(esp + 0x20u);
L_a131d9:;
    eax = edi + 0xfcu;
L_a131df:;
    s0 = ld(e.srf(esp + 0x28u));
    edx = e.sr32(esp + 0x18u);
    s0 = xsub<PC>(s0, ld(e.rf(eax)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x8u)));
    eax = e.r32(edx + 0x4u);
    ecx = e.r32(eax + 0x5644u);
    ecx = (u32)(ecx + e.r32(esi + 0x5644u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.sw32(esp + 0x14u, ecx);
    s0 = xdiv<PC>(s0, (double)(i32)e.sr32(esp + 0x14u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x48u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a13249;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x10u, esi);
L_a13249:;
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a13253;
    { e.retslot(esp - 4, 0xa13253u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa13253u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a13253:;
    ebp = e.r32(ebp);
    e.tick(); goto L_a13158;
L_a1325b:;
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_a13271;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.w32(eax, x0.u[0]);
L_a13271:;
    eax = e.sr32(esp);
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xa15970 BSP_AiPartyBrain_WantsImmediateThink: 103 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a15970(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(0xe188a8u);
    { e.retslot(esp - 4, 0xa1597fu); CallRet r = e.call(0x4bca50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1597fu, 0); edx = r.edx; eax = r.eax; }   // BSP_Game_GetEffectiveGameMode
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1599d;
    { u32 A = e.r32(esi + 0x10u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a15998;
    ecx = e.r32(esi + 0x10u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4u);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a15998:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a1599d:;
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a159b6;
    { u32 A = e.r32(esi + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a15998; }
    ecx = e.r32(esi + 0x14u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4u);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a159b6:;
    { u32 A = eax, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a159cf;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a15998; }
    ecx = e.r32(esi + 0x18u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4u);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a159cf:;
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a159e8;
    { u32 A = e.r32(esi + 0x1cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_a15998; }
    ecx = e.r32(esi + 0x1cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4u);
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a159e8:;
    ecx = e.r32(esi);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a159fb;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    { e.retslot(esp - 4, 0xa159f5u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa159f5u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw8(esp + 0x6u, (u8)eax);
    goto L_a15a00;
L_a159fb:;
    e.sw8(esp + 0x6u, 0x0u);
L_a15a00:;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a15a16;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    { e.retslot(esp - 4, 0xa15a10u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa15a10u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw8(esp + 0x7u, (u8)eax);
    goto L_a15a1b;
L_a15a16:;
    e.sw8(esp + 0x7u, 0x0u);
L_a15a1b:;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_a15a30;
    ecx = e.r32(esi + 0x8u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    { e.retslot(esp - 4, 0xa15a2cu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa15a2cu, 0); eax = r.eax; edx = r.edx; }   // 
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    goto L_a15a32;
L_a15a30:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_a15a32:;
    { u32 A = e.r32(esi + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a15a44;
    ecx = e.r32(esi + 0xcu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x30u);
    { e.retslot(esp - 4, 0xa15a42u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa15a42u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_a15a46;
L_a15a44:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_a15a46:;
    { u8 A = e.sr8(esp + 0xau), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15a62;
    { u8 A = e.sr8(esp + 0xbu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15a62;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15a62;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15a62;
    ebx = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a15a62:;
    ebx = e.sr32(esp); esp += 4;
    eax = 0x1u;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa2d580 BSP_AiDebug_GroupMembersOverlay: 214 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a2d580(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb27f8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 A = e.r32(ecx + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp, ecx);
    if (zf) goto L_a2d8a4;
    eax = e.r32(ecx + 0x5640u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx + 0x563cu;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ebp;
    e.sw32(esp + 0x18u, esi);
    if (!zf) goto L_a2d5c8;
    { e.retslot(esp - 4, 0xa2d5c8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d5c8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d5c8:;
    esi = e.r32(esi);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = esi;
    ecx = ecx;
L_a2d5d0:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.r32(ebp + 0x4u);
    if (zf) goto L_a2d5db;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d5e0;
L_a2d5db:;
    { e.retslot(esp - 4, 0xa2d5e0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d5e0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d5e0:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d689;
    { u8 A = e.r8(0xf8aaa8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d628;
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(0xf8aaa8u, (u32)(e.r32(0xf8aaa8u) | 0x1u));
    e.w32(0xf8aa98u, x0.u[0]);
    e.w32(0xf8aa9cu, x0.u[0]);
    e.w32(0xf8aaa0u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8aaa4u, x0.u[0]);
L_a2d628:;
    eax = e.sr32(esp + 0x10u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d654;
    ecx = e.r32(ebp + 0x4u);
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d643;
    { e.retslot(esp - 4, 0xa2d643u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d643u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d643:;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d654;
    { e.retslot(esp - 4, 0xa2d654u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d654u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a2d654:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d65d;
    { e.retslot(esp - 4, 0xa2d65du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d65du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d65d:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d667;
    { e.retslot(esp - 4, 0xa2d667u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d667u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d667:;
    ecx = e.r32(ebx + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d678;
    { e.retslot(esp - 4, 0xa2d678u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d678u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a2d678:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d682;
    { e.retslot(esp - 4, 0xa2d682u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d682u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d682:;
    ebx = e.r32(ebx);
    e.tick(); goto L_a2d5d0;
L_a2d689:;
    eax = e.r32(ebp + 0x4u);
    eax = e.r32(eax);
    ebx = eax;
L_a2d690:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.r32(ebp + 0x4u);
    if (zf) goto L_a2d69b;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d6a0;
L_a2d69b:;
    { e.retslot(esp - 4, 0xa2d6a0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d6a0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d6a0:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d782;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d6b1;
    { e.retslot(esp - 4, 0xa2d6b1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d6b1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d6b1:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d6bb;
    { e.retslot(esp - 4, 0xa2d6bbu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d6bbu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d6bb:;
    esi = e.r32(ebx + 0x8u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d771;
    ecx = esi;
    { e.retslot(esp - 4, 0xa2d6cdu); CallRet r = e.call(0x7788b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d6cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_Unit_IsFormationFollower
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d771;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x114u);
    ecx = esi;
    { e.retslot(esp - 4, 0xa2d6e1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d6e1u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d771;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x114u);
    ecx = esi;
    { e.retslot(esp - 4, 0xa2d6f5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d6f5u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xa2d6fcu); CallRet r = e.call(0x71eb60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d6fcu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityCommand_ActiveTargetDescriptor
    { u8 A = e.r8(eax + 0x1u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d707;
    { u8 A = e.r8(eax), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d771;
L_a2d707:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d717;
    ecx = esi;
    { e.retslot(esp - 4, 0xa2d717u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d717u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a2d717:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x114u);
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0xa2d728u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d728u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2d72fu); CallRet r = e.call(0x71eb60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2d72fu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityCommand_ActiveTargetDescriptor
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2d736u); CallRet r = e.call(0x6f7dd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2d736u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TargetDescriptor_ResolvePosition
    { u8 A = e.r8(0xf8aabcu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d771;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8aabcu, (u32)(e.r32(0xf8aabcu) | 0x1u));
    e.w32(0xf8aaacu, x0.u[0]);
    e.w32(0xf8aab0u, x1.u[0]);
    e.w32(0xf8aab4u, x0.u[0]);
    e.w32(0xf8aab8u, x1.u[0]);
L_a2d771:;
    { u32 A = ebx, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d77b;
    { e.retslot(esp - 4, 0xa2d77bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d77bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d77b:;
    ebx = e.r32(ebx);
    e.tick(); goto L_a2d690;
L_a2d782:;
    edi = e.sr32(esp + 0x10u);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x565cu));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; sf = ((R >> 7) & 1) != 0; of = false; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if ((zf||sf!=of)) goto L_a2d79e;
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)((u8)eax - 0x1u));
    e.w8(edi + 0x565cu, (u8)eax);
    goto L_a2d85b;
L_a2d79e:;
    { u32 A = e.r32(0xf8a9e0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d85b;
    ecx = e.r32(edi + 0x5658u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2d7bbu); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2d7bbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    edx = e.r32(edi + 0x5658u);
    { u32 A = edx, B = (u32)(e.r32(0xf8a9e4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0x0u);
    if (zf) goto L_a2d834;
    { u8 A = e.r8(0xf8aae4u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d80c;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8aae4u, (u32)(e.r32(0xf8aae4u) | 0x1u));
    e.w32(0xf8aad4u, x0.u[0]);
    e.w32(0xf8aad8u, x0.u[0]);
    e.w32(0xf8aadcu, x1.u[0]);
    e.w32(0xf8aae0u, x0.u[0]);
L_a2d80c:;
    { u32 A = e.r32(edi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d834;
    eax = e.r32(ebp + 0x4u);
    esi = e.r32(eax);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d823;
    { e.retslot(esp - 4, 0xa2d823u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d823u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2d823:;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2d834;
    { e.retslot(esp - 4, 0xa2d834u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d834u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a2d834:;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0xffffffffu);
    if (zf) goto L_a2d85b;
    ecx = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d854u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d854u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2d85bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2d85bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a2d85b:;
    ecx = e.r32(edi + 0x564cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x1cu);
    { e.retslot(esp - 4, 0xa2d868u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d868u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = e.r32(0xf8a9e0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2d894;
    { u8 A = e.r8(edi + 0x565cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; sf = ((R >> 7) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 7) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_a2d894;
    ecx = edi + 0x24u;
    { e.retslot(esp - 4, 0xa2d882u); CallRet r = e.call(0xa2cdd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d882u, 0); eax = r.eax; edx = r.edx; }   // BSP_AiDebug_GroupTargetText
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_a2d894:;
    ecx = e.r32(edi + 0x564cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x1cu);
    { e.retslot(esp - 4, 0xa2d8a1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2d8a1u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
L_a2d8a4:;
    ecx = e.sr32(esp + 0x14u);
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa2def0 BSP_AiGroup_CollectMembersInWorldSet: 59 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a2def0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x5640u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(eax);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx + 0x563cu;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_a2df02:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = e.r32(ebp + 0x4u);
    if (zf) goto L_a2df0e;
    { e.retslot(esp - 4, 0xa2df0eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2df0eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2df0e:;
    { u32 A = ebx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2df8e;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2df1c;
    { e.retslot(esp - 4, 0xa2df1cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2df1cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2df1c:;
    esi = e.r32(ebx + 0x8u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    edi = ebx + 0x8u;
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2df2du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2df2du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2df4c;
    ecx = e.r32(0xe188a8u);
    edx = e.sr32(esp + 0x14u);
    ecx = e.r32(ecx + edx * 4 + 0x21a4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2df48u); CallRet r = e.call(0x8ddf90u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2df48u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SzurkeNyil_ContainsUnit
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2df7d;
L_a2df4c:;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2df56;
    { e.retslot(esp - 4, 0xa2df56u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2df56u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2df56:;
    ecx = e.sr32(esp + 0x18u);
    esi = e.r32(ecx + 0x4u);
    eax = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa2df68u); CallRet r = e.call(0x4c2220u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa2df68u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2df75u); CallRet r = e.call(0x4cee30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2df75u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeUnitRegistry_GrowCount
    e.w32(esi + 0x4u, edi);
    ecx = e.r32(edi + 0x4u);
    e.w32(ecx, edi);
L_a2df7d:;
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2df87;
    { e.retslot(esp - 4, 0xa2df87u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2df87u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2df87:;
    ebx = e.r32(ebx);
    e.tick(); goto L_a2df02;
L_a2df8e:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9cb8b0 BSP_BotStateStrafeGoAway_Enter: 184 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9cb8b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcafe86u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x9cb8d1u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cb8d1u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ecx = e.r32(esi + 0x4u);
    ecx = e.r32(ecx + 0x1cu);
    x0 = X{{e.r32(eax + 0x674u), 0u, 0u, 0u}};
    e.w32(ecx + 0x40u, x0.u[0]);
    ecx = esi;
    { e.retslot(esp - 4, 0x9cb8ebu); CallRet r = e.call(0x9cb780u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cb8ebu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateStrafeGoAway_ReplanBank
    ecx = esi;
    { e.retslot(esp - 4, 0x9cb8f2u); CallRet r = e.call(0x9cb650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cb8f2u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateStrafeGoAway_ReplanPitch
    eax = e.r32(esi + 0x4u);
    e.w8(esi + 0x24u, 0x0u);
    edi = e.r32(eax + 0x4u);
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cb907u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cb907u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cbb1e;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cb91au); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cb91au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cbb1e;
    eax = e.r32(esi + 0x4u);
    s0 = ld(e.rf(eax + 0x44u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x10u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.srf(esp + 0x10u));
    e.sw64f(esp + 0x14u, s0);
    s0 = ld(e.rf(0xce6454u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce38b8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9cb954u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9cb954u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s1 = e.sr64f(esp + 0xcu);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9cbb1e;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9cb97cu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9cb97cu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    ecx = e.r32(esi + 0x4u);
    s1 = ld(e.rf(esi + 0x18u));
    x0 = X{{e.r32(ecx + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9cba63;
    edi = e.r32(ecx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cb9b2;
    ecx = edi;
    { e.retslot(esp - 4, 0x9cb9b2u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cb9b2u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9cb9b2:;
    eax = e.r32(esi + 0x4u);
    s0 = ld(e.rf(eax + 0x40u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xsub<PC>(s1, e.r64f(0xce3938u));
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9cba63;
    s0 = ld(e.rf(0xce3e18u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9cb9feu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9cb9feu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xcu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cba0du); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cba0du, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, edi);
    eax = 0u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, eax);
    if (zf) goto L_9cba49;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    eax = e.r32(eax);
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cba2eu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cba2eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.srf(esp + 0x8u));
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9cba49u); CallRet r = e.call(0x7b5e20u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9cba49u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_BotCondition_PointDistance_Construct
L_9cba49:;
    edx = e.r32(esi + 0x4u);
    ecx = e.r32(edx + 0x10u);
    edx = eax;
    e.sw32(esp + 0x34u, 0xffffffffu);
    { e.retslot(esp - 4, 0x9cba5eu); CallRet r = e.call(0x9bc0a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cba5eu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotTask_MakeFlikFlak
    goto L_9cbb0e;
L_9cba63:;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9cba7bu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9cba7bu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s1 = ld(e.rf(0xce3800u));
    e.sw8(esp + 0x8u, 0x1u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9cba91;
    e.sw8(esp + 0x8u, 0x0u);
L_9cba91:;
    { u32 V = 0x28u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cba98u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cba98u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x1u);
    if (zf) goto L_9cbaf4;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    eax = e.r32(eax);
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cbabbu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cbabbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cbac9u); CallRet r = e.call(0x7b5c70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cbac9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotCondition_ConstructBase
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.w32(edi, 0xd05870u);
    e.w32(edi + 0x1cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.w32(edi + 0x20u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(edi + 0x24u, x0.u[0]);
    edx = edi;
    goto L_9cbaf6;
L_9cbaf4:;
    edx = 0u;
L_9cbaf6:;
    ecx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x8u);
    ecx = e.r32(ecx + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cbb0eu); CallRet r = e.call(0x9bc030u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cbb0eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotTask_MakeTightTurn
L_9cbb0e:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9cbb1e;
    ecx = e.r32(esi + 0x4u);
    ecx = e.r32(ecx + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9cbb1eu); CallRet r = e.call(0x999f50u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9cbb1eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PilotBot_PrependActiveTask
L_9cbb1e:;
    ecx = e.sr32(esp + 0x2cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9fb010 BSP_BotPathLegLock_Get: 51 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9fb010(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb0f83u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xf8a724u);
    esp = (u32)(esp - 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9fb0be;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9fb03bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fb03bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, 0xce37fcu);
    e.sw32(esp + 0xcu, esi);
    if (zf) goto L_9fb059;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb055u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb055u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_9fb059:;
    e.sw32(esp + 0x18u, 0x0u);
    { u32 A = e.r32(0xf8a724u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9fb0a9;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb071u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb071u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x1u);
    if (zf) goto L_9fb08a;
    ecx = eax;
    { e.retslot(esp - 4, 0x9fb088u); CallRet r = e.call(0x9fa9f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fb088u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotPathLegLock_Construct
    goto L_9fb08c;
L_9fb08a:;
    eax = 0u;
L_9fb08c:;
    e.sw8(esp + 0x18u, 0x0u);
    e.w32(0xf8a724u, eax);
    { e.retslot(esp - 4, 0x9fb09bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9fb09bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf8a724u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb0a9u); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb0a9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_9fb0a9:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9fb0b8;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9fb0b8u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x9fb0b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_9fb0b8:;
    eax = e.r32(0xf8a724u);
    esi = e.sr32(esp); esp += 4;
L_9fb0be:;
    ecx = e.sr32(esp + 0xcu);
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa2ccf0 BSP_AiGroup_OrderCautiousMove: 74 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a2ccf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cdbe;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2cd0bu); CallRet r = e.call(0xa2c150u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2cd0bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_IsMovingTo
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2cdbd;
    eax = e.r32(esi + 0x5640u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(eax);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2cd25;
    { e.retslot(esp - 4, 0xa2cd25u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa2cd25u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a2cd25:;
    ecx = e.r32(ebx + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2cd31u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2cd31u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (!zf) goto L_a2cd71;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2cd3eu); CallRet r = e.call(0xa2c9f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2cd3eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_ShouldRouteCautiously
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cd71;
    ecx = 0x1u;
    { e.retslot(esp - 4, 0xa2cd4cu); CallRet r = e.call(0xbd2f40u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa2cd4cu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_RandomThreads_DrawUnsignedFraction
    s1 = ld(e.srf(esp + 0x10u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a2cd71;
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2cd5fu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2cd5fu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cda1;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa2cd6fu); CallRet r = e.call(0xa102d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa2cd6fu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_AiCommand_CautiousMove_Construct
    goto L_a2cda3;
L_a2cd71:;
    { u32 V = 0x14u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2cd78u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2cd78u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a2cda1;
    e.w32(eax, 0xd22a94u);
    e.w32(eax + 0x4u, esi);
    s0 = ld(e.rf(edi));
    e.wf(eax + 0x8u, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    e.wf(eax + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    e.w32(eax, 0xd22abcu);
    e.wf(eax + 0x10u, st32(s0));
    goto L_a2cda3;
L_a2cda1:;
    eax = 0u;
L_a2cda3:;
    ecx = e.r32(esi + 0x564cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_a2cdb7;
    edx = e.r32(ecx);
    eax = e.r32(edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2cdb7u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2cdb7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a2cdb7:;
    e.w32(esi + 0x564cu, edi);
L_a2cdbd:;
    edi = e.sr32(esp); esp += 4;
L_a2cdbe:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9c9310 BSP_BotStateRetreatMoveTo_Tick: 365 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9c9310(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x78u);
    eax = e.r32(ecx + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    if (!zf) goto L_9c9333;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c9333u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c9333u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c9333:;
    eax = e.r32(0xe188a8u);
    s0 = ld(e.rf(edi + 0x104u));
    ecx = e.r32(esi);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x7124u));
    x0 = X{{e.r32(edi + 0xfcu), 0u, 0u, 0u}};
    e.swf(esp + 0x30u, st32(s0));
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.rf(ecx + 0x30u));
    e.sw32(esp + 0x38u, x0.u[0]);
    e.swf(esp + 0x20u, st32(s0));
    x0 = X{{e.r32(eax + 0x711cu), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x3cu));
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x7128u), 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x7130u), 0u, 0u, 0u}};
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.sw32(esp + 0x34u, x0.u[0]);
    s1 = s0;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = 1.0;
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9c93c2u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9c93c2u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x34u, st32(s0));
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = s0;
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = 1.0;
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9c93fbu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9c93fbu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x38u, st32(s0));
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = s0;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = 1.0;
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9c9434u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9c9434u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x3cu, st32(s0));
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s1 = s0;
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = 1.0;
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9c946du); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9c946du, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    { u8 A = e.r8(0xf8a5dcu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x40u, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
    x2 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    if (!zf) goto L_9c94d4;
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(0xf8a5dcu, (u32)(e.r32(0xf8a5dcu) | 0x1u));
    e.w32(0xf8a5bcu, x0.u[0]);
    e.w32(0xf8a5c0u, x1.u[0]);
    e.w32(0xf8a5c4u, x0.u[0]);
    e.w32(0xf8a5c8u, x2.u[0]);
    e.w32(0xf8a5ccu, x1.u[0]);
    e.w32(0xf8a5d0u, x0.u[0]);
    e.w32(0xf8a5d4u, x2.u[0]);
    e.w32(0xf8a5d8u, x0.u[0]);
L_9c94d4:;
    s0 = ld(e.rf(0xf8a5bcu));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(0xf8a5c0u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = 0.0;
    s1 = xadd<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    s2 = xadd<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.rf(0xf8a5c4u));
    s3 = ld(e.srf(esp + 0x38u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.rf(0xf8a5c8u));
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s3 = xadd<PC>(s3, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s3 = xadd<PC>(s3, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.rf(0xf8a5ccu));
    s4 = ld(e.srf(esp + 0x3cu));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x10u, st32(s4));
    s4 = ld(e.rf(0xf8a5d0u));
    s4 = xmul<PC>(s4, s3);
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.srf(esp + 0x10u));
    s4 = xadd<PC>(s4, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s4));
    s4 = ld(e.srf(esp + 0x14u));
    s4 = xadd<PC>(s4, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.rf(0xf8a5d4u));
    s5 = ld(e.srf(esp + 0x40u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(0xf8a5d8u));
    s5 = xmul<PC>(s5, s4);
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0x10u));
    s5 = xadd<PC>(s5, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s5));
    s5 = ld(e.srf(esp + 0x14u));
    s5 = xadd<PC>(s5, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s5));
    { double T = s4; s4 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s3));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s2));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c962d;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x9c95ebu); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c95ebu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0xcu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x20u, st32(s0));
    if (!(cf||zf)) goto L_9c962a;
    e.sw32(esp + 0xcu, x0.u[0]);
L_9c962a:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_9c962d:;
    ebp = e.r32(esi);
    edi = e.r32(ebp + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c9683;
    ecx = e.r32(edi + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c9647;
    { e.retslot(esp - 4, 0x9c9647u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c9647u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c9647:;
    eax = e.r32(edi + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c9663;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c9661u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9c9661u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_9c9666;
L_9c9663:;
    eax = edi + 0x74u;
L_9c9666:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi + 0xccu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c9672u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c9672u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w8(edi + 0xc8u, 0x1u);
    e.w8(edi + 0x10cu, 0x0u);
L_9c9683:;
    s0 = ld(e.rf(edi + 0xfcu));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(ebp + 0x64u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(ebp + 0x68u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c96e4;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x10u, st32(s0));
    goto L_9c96ec;
L_9c96e4:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_9c96ec:;
    ebp = e.r32(esi);
    s0 = ld(e.srf(esp + 0x10u));
    eax = e.r32(ebp + 0x8u);
    s1 = ld(e.rf(eax + 0x268u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c9712;
    eax = e.sr32(esp + 0x18u);
    s0 = ld(e.rf(eax + 0x18u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x88u)));
    e.wf(eax + 0x18u, st32(s0));
L_9c9712:;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x9c971bu); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c971bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = s0;
    s2 = 1.0;
    s1 = xsub<PC>(s2, s1);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = ld(e.srf(esp + 0x18u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x24u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c97be;
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xadd<PC>(s1, e.r64f(0xce3828u));
    e.swf(esp + 0x10u, st32(s1));
    goto L_9c97c0;
L_9c97be:;
    s0 = s1;
L_9c97c0:;
    s1 = ld(e.srf(esp + 0xcu));
    ecx = e.r32(ebp + 0x8u);
    edx = e.r32(ebp + 0xcu);
    edi = e.r32(ebp + 0x18u);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(ecx + 0x188u));
    e.swf(esp + 0xcu, st32(s1));
    s1 = 1.0;
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.rf(edx + 0x3a0u));
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9c97f6u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9c97f6u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.wf(edi + 0x2b4u, st32(s0));
    e.w8(edi + 0x2b0u, 0x0u);
    s0 = 1.0;
    e.w32(edi + 0x2d8u, 0x1u);
    eax = e.r32(esi);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = ld(e.rf(eax + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c9825u); CallRet r = e.call(0x9fb800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9c9825u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchFromAltitude
    ecx = e.r32(esi);
    eax = e.r32(ecx + 0x18u);
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(eax + 0x2c0u, x0.u[0]);
    e.w32(eax + 0x2ccu, 0x2u);
    { e.retslot(esp - 4, 0x9c9847u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c9847u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x670u));
    edx = e.r32(esi);
    ecx = e.r32(edx + 0x1cu);
    e.wf(ecx + 0x40u, st32(s0));
    esi = e.r32(esi);
    ecx = e.r32(esi + 0x18u);
    esi = e.r32(esi + 0x1cu);
    { e.retslot(esp - 4, 0x9c9862u); CallRet r = e.call(0x99b630u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c9862u, 0); edx = r.edx; eax = r.eax; s0 = r.st0; }   // BSP_PilotCommand_GetPitchTargetOrLive
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c9877u); CallRet r = e.call(0x9fabe0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9c9877u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Bot_SetDirectionFromHeadingPitch
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x78u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9f9d90 BSP_BotApproach_SteerToPoint: 45 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9f9d90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi);
    esi = e.r32(eax + 0x4u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9f9dac;
    ecx = esi;
    { e.retslot(esp - 4, 0x9f9dacu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9f9dacu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9f9dac:;
    s0 = ld(e.rf(esi + 0xfcu));
    eax = e.sr32(esp + 0x14u);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(esi + 0x104u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.rf(eax));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9f9e0e;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x14u, st32(s0));
    goto L_9f9e10;
L_9f9e0e:;
L_9f9e10:;
    ecx = e.r32(edi);
    eax = e.r32(ecx + 0x18u);
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x2c0u, x0.u[0]);
    e.w32(eax + 0x2ccu, 0x2u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa072d0 BSP_AiDebug_ParseClassList: 474 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a072d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb13cbu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x70u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = esp + 0x1cu;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, ebx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, edx);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    if (zf) goto L_a07335;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0731bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0731bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a07335;
    ecx = e.sr32(esp + 0x20u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x24u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07332u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07332u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a07335:;
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x88u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa0734au); CallRet r = e.call(0x585eb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa0734au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_TrimLeftSet
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa07358u); CallRet r = e.call(0x584110u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa07358u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_TrimRightSet
    esi = e.sr32(esp + 0x20u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0786a;
L_a07364:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a07386;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a07386;
    { u32 V = 0xce4bfcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0737bu); CallRet r = e.call(0xbf9a50u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0737bu, 0); eax = r.eax; edx = r.edx; }   // _strcspn
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a07506;
L_a07386:;
    edi = (u32)(edi | 0xffffffffu);
L_a07389:;
    esi = esp + 0x20u;
L_a0738d:;
    edx = esp + 0x28u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    if (zf) goto L_a073c3;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa073a9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa073a9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a073c3;
    eax = e.sr32(esp + 0x28u);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x2cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa073c0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa073c0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a073c3:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = 0x3u;
    e.sw32(esp + 0x84u, ebx);
    if (zf) goto L_a073fa;
    ecx = e.sr32(esp + 0x4cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a073fa;
    eax = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa073f3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa073f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa073fau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa073fau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a073fa:;
    esi = 0u;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a07535;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0741bu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0741bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    edi = e.sr32(esp + 0x34u);
    edx = esp + 0x20u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x4u);
    if (zf) goto L_a0745f;
L_a07436:;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa07444u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa07444u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a0745f;
    eax = e.sr32(esp + 0x20u);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0745cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0745cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0745f:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, 0x4u);
    if (zf) goto L_a07491;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a07491;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0748au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0748au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07491u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07491u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07491:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, ebx);
    if (zf) goto L_a074c3;
    ecx = e.sr32(esp + 0x54u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a074c3;
    eax = e.sr32(esp + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa074bcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa074bcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa074c3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa074c3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a074c3:;
    edi = e.sr32(esp + 0x24u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a075e0;
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa074dau); CallRet r = e.call(0xbf9840u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa074dau, 0); eax = r.eax; edx = r.edx; }   // _strspn
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0759f;
    esi = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a07580;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa07501u); CallRet r = e.call(0x5558f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa07501u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Erase_005558f0
    goto L_a0759b;
L_a07506:;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) { e.tick(); goto L_a07389; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07521u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07521u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x1u));
    e.sw8(esp + 0x84u, 0x1u);
    e.tick(); goto L_a0738d;
L_a07535:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x3cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa07549u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa07549u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x34u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a07567;
    ecx = e.sr32(esp + 0x30u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07564u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07564u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a07567:;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4u));
    esi = esp + 0x30u;
    e.sw32(esp + 0x84u, 0x5u);
    e.tick(); goto L_a07436;
L_a07580:;
    esi = (u32)(esi - eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0758cu); CallRet r = e.call(0xbf87e0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0758cu, 0); eax = r.eax; edx = r.edx; }   // _memmove
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0759bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0759bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
L_a0759b:;
    edi = e.sr32(esp + 0x24u);
L_a0759f:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a075e0;
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a075e0;
    esi = edi + eax - 0x1u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a075cf;
L_a075b3:;
    ecx = (u32)(i32)(int8_t)e.r8(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d5cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa075c1u); CallRet r = e.call(0xbf86f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa075c1u, 0); eax = r.eax; edx = r.edx; }   // _strchr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a075cf;
    esi = (u32)(esi - 0x1u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) { e.tick(); goto L_a075b3; }
L_a075cf:;
    esi = (u32)(esi - edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa075e0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa075e0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
L_a075e0:;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a075ed;
    eax = 0xf8a728u;
L_a075ed:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa075f3u); CallRet r = e.call(0xbf8417u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa075f3u, 0); eax = r.eax; edx = r.edx; }   // 
    esi = eax;
    esp = (u32)(esp + 0x4u);
    ecx = esi;
    e.sw32(esp + 0x18u, esi);
    { e.retslot(esp - 4, 0xa07603u); CallRet r = e.call(0x9653b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa07603u, 0); eax = r.eax; edx = r.edx; }   // BSP_VehicleClass_GetOrCreateFromLuaIndex
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a07786;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw32(esp + 0x48u, edi);
    e.sw32(esp + 0x4cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa07622u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa07622u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a07640;
    edx = e.sr32(esp + 0x40u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4390u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0763du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0763du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a07640:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x8cu, 0x6u);
    e.sw32(esp + 0x40u, edi);
    e.sw32(esp + 0x44u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa0765du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa0765du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x3cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a0767b;
    eax = e.sr32(esp + 0x38u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd21d3cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07678u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07678u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a0767b:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw8(esp + 0x8cu, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa07692u); CallRet r = e.call(0x4263b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa07692u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ConcatInt
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x8cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa076abu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa076abu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edi = eax;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x9u);
    if (zf) goto L_a076e5;
    ecx = e.sr32(ebp + 0xcu);
    ebx = e.r32(ecx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + ebx;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa076cbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa076cbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ecx = e.sr32(ebp + 0xcu);
    eax = e.r32(edi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + ebx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa076deu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa076deu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    ebx = e.sr32(esp + 0x48u);
    esp = (u32)(esp + 0xcu);
L_a076e5:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x8u);
    if (zf) goto L_a0770c;
    eax = e.sr32(esp + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07705u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07705u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0770cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0770cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0770c:;
    ecx = e.sr32(esp + 0x64u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x7u);
    if (zf) goto L_a07733;
    eax = e.sr32(esp + 0x60u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0772cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0772cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07733u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07733u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07733:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x6u);
    if (zf) goto L_a07756;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0774fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0774fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07756u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07756u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07756:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x3u);
    if (zf) goto L_a07835;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0777au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0777au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07781u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07781u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_a07835;
L_a07786:;
    edi = e.r32(eax + 0x134u);
    ebx = e.sr32(esp + 0x14u);
    eax = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, edi);
    if (!zf) goto L_a0779f;
    edx = 0u;
    goto L_a077a7;
L_a0779f:;
    edx = e.r32(ebx + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
L_a077a7:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a077c4;
    ecx = e.r32(ebx + 0xcu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a077c4;
    eax = e.r32(ebx + 0x8u);
    e.w32(eax, esi);
    eax = (u32)(eax + 0x4u);
    e.w32(ebx + 0x8u, eax);
    goto L_a077e3;
L_a077c4:;
    esi = e.r32(ebx + 0x8u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a077d0;
    { e.retslot(esp - 4, 0xa077d0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa077d0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a077d0:;
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa077e3u); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa077e3u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_a077e3:;
    esi = e.sr32(ebp + 0x8u);
    edx = e.r32(esi + 0x4u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a077f1;
    ecx = 0u;
    goto L_a077f9;
L_a077f1:;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - edx);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
L_a077f9:;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a07816;
    eax = e.r32(esi + 0xcu);
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_a07816;
    eax = e.r32(esi + 0x8u);
    e.w32(eax, edi);
    eax = (u32)(eax + 0x4u);
    e.w32(esi + 0x8u, eax);
    goto L_a07835;
L_a07816:;
    edi = e.r32(esi + 0x8u);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_a07822;
    { e.retslot(esp - 4, 0xa07822u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa07822u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a07822:;
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa07835u); CallRet r = e.call(0x441f30u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa07835u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_a07835:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x84u, 0x0u);
    if (zf) goto L_a0785c;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07855u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07855u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa0785cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa0785cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a0785c:;
    esi = e.sr32(esp + 0x20u);
    ebx = 0u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a07364; }
L_a0786a:;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x84u, 0xffffffffu);
    if (zf) goto L_a07890;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07889u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07889u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa07890u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa07890u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a07890:;
    ecx = e.sr32(esp + 0x7cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xa2b950 BSP_AiGroup_ScoreList_InsertSorted: 270 lenh exe, ret 0x88
template <int PC, class E> CallRet l_a2b950(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa2b964u); CallRet r = e.call(0xa2b8f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa2b964u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiGroup_ScoreList_Remove
    ecx = e.r32(edi + 0x5600u);
    edx = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_a2b98b;
    s0 = ld(e.srf(esp + 0x1cu));
    esi = edi;
L_a2b976:;
    s1 = ld(e.rf(esi));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_a2b989;
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0xacu);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_a2b976; }
L_a2b989:;
L_a2b98b:;
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_a2b9b7;
    edi = ecx;
    edi = edi * 0xacu;
    edi = (u32)(edi + e.sr32(esp + 0xcu));
    ecx = (u32)(ecx - edx);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
L_a2b9a0:;
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    eax = edi - 0xacu;
    ecx = 0x2bu;
    esi = eax;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    edi = eax;
    if (!zf) { e.tick(); goto L_a2b9a0; }
    ebx = e.sr32(esp); esp += 4;
L_a2b9b7:;
    edi = e.sr32(esp + 0xcu);
    edx = edx * 0xacu;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    eax = edx + edi;
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    e.w32(eax + 0xcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    edx = e.sr32(esp + 0x20u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = e.sr32(esp + 0x18u);
    e.w32(eax + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    e.w32(eax + 0x14u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.w32(eax + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.w32(eax + 0x1cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    e.w32(eax + 0x20u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    e.w32(eax + 0x24u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    e.w32(eax + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    e.w32(eax + 0x2cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    e.w32(eax + 0x30u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x84u), 0u, 0u, 0u}};
    e.w32(eax + 0x34u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    e.w32(eax + 0x38u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x94u), 0u, 0u, 0u}};
    e.w32(eax + 0xa8u, ebp);
    e.w8(eax + 0xa4u, 0x0u);
    e.w32(eax + 0xa0u, ecx);
    e.w32(eax + 0x3cu, x0.u[0]);
    if (!zf) goto L_a2baa0;
    edx = 0xce3a0cu;
L_a2baa0:;
    esi = eax + 0x40u;
L_a2baa3:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2baa3; }
    edx = e.sr32(esp + 0x28u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2babe;
    edx = 0xce3a0cu;
L_a2babe:;
    esi = eax + 0x46u;
L_a2bac1:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bac1; }
    edx = e.sr32(esp + 0x30u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2badc;
    edx = 0xce3a0cu;
L_a2badc:;
    esi = eax + 0x4cu;
L_a2bae0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bae0; }
    edx = e.sr32(esp + 0x38u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bafb;
    edx = 0xce3a0cu;
L_a2bafb:;
    esi = eax + 0x52u;
    edi = edi;
L_a2bb00:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bb00; }
    edx = e.sr32(esp + 0x40u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bb1b;
    edx = 0xce3a0cu;
L_a2bb1b:;
    esi = eax + 0x58u;
    edi = edi;
L_a2bb20:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bb20; }
    edx = e.sr32(esp + 0x48u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bb3b;
    edx = 0xce3a0cu;
L_a2bb3b:;
    esi = eax + 0x5eu;
    edi = edi;
L_a2bb40:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bb40; }
    edx = e.sr32(esp + 0x50u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bb5b;
    edx = 0xce3a0cu;
L_a2bb5b:;
    esi = eax + 0x64u;
    edi = edi;
L_a2bb60:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bb60; }
    edx = e.sr32(esp + 0x58u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bb7b;
    edx = 0xce3a0cu;
L_a2bb7b:;
    esi = eax + 0x6au;
    edi = edi;
L_a2bb80:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bb80; }
    edx = e.sr32(esp + 0x60u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bb9b;
    edx = 0xce3a0cu;
L_a2bb9b:;
    esi = eax + 0x70u;
    edi = edi;
L_a2bba0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bba0; }
    edx = e.sr32(esp + 0x68u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bbbb;
    edx = 0xce3a0cu;
L_a2bbbb:;
    esi = eax + 0x76u;
    edi = edi;
L_a2bbc0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bbc0; }
    edx = e.sr32(esp + 0x70u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bbdb;
    edx = 0xce3a0cu;
L_a2bbdb:;
    esi = eax + 0x7cu;
    edi = edi;
L_a2bbe0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bbe0; }
    edx = e.sr32(esp + 0x78u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bbfb;
    edx = 0xce3a0cu;
L_a2bbfb:;
    esi = eax + 0x82u;
L_a2bc01:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bc01; }
    edx = e.sr32(esp + 0x80u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bc1f;
    edx = 0xce3a0cu;
L_a2bc1f:;
    esi = eax + 0x88u;
L_a2bc25:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bc25; }
    edx = e.sr32(esp + 0x88u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bc43;
    edx = 0xce3a0cu;
L_a2bc43:;
    esi = eax + 0x8eu;
L_a2bc50:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bc50; }
    edx = e.sr32(esp + 0x90u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bc6e;
    edx = 0xce3a0cu;
L_a2bc6e:;
    esi = eax + 0x94u;
L_a2bc74:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(edx));
    e.w8(esi, (u8)ecx);
    edx = (u32)(edx + 0x1u);
    esi = (u32)(esi + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bc74; }
    ecx = e.sr32(esp + 0x98u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a2bc92;
    ecx = 0xce3a0cu;
L_a2bc92:;
    edx = eax + 0x9au;
L_a2bc98:;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx));
    e.w8(edx, (u8)eax);
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x1u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a2bc98; }
    e.w32(edi + 0x5600u, (u32)(e.r32(edi + 0x5600u) + 0x1u));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 140u); return CallRet{eax, 0.0, edx};
}

}  // namespace ba
