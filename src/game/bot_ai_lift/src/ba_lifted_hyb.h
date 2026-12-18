#pragma once
// SINH TU DONG boi tools\fxlift.py --hyb, tu bsp_hybrid.exe (theo code cave) - khong sua tay
#include "ba_lift.h"
namespace ba {

// 0x9b0fe0 BSP_BotStateLandStandby_Tick: 179 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_9b0fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ecx + 0x4u);
    eax = (u32)e.r8(edi + 0x44u);
    s0 = ld(e.rf(edi + 0x48u));
    x0 = X{{e.r32(edi + 0x38u), 0u, 0u, 0u}};
    esi = ecx + 0x4u;
    edi = (u32)(edi + 0x38u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.r32(edi + 0x8u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9b101eu); CallRet r = e.call(0x9fbb20u, ecx, A, 4, RET_ST0, edx); e.popchk(0x9b101eu, 4); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 16; }   // BSP_BotApproach_CircleSteer
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.r32(edi + 0x4u), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, e.r64f(0xd7a220u));
    e.sw32(esp + 0xcu, x0.u[0]);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b104c;
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_9b1052;
L_9b104c:;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
L_9b1052:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    ecx = e.r32(edx + 0x538u);
    s0 = ld(e.rf(ecx + 0x1f0u));
    e.sw32(esp + 0x8u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x60u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1094;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    goto L_9b109a;
L_9b1094:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b109a:;
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xcu)));
    edx = eax;
    edi = e.r32(edx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x8u, st32(s0));
    if (!zf) goto L_9b10c1;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b10c1u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b10c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b10c1:;
    s0 = ld(e.rf(edi + 0x100u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b10e1;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    goto L_9b10e7;
L_9b10e1:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b10e7:;
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1101;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
L_9b1101:;
    eax = e.r32(esi);
    edi = e.r32(eax + 0x4u);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0xcu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b1117u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9b1117u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b112a;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b1126u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9b1126u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9b1134;
L_9b112a:;
    x0 = X{{e.r32(0xce685cu), 0u, 0u, 0u}};
    goto L_9b113c;
L_9b1134:;
    x0 = X{{e.r32(0xd1ff10u), 0u, 0u, 0u}};
L_9b113c:;
    ecx = e.r32(esi);
    edi = e.r32(ecx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, x0.u[0]);
    if (!zf) goto L_9b1157;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b1157u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b1157u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b1157:;
    s0 = ld(e.rf(edi + 0x100u));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x10u));
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = e.r64f(0xce3d40u);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b118b;
    x0 = X{{e.r32(0xce74f8u), 0u, 0u, 0u}};
    goto L_9b11a9;
L_9b118b:;
    s2 = e.r64f(0xce3d48u);
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b11a3;
    x0 = X{{e.r32(0xd06bb4u), 0u, 0u, 0u}};
    goto L_9b11a9;
L_9b11a3:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b11a9:;
    e.sw32(esp + 0xcu, x0.u[0]);
    s1 = ld(e.srf(esp + 0xcu));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s1));
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b11c4u); CallRet r = e.call(0x9fb800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b11c4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchFromAltitude
    edx = e.r32(esi);
    ecx = e.r32(edx + 0x8u);
    s0 = ld(e.rf(ecx + 0x190u));
    e.swf(esp + 0x10u, st32(s0));
    { e.retslot(esp - 4, 0x9b11d8u); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b11d8u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    ecx = e.r32(esi);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    eax = e.r32(ecx + 0x18u);
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.rf(ecx + 0x4cu));
    e.w8(eax + 0x2b0u, 0x0u);
    e.w32(eax + 0x2d8u, 0x1u);
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    goto L_1251a64;
L_9b120b:;
    { e.retslot(esp - 4, 0x9b1210u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b1210u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    esi = e.r32(esi);
    s0 = ld(e.rf(eax + 0x66cu));
    edi = e.r32(esi + 0x1cu);
    esi = e.r32(esi + 0x18u);
    e.wf(edi + 0x40u, st32(s0));
    ecx = esi;
    { e.retslot(esp - 4, 0x9b1228u); CallRet r = e.call(0x99b630u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1228u, 0); edx = r.edx; eax = r.eax; s0 = r.st0; }   // BSP_PilotCommand_GetPitchTargetOrLive
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9b1233u); CallRet r = e.call(0x9a1a20u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1233u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotTask_CommandedHeading
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b123eu); CallRet r = e.call(0x9fabe0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b123eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Bot_SetDirectionFromHeadingPitch
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_1251a64:;
    e.wf(eax + 0x2b4u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x1251a70u); CallRet r = e.callx(0x12519e0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x1251a70u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.sr32(esp); esp += 4;
    e.tick(); goto L_9b120b;
}

// 0x9b1ed0 BSP_BotStateLandFinal_Tick: 167 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_9b1ed0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    e.w32(eax + 0xb4u, edi);
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x1cu);
    e.w32(edx + 0x40u, x0.u[0]);
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx + 0x72cu);
    eax = e.r32(edx + 0x38u);
    ecx = (u32)(ecx + 0x72cu);
    { e.retslot(esp - 4, 0x9b1f09u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b1f09u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = edi + 0x1u;
    if (!zf) goto L_9b1f13;
    e.w8(esi + 0x20u, (u8)ebx);
L_9b1f13:;
    { u8 A = e.r8(esi + 0x20u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b1fea;
    s0 = ld(e.srf(esp + 0x20u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b1f2cu); CallRet r = e.call(0x9b1420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9b1f2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotStateLandBegin_Steer
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0x9b1f34u); CallRet r = e.call(0x9b1300u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1f34u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotApproachLand_MinSpeed
    e.swf(esp + 0x20u, st32(s0));
    eax = e.r32(esi + 0x4u);
    s0 = ld(e.rf(eax + 0x5cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0xa8u));
    e.swf(esp + 0x10u, st32(s0));
    { e.retslot(esp - 4, 0x9b1f51u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b1f51u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x4f0u));
    ecx = e.r32(esi + 0x4u);
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0x24u)));
    s0 = xmul<PC>(s0, e.r64f(0xce65d0u));
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0x9b1f6cu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b1f6cu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.srf(esp + 0x10u));
    edi = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    ebp = e.r32(edi + 0x18u);
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xd7a280u));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x8u, st32(s1));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(edi + 0x24u));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x4ecu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b1fc2u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b1fc2u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s1 = ld(e.srf(esp + 0x20u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.rf(edi + 0x4cu));
    e.w8(ebp + 0x2b0u, (u8)ebx);
    e.w32(ebp + 0x2d8u, ebx);
    s0 = xmul<PC>(s0, s2);
    edi = 0u;
    s0 = xadd<PC>(s0, s1);
    goto L_1251aa0;
L_9b1fe5:;
    goto L_9b2080;
L_9b1fea:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x18u);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x29cu, x0.u[0]);
    e.w8(eax + 0x2a0u, (u8)ebx);
    e.w32(eax + 0x2d0u, edi);
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x18u);
    e.w32(eax + 0x2c4u, x0.u[0]);
    e.w32(eax + 0x2ccu, ebx);
    eax = e.r32(esi + 0x4u);
    { u32 A = e.r32(eax + 0x30u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9b2050;
    eax = e.r32(eax + 0x30u);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b2031u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9b2031u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_9b2050;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx + 0x18u);
    e.w32(eax + 0x278u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_9b2066;
L_9b2050:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x18u);
    e.w32(eax + 0x278u, x0.u[0]);
    x0 = X{{e.r32(0xce54a0u), 0u, 0u, 0u}};
L_9b2066:;
    e.w8(eax + 0x27cu, (u8)ebx);
    e.w32(eax + 0x2a8u, x0.u[0]);
    e.w8(eax + 0x2acu, (u8)ebx);
    e.w32(eax + 0x2d8u, edi);
L_9b2080:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x4u);
    { u8 A = e.r8(ecx + 0xbf8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9b2117;
    { u32 A = e.r32(ecx + 0xbf4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9b2117;
    { e.retslot(esp - 4, 0x9b20a0u); CallRet r = e.call(0x7b8d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b20a0u, 0); edx = r.edx; eax = r.eax; }   // BSP_Plane_GearIsDown
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b2117;
    ecx = e.r32(esi + 0x4u);
    ebp = e.r32(ecx + 0x4u);
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)((u8)eax); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b20b9;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9b20b9u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b20b9u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b20b9:;
    edi = e.r32(esi + 0x4u);
    eax = e.r32(edi + 0x4u);
    { u8 A = e.r8(eax + 0xbf8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9b20d0;
    eax = e.r32(eax + 0xbf4u);
    goto L_9b20d2;
L_9b20d0:;
    eax = 0u;
L_9b20d2:;
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0xfcu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b20e5u); CallRet r = e.call(0x6bc530u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b20e5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AirOpsHolder_OverRunway
    s0 = ld(e.srf(esp + 0x20u));
    eax = e.r32(edi + 0x4u);
    ecx = e.r32(eax + 0x538u);
    s1 = ld(e.rf(ecx + 0x1fcu));
    s1 = xadd<PC>(s1, s1);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b2103;
    e.w8(esi + 0x18u, (u8)ebx);
L_9b2103:;
    x0 = X{{e.r32(0xcfbc84u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(edi + 0x94u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b2117;
    e.w8(esi + 0x18u, (u8)ebx);
L_9b2117:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_1251aa0:;
    e.wf(ebp + 0x2b4u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = ebp;
    { e.retslot(esp - 4, 0x1251aaeu); CallRet r = e.callx(0x12519e0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x1251aaeu, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.sr32(esp); esp += 4;
    e.tick(); goto L_9b1fe5;
}

// 0x9b0300 BSP_BotStateLandLine_Tick: 403 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_9b0300(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x4u);
    esp = (u32)(esp - 0x58u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(eax + 0x4u);
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    ecx = e.r32(eax + 0xcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ecx + 0x3d0u);
    if (!zf) goto L_9b0328;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9b0328u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b0328u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b0328:;
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b0338;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b0338u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b0338u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b0338:;
    s0 = ld(e.rf(edi + 0xfcu));
    edx = e.r32(edi);
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0xfcu)));
    eax = e.r32(edx + 0x50u);
    ecx = edi;
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x104u)));
    e.swf(esp + 0x54u, st32(s0));
    { e.retslot(esp - 4, 0x9b0361u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0361u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    ecx = e.r32(esi);
    e.swf(esp + 0xcu, st32(s0));
    ebx = e.r32(ecx + 0x4u);
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b037a;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9b037au); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b037au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b037a:;
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b039e;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x10u, st32(s0));
    goto L_9b03a0;
L_9b039e:;
L_9b03a0:;
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x18u, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x58u));
    s1 = e.r64f(0xd7a220u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x58u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x60u, st32(s0));
    if (!zf) goto L_9b03e6;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b03e6u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b03e6u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b03e6:;
    s0 = ld(e.srf(esp + 0x58u));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x60u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0xfcu)));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x104u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s1 = ld(e.srf(esp + 0x4cu));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0453;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x14u, st32(s0));
    goto L_9b0455;
L_9b0453:;
L_9b0455:;
    s0 = ld(e.srf(esp + 0x60u));
    s1 = ld(e.srf(esp + 0x58u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b048a;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x10u, st32(s0));
    goto L_9b048c;
L_9b048a:;
L_9b048c:;
    edx = e.r32(esi);
    ecx = e.r32(edx + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x50u);
    { e.retslot(esp - 4, 0x9b0498u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0498u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b04b3u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b04b3u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b04cb;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    goto L_9b04d9;
L_9b04cb:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x14u)));
L_9b04d9:;
    s0 = ld(e.srf(esp + 0x4cu));
    e.sw32(esp + 0x14u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x54u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9b051c;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.swf(esp + 0x18u, st32(s0));
    goto L_9b0527;
L_9b051c:;
    x1 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x1.u[0]);
L_9b0527:;
    x1 = X{{e.r32(0xcf8858u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x14u));
    esp = (u32)(esp - 0x14u);
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x10u, st32(s0));
    if ((cf||zf)) goto L_9b0565;
    s0 = ld(e.rf(0xce3d08u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xcf8858u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce685cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xcec724u));
    goto L_9b0589;
L_9b0565:;
    s0 = ld(e.rf(0xce397cu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd1fed0u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce3d08u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xcf8858u));
L_9b0589:;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b0591u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b0591u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b05b9;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_9b05ce;
L_9b05b9:;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x50u);
    ecx = edi;
    { e.retslot(esp - 4, 0x9b05c2u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b05c2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0xcu, st32(s0));
    x0 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
L_9b05ce:;
    eax = e.r32(esi);
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(0xce77b4u), 0u, 0u, 0u}};
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xceb4d4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(0xce5444u), 0u, 0u, 0u}};
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    ecx = e.r32(eax + 0x4u);
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x9b0637u); CallRet r = e.call(0x7f0280u, ecx, A, 6, RET_EAX, edx); e.popchk(0x9b0637u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_Bot_NearFieldUnitAvoidanceProbe
    s0 = e.r64f(0xd7a270u);
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    edx = e.sr32(esp + 0x1cu);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x1cu, edx);
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b06dd;
    s0 = ld(e.srf(esp + 0x34u));
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(0xceb690u);
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b068f;
    s0 = xsub<PC>(s1, s0);
    s0 = xdiv<PC>(s0, e.r64f(0xd1fec8u));
    e.swf(esp + 0x10u, st32(s0));
    goto L_9b06b4;
L_9b068f:;
    s2 = e.r64f(0xd1fec0u);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b06a7;
    s0 = xadd<PC>(s0, s1);
    s0 = xdiv<PC>(s0, e.r64f(0xd1fec8u));
    e.swf(esp + 0x10u, st32(s0));
    goto L_9b06b4;
L_9b06a7:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
L_9b06b4:;
    s0 = ld(e.srf(esp + 0x10u));
    esp = (u32)(esp - 0x8u);
    s0 = xmul<PC>(s0, e.r64f(0xd03dd0u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b06d9u); CallRet r = e.call(0x438aa0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b06d9u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_AddWrappedAngle
    e.swf(esp + 0xcu, st32(s0));
L_9b06dd:;
    eax = e.r32(esi);
    eax = e.r32(eax + 0x18u);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(eax + 0x2c0u, x0.u[0]);
    e.w32(eax + 0x2ccu, 0x2u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b070a;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b070au); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b070au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b070a:;
    eax = e.r32(esi);
    s0 = ld(e.rf(eax + 0x60u));
    x0 = X{{e.r32(edi + 0x100u), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x3cu)));
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.r64f(0xcf0ac0u);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = e.r64f(0xce3938u);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_9b074c;
    x1 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    goto L_9b0754;
L_9b074c:;
    x1 = X{{e.r32(0xceb4d4u), 0u, 0u, 0u}};
L_9b0754:;
    s2 = ld(e.srf(esp + 0x1cu));
    e.sw32(esp + 0x18u, x1.u[0]);
    s3 = s2;
    s4 = e.r64f(0xce3dc0u);
    s3 = xadd<PC>(s3, s4);
    s5 = ld(e.srf(esp + 0x18u));
    s3 = xadd<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x1cu, st32(s4));
    { double T = s3; s3 = s0; s0 = T; }
    s3 = xmul<PC>(s3, e.r64f(0xd7a348u));
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0790;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b0790:;
    s2 = ld(e.srf(esp + 0x18u));
    e.sw32(esp + 0x10u, x0.u[0]);
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b07aa;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    goto L_9b07b2;
L_9b07aa:;
    x0 = X{{e.r32(0xceb4d4u), 0u, 0u, 0u}};
L_9b07b2:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, s1);
    ecx = eax;
    edi = e.r32(ecx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = xsub<PC>(ld(e.srf(esp + 0x10u)), s0);
    e.swf(esp + 0x18u, st32(s0));
    if (!zf) goto L_9b07db;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b07dbu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b07dbu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b07db:;
    s0 = ld(e.rf(edi + 0x100u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b07fb;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    goto L_9b0815;
L_9b07fb:;
    s1 = ld(e.srf(esp + 0x1cu));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b080f;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    goto L_9b0815;
L_9b080f:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b0815:;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x20u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x20u));
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0832u); CallRet r = e.call(0x9fb800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b0832u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchFromAltitude
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = e.r32(eax + 0x538u);
    { e.retslot(esp - 4, 0x9b0842u); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0842u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    s0 = xmul<PC>(s0, e.r64f(0xd7a390u));
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx + 0x538u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x4cu));
    x0 = X{{e.r32(edx + 0x190u), 0u, 0u, 0u}};
    e.swf(esp + 0x1cu, st32(s0));
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0882;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    goto L_9b0888;
L_9b0882:;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
L_9b0888:;
    s0 = ld(e.srf(esp + 0x18u));
    eax = e.r32(eax + 0x18u);
    s1 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x1cu, x0.u[0]);
    s2 = s1;
    e.w8(eax + 0x2b0u, 0x0u);
    s0 = xsub<PC>(s0, s2);
    e.w32(eax + 0x2d8u, 0x1u);
    s2 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    goto L_1251a50;
L_9b08bc:;
    { e.retslot(esp - 4, 0x9b08c1u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b08c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    esi = e.r32(esi);
    s0 = ld(e.rf(eax + 0x66cu));
    edi = e.r32(esi + 0x1cu);
    ecx = e.r32(esi + 0x18u);
    e.wf(edi + 0x40u, st32(s0));
    { e.retslot(esp - 4, 0x9b08d7u); CallRet r = e.call(0x99b630u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b08d7u, 0); edx = r.edx; eax = r.eax; s0 = r.st0; }   // BSP_PilotCommand_GetPitchTargetOrLive
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = edi;
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b08ecu); CallRet r = e.call(0x9fabe0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b08ecu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Bot_SetDirectionFromHeadingPitch
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_1251a50:;
    e.wf(eax + 0x2b4u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x1251a5cu); CallRet r = e.callx(0x12519e0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x1251a5cu, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.sr32(esp); esp += 4;
    e.tick(); goto L_9b08bc;
}

// 0x9b1420 BSP_BotStateLandBegin_Steer: 636 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_9b1420(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    esp = (u32)(esp - 0x98u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    { e.retslot(esp - 4, 0x9b1439u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b1439u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    esi = eax + 0x4e0u;
    eax = e.sr32(ebp + 0x4u);
    ecx = 0x14u;
    edi = esp + 0x58u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.r32(eax + 0x8u);
    s0 = ld(e.rf(ecx + 0x1f0u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1476;
    x0 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    goto L_9b147c;
L_9b1476:;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
L_9b147c:;
    e.sw32(esp + 0x2cu, x0.u[0]);
    s0 = ld(e.srf(esp + 0x2cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b148fu); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9b148fu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x20u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xmul<PC>(s0, e.r64f(0xceff98u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b14aeu); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9b14aeu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    edx = e.sr32(ebp + 0x4u);
    e.swf(esp + 0x18u, st32(s0));
    ecx = e.r32(edx + 0x4u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b14c6;
    { e.retslot(esp - 4, 0x9b14c6u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b14c6u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b14c6:;
    esi = e.sr32(ebp + 0x4u);
    s0 = ld(e.rf(esi + 0xa8u));
    x0 = X{{e.r32(esi + 0x8cu), 0u, 0u, 0u}};
    e.swf(esp + 0x2cu, st32(s0));
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x40u));
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x90u), 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.sw32(esp + 0x58u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x94u), 0u, 0u, 0u}};
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd1ff40u));
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce74f8u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce5444u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b1530u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b1530u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = e.r64f(0xce3d40u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1556;
    s1 = xsub<PC>(s1, s0);
    s1 = xmul<PC>(s1, e.r64f(0xce3dc8u));
    s2 = 1.0;
    s1 = xsub<PC>(s2, s1);
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x3cu, st32(s0));
    goto L_9b155a;
L_9b1556:;
    s0 = s1;
L_9b155a:;
    eax = (u32)e.r16(0xf876b8u);
    ecx = e.r32(esi + 0x4u);
    edx = eax * 8;
    edx = (u32)(edx - eax);
    eax = e.r32(ecx + 0xdf4u);
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.rf(eax + edx * 4 + 0x9cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce38b8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xd7a238u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3850u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b15a9u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b15a9u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xdiv<PC>(s0, e.r64f(0xd1ff38u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(0xd1ff30u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b15ceu); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9b15ceu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = 1.0;
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b15f2;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_9b15f8;
L_9b15f2:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b15f8:;
    s1 = ld(e.srf(esp + 0x14u));
    e.sw32(esp + 0x30u, x0.u[0]);
    s2 = e.r64f(0xd7a328u);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1618;
    x0 = X{{e.r32(0xce3d34u), 0u, 0u, 0u}};
    goto L_9b161e;
L_9b1618:;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
L_9b161e:;
    x1 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.sw32(esp + 0x38u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s1));
    if ((cf||zf)) goto L_9b164c;
    e.sw32(esp + 0x14u, x0.u[0]);
    goto L_9b165e;
L_9b164c:;
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x14u, x2.u[0]);
L_9b165e:;
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = ld(e.srf(esp + 0x40u));
    if ((cf||zf)) goto L_9b1680;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = 0.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1699;
    x0 = x1;
    goto L_9b169f;
L_9b1680:;
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = 0.0;
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1699;
    x0 = x1;
    goto L_9b169f;
L_9b1699:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b169f:;
    e.sw32(esp + 0x10u, x0.u[0]);
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x30u, ecx);
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b179a;
    s1 = ld(e.srf(esp + 0x30u));
    esi = e.sr32(ebp + 0x4u);
    e.sw64f(esp + 0x30u, s1);
    esp = (u32)(esp - 0x14u);
    s0 = xdiv<PC>(s0, ld(e.rf(esi + 0x24u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s0 = xmul<PC>(s0, e.r64f(0xce3d40u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b1713u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b1713u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    edx = e.r32(esi + 0x8u);
    s0 = xsub<PC>(e.r64f(0xce3df0u), s0);
    s0 = xmul<PC>(s0, ld(e.rf(edx + 0x26cu)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xdiv<PC>(e.sr64f(esp + 0x30u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(0xceffb0u);
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1752;
    x0 = X{{e.r32(0xced9e0u), 0u, 0u, 0u}};
    goto L_9b1758;
L_9b1752:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b1758:;
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x10u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b176bu); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9b176bu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    s0 = xmul<PC>(s0, e.r64f(0xcf87c0u));
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x30u, st32(s0));
    if ((cf||zf)) goto L_9b179c;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x30u)));
    e.sw32(esp + 0x30u, x0.u[0]);
    goto L_9b179c;
L_9b179a:;
L_9b179c:;
    eax = e.sr32(ebp + 0x4u);
    s0 = ld(e.rf(eax + 0xa4u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b17c0u); CallRet r = e.call(0x438aa0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b17c0u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_AddWrappedAngle
    ecx = e.sr32(ebp + 0x4u);
    e.swf(esp + 0x10u, st32(s0));
    ecx = e.r32(ecx + 0x4u);
    s0 = ld(e.srf(esp + 0x10u));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9b17d9u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b17d9u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b17e2u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b17e2u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    ecx = e.sr32(ebp + 0x4u);
    eax = e.r32(ecx + 0x18u);
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(eax + 0x2c0u, st32(s0));
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x40u));
    edi = 0x2u;
    e.swf(esp + 0x10u, st32(s0));
    e.w32(eax + 0x2ccu, edi);
    s0 = ld(e.rf(0xce380cu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce3808u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xd7a2f0u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xceb4b0u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b1836u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b1836u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    edx = e.sr32(ebp + 0x4u);
    eax = e.r32(edx + 0x18u);
    e.wf(eax + 0x2c8u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s1 = s0;
    s2 = e.r64f(0xd7a280u);
    s1 = xmul<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = e.r64f(0xd7a220u);
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if ((cf||zf)) goto L_9b1870;
    x0 = X{{e.r32(0xce3d08u), 0u, 0u, 0u}};
    goto L_9b1876;
L_9b1870:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b1876:;
    e.sw32(esp + 0x10u, x0.u[0]);
    s3 = s0;
    s4 = ld(e.srf(esp + 0x10u));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x10u, st32(s4));
    s4 = ld(e.srf(esp + 0x10u));
    { double A = s4, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b18a8;
    s4 = xsub<PC>(s4, s2);
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x20u)));
    s5 = ld(e.srf(esp + 0x18u));
    s6 = s5;
    s2 = xmul<PC>(s2, s6);
    { double T = s5; s5 = s2; s2 = T; }
    s1 = xadd<PC>(s1, s5);
    goto L_9b18b4;
L_9b18a8:;
    s2 = s4;
    s4 = ld(e.srf(esp + 0x18u));
    s5 = s4;
    s2 = xmul<PC>(s2, s5);
    { double T = s4; s4 = s2; s2 = T; }
L_9b18b4:;
    x0 = X{{e.r32(0xce3930u), 0u, 0u, 0u}};
    s1 = xadd<PC>(s1, s4);
    x1 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    { double T = s3; s3 = s1; s1 = T; }
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x30u, st32(s3));
    s3 = s0;
    s3 = xsub<PC>(s3, e.r64f(0xce3dc0u));
    s2 = xmul<PC>(s2, s3);
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.srf(esp + 0x44u));
    if ((cf||zf)) goto L_9b192d;
    s3 = ld(e.srf(esp + 0x18u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b192b;
    { double T = s3; s3 = s0; s0 = T; }
    s3 = xmul<PC>(s3, e.r64f(0xd7a348u));
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    s4 = e.r64f(0xce3d88u);
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b190b;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
L_9b190b:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s3 = s1;
    s3 = xdiv<PC>(s3, ld(e.srf(esp + 0x18u)));
    s4 = s2;
    s0 = xsub<PC>(s0, s4);
    s0 = xmul<PC>(s0, s3);
    s3 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    goto L_9b192f;
L_9b192b:;
L_9b192d:;
    s0 = s2;
L_9b192f:;
    s2 = ld(e.srf(esp + 0x30u));
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    { double T = s1; s1 = s0; s0 = T; }
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    ecx = e.sr32(ebp + 0x4u);
    edx = e.r32(ecx + 0x8u);
    s0 = -s0;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edx + 0x1f0u));
    s0 = -s0;
    s0 = xmul<PC>(s0, e.r64f(0xd049a8u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = e.r64f(0xd7a250u);
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1986;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    goto L_9b198c;
L_9b1986:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
L_9b198c:;
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x18u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b19a4;
    e.sw8(ebp + 0x18u, 0x1u);
L_9b19a4:;
    s0 = ld(e.srf(esp + 0x48u));
    s1 = ld(e.srf(esp + 0x64u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b19e2;
    ecx = e.r32(ecx + 0x34u);
    { e.retslot(esp - 4, 0x9b19bau); CallRet r = e.call(0x6ba620u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b19bau, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_AirOpsHolder_ApproachSetback
    s0 = xmul<PC>(s0, e.r64f(0xd045f0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    s0 = xadd<PC>(s0, e.r64f(0xd7a308u));
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xsub<PC>(s1, e.r64f(0xd7a280u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b19e2;
    e.sw8(ebp + 0x18u, 0x1u);
L_9b19e2:;
    eax = e.sr32(ebp + 0x4u);
    ecx = e.r32(eax + 0x4u);
    esi = e.r32(eax + 0x8u);
    eax = (u32)e.r16(0xf876b8u);
    edx = eax * 8;
    edx = (u32)(edx - eax);
    eax = e.r32(ecx + 0xdf4u);
    s0 = ld(e.rf(eax + edx * 4 + 0x9cu));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x38u);
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0x9b1a13u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1a13u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.sw64f(esp + 0x18u, s0);
    s0 = ld(e.srf(esp + 0x20u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xcf87c8u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce6630u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce6448u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3854u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b1a4eu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b1a4eu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    ecx = esi;
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0x9b1a59u); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1a59u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    s1 = e.sr64f(esp + 0x18u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b1ac7;
    ecx = e.sr32(ebp + 0x4u);
    s0 = ld(e.srf(esp + 0x48u));
    ecx = e.r32(ecx + 0x4u);
    e.sw64f(esp + 0x20u, s0);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x38u);
    { e.retslot(esp - 4, 0x9b1a7cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1a7cu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    s0 = xmul<PC>(s0, e.r64f(0xd7a2b0u));
    s1 = e.sr64f(esp + 0x20u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b1ac7;
    ecx = e.sr32(ebp + 0x4u);
    s0 = ld(e.srf(esp + 0x44u));
    edx = e.r32(ecx + 0x4u);
    eax = e.r32(edx + 0x538u);
    s1 = ld(e.rf(eax + 0xa0u));
    s1 = xmul<PC>(s1, e.r64f(0xd045f0u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b1ac7;
    eax = e.r32(ecx + 0x18u);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    e.w32(eax + 0x2d0u, 0x1u);
    goto L_9b1b1c;
L_9b1ac7:;
    ecx = e.sr32(ebp + 0x4u);
    edx = e.r32(ecx + 0x8u);
    s0 = ld(e.rf(edx + 0x1f0u));
    s0 = -s0;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1aef;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    goto L_9b1b13;
L_9b1aef:;
    s1 = ld(e.rf(edx + 0x1ecu));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1b0d;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    goto L_9b1b13;
L_9b1b0d:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_9b1b13:;
    eax = e.r32(ecx + 0x18u);
    e.w32(eax + 0x2d0u, edi);
L_9b1b1c:;
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.w32(eax + 0x2bcu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1c7e;
    s0 = ld(e.srf(esp + 0x14u));
    ecx = e.sr32(ebp + 0x4u);
    x1 = X{{e.r32(ecx + 0xa4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    e.sw32(esp + 0x2cu, x1.u[0]);
    s0 = 1.0;
    e.sw32(esp + 0x64u, x0.u[0]);
    e.swf(esp + 0xcu, st32(s0));
    s1 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = 0.0;
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b1b76u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b1b76u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s1 = ld(e.srf(esp + 0x38u));
    s1 = -s1;
    s1 = xmul<PC>(s1, e.r64f(0xcf87c0u));
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xadd<PC>(s0, s0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x48u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1ba8;
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    goto L_9b1bae;
L_9b1ba8:;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
L_9b1bae:;
    e.sw32(esp + 0x54u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x54u));
    s1 = ld(e.srf(esp + 0x4cu));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1beb;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
L_9b1beb:;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b1bfeu); CallRet r = e.call(0x438aa0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b1bfeu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_AddWrappedAngle
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b1c1e;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x30u, st32(s0));
    goto L_9b1c20;
L_9b1c1e:;
L_9b1c20:;
    s0 = ld(e.srf(esp + 0x30u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x14u, st32(s0));
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x30u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x58u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b1c62u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9b1c62u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    eax = e.sr32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0x4u);
    e.swf(esp, st32(s0));
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b1c7eu); CallRet r = e.call(0x7c07a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b1c7eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Plane_ArmDirectionHoldHeadingScaled
L_9b1c7e:;
    eax = e.sr32(ebp + 0x4u);
    s0 = ld(e.rf(eax + 0x24u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x5cu));
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0x9b1c94u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b1c94u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.srf(esp + 0x2cu));
    ecx = e.sr32(ebp + 0x4u);
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x38u)));
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x4ecu));
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9b1cc4u); CallRet r = e.call(0x9b1300u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1cc4u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotApproachLand_MinSpeed
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce38c8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b1cd9u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b1cd9u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    ecx = e.sr32(ebp + 0x4u);
    e.swf(esp + 0x38u, st32(s0));
    { e.retslot(esp - 4, 0x9b1ce5u); CallRet r = e.call(0x9b1300u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1ce5u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotApproachLand_MinSpeed
    e.swf(esp + 0x20u, st32(s0));
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x20u));
    eax = e.sr32(ebp + 0x4u);
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.rf(eax + 0x4cu));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    if (zf) goto L_9b1d33;
    eax = e.r32(eax + 0x4u);
    edx = e.r32(eax);
    ecx = eax;
    eax = e.r32(edx + 0x38u);
    { e.retslot(esp - 4, 0x9b1d13u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b1d13u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    s0 = xsub<PC>(s0, e.r64f(0xd09450u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b1d33;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    goto L_9b1d39;
L_9b1d33:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
L_9b1d39:;
    ecx = e.sr32(ebp + 0x4u);
    eax = e.r32(ecx + 0x18u);
    edi = e.sr32(esp); esp += 4;
    goto L_1251a78;
L_9b1d48:;
    e.w8(eax + 0x2b0u, 0x1u);
    e.w32(eax + 0x2d8u, 0x1u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_1251a78:;
    e.w32(eax + 0x2b4u, x0.u[0]);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x1251a86u); CallRet r = e.callx(0x12519e0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x1251a86u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.sr32(esp); esp += 4;
    e.tick(); goto L_9b1d48;
}

}  // namespace ba
