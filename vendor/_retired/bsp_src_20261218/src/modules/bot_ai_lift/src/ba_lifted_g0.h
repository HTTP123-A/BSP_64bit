#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "ba_lift.h"
namespace ba {

// 0x49a360 BSP_PathRunner_Tick: 49 lenh exe, ret 0x4
template <int PC, class E> CallRet l_49a360(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = ld(e.rf(esi + 0x18u));
    s1 = ld(e.rf(0xf876a4u));
    s1 = xsub<PC>(s1, e.r64f(0xce6840u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = ld(e.rf(esi + 0x130u));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = s1;
    if ((cf||zf)) goto L_49a3a8;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s1));
    s1 = e.r64f(0xd7a2b0u);
    s2 = ld(e.srf(esp + 0x8u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_49a3c6;
    x0 = X{{e.r32(0xce3854u), 0u, 0u, 0u}};
    goto L_49a3cc;
L_49a3a8:;
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = 1.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_49a3c6;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_49a3cc;
L_49a3c6:;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
L_49a3cc:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    e.w32(esi + 0x130u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x130u)));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x84u)));
    e.wf(esi + 0x84u, st32(s0));
    { e.retslot(esp - 4, 0x49a3edu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x49a3edu, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_49a3fc;
    { e.retslot(esp - 4, 0x49a3f8u); CallRet r = e.call(0x496bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x49a3f8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SceneTraffic_UpdateMembers
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_49a3fc:;
    { e.retslot(esp - 4, 0x49a401u); CallRet r = e.call(0x48a5a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x49a401u, 0); eax = r.eax; edx = r.edx; }   // BSP_TrafficRuntime_KillAllMembers
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9bfee0 BSP_BotStateFollow_SteerGeometry: 1795 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9bfee0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    esp = (u32)(esp - 0x78u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0x85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_9c0026;
    eax = e.r32(esi + 0x4u);
    ebx = e.r32(eax + 0x4u);
    { u8 A = e.r8(ebx + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bff2a;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bff12u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bff12u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = ebx + 0xccu;
    ecx = ebx + 0x110u;
    e.w8(ebx + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x9bff2au); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bff2au, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_9bff2a:;
    ebx = (u32)(ebx + 0x110u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    edi = esi + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bff40u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bff40u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    edx = e.r32(esi + 0x4u);
    ebx = e.r32(edx + 0x4u);
    { u8 A = e.r8(ebx + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bff6e;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bff56u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bff56u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = ebx + 0xccu;
    ecx = ebx + 0x110u;
    e.w8(ebx + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x9bff6eu); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bff6eu, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_9bff6e:;
    ebp = e.r32(esi + 0x2cu);
    { u8 A = e.sr8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bff81;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9bff81u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bff81u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bff81:;
    eax = ebp + 0xccu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x110u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = eax + 0x20u;
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bff9cu); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bff9cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    ecx = e.r32(esi + 0x6cu);
    s0 = ld(e.rf(ecx));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x80u)));
    s0 = xdiv<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(edi));
    e.wf(esi + 0x44u, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    e.wf(esi + 0x4cu, st32(s0));
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bffd3;
    ecx = edi;
    { e.retslot(esp - 4, 0x9bffd3u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bffd3u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bffd3:;
    s0 = ld(e.rf(edi + 0xecu));
    eax = edi + 0xccu;
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x78u, st32(s1));
    s1 = ld(e.rf(eax + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x7cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x44u)));
    e.wf(esi + 0x44u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x7cu)));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x80u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4cu)));
    e.wf(esi + 0x4cu, st32(s0));
    goto L_9c16d2;
L_9c0026:;
    edx = e.r32(esi + 0x4u);
    x0 = X{{e.r32(esi + 0x30u), 0u, 0u, 0u}};
    edi = e.r32(edx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x68u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, x0.u[0]);
    if (!zf) goto L_9c0052;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c0052u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c0052u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c0052:;
    s0 = ld(e.rf(edi + 0xfcu));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s1 = ld(e.srf(esp + 0x78u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c00b5;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x2cu, st32(s0));
    goto L_9c00c0;
L_9c00b5:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
L_9c00c0:;
    ecx = e.r32(esi + 0x2cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x50u);
    { e.retslot(esp - 4, 0x9c00cau); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c00cau, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x34u, st32(s0));
    eax = e.r32(esi + 0x6cu);
    s0 = ld(e.srf(esp + 0x2cu));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x40u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x48u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x44u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9c00fcu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9c00fcu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    eax = e.r32(esi + 0x2cu);
    e.swf(esp + 0x38u, st32(s0));
    ecx = eax + 0xab0u;
    { e.retslot(esp - 4, 0x9c010eu); CallRet r = e.call(0x7d7da0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c010eu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneFlightController_LeaderTurnRate
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c012du); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9c012du, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s1 = ld(e.srf(esp + 0x78u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c0168;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
L_9c0168:;
    s1 = ld(e.srf(esp + 0x34u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c017bu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9c017bu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    eax = e.r32(esi + 0x4u);
    s0 = ld(e.srf(esp + 0x38u));
    ecx = e.r32(eax + 0x4u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    e.swf(esp + 0x44u, st32(s0));
    { e.retslot(esp - 4, 0x9c01b8u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c01b8u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x18u, st32(s0));
    esp = (u32)(esp - 0x8u);
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9c01d3u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9c01d3u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x18u, st32(s0));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x40u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_9c0217;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw8(esp + 0x13u, 0x0u);
    if (cf) goto L_9c0203;
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.r64f(0xce3830u);
    goto L_9c0247;
L_9c0203:;
    s0 = e.r64f(0xcf48a0u);
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_9c0239;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_9c0251;
L_9c0217:;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw8(esp + 0x13u, 0x1u);
    if (cf) goto L_9c023d;
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.r64f(0xce3830u);
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_9c0239;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_9c0251;
L_9c0239:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x3u);
    goto L_9c0251;
L_9c023d:;
    s0 = e.r64f(0xcf48a0u);
    s1 = ld(e.srf(esp + 0x18u));
L_9c0247:;
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    if (!cf) goto L_9c0251;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x4u);
L_9c0251:;
    ecx = e.r32(esi + 0x2cu);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x34u);
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c0260u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c0260u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s1 = ld(e.srf(esp + 0x7cu));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c02a4;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x2cu, st32(s0));
    goto L_9c02af;
L_9c02a4:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
L_9c02af:;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    ecx = e.r32(eax + 0x8u);
    x0 = X{{e.r32(ecx + 0x270u), 0u, 0u, 0u}};
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c02d1u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c02d1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c02ec;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c02e0u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9c02e0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c02ec;
    ecx = e.r32(esi + 0x6cu);
    s0 = ld(e.rf(ecx + 0xcu));
    goto L_9c02f2;
L_9c02ec:;
    edx = e.r32(esi + 0x6cu);
    s0 = ld(e.rf(edx + 0x10u));
L_9c02f2:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x8u);
    e.swf(esp + 0x1cu, st32(s0));
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = ld(e.rf(ecx + 0x18cu));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s0));
    if (!zf) goto L_9c0900;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x13u));
    s0 = ld(e.srf(esp + 0x18u));
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s1 = e.r64f(0xce3830u);
    if (!zf) goto L_9c03a5;
    s0 = xadd<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s1;
    s2 = xsub<PC>(s2, s0);
    goto L_9c0409;
L_9c03a5:;
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s1;
    s2 = xadd<PC>(s2, s0);
L_9c0409:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x58u, st32(s2));
    s2 = ld(e.srf(esp + 0x50u));
    s3 = s2;
    s3 = xadd<PC>(s3, s0);
    e.swf(esp + 0x5cu, st32(s3));
    s3 = ld(e.srf(esp + 0x58u));
    s3 = xadd<PC>(s3, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x20u, st32(s3));
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    s3 = e.r64f(0xd7a308u);
    if (zf) goto L_9c044b;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c05a9;
L_9c0442:;
    s4 = ld(e.srf(esp + 0x1cu));
    goto L_9c0508;
L_9c044b:;
    x2 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9c0442; }
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    s1 = s2;
    e.sw32(esp + 0x38u, x1.u[0]);
L_9c0463:;
    s1 = ld(e.srf(esp + 0x38u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = xmul<PC>(s1, e.r64f(0xd7a280u));
    e.swf(esp + 0x24u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x24u)), s0);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c0486u); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c0486u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    e.swf(esp + 0x20u, st32(s0));
    edx = esp + 0x20u;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x9c0497u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c0497u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    e.swf(esp + 0x20u, st32(s0));
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0 = x1;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x40u)));
    e.sw32(esp + 0x58u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x20u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = 1.0;
    s1 = xsub<PC>(s2, s1);
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s2;
    s4 = e.r64f(0xd7a308u);
    s3 = xmul<PC>(s3, s4);
    { double T = s4; s4 = s1; s1 = T; }
    s3 = xmul<PC>(s3, s4);
    s0 = xsub<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x5cu, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    s2 = xmul<PC>(s2, s1);
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    s3 = xsub<PC>(ld(e.srf(esp + 0x24u)), s3);
    e.swf(esp + 0x38u, st32(s3));
    s3 = ld(e.srf(esp + 0x50u));
    s4 = ld(e.srf(esp + 0x4cu));
    { double T = s4; s4 = s1; s1 = T; }
    { double T = s4; s4 = s3; s3 = T; }
    { double T = s4; s4 = s2; s2 = T; }
L_9c0508:;
    s5 = ld(e.srf(esp + 0x5cu));
    s6 = ld(e.srf(esp + 0x38u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x2cu)));
    s5 = xsub<PC>(s5, s6);
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.srf(esp + 0x20u));
    s5 = xadd<PC>(s5, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x5cu, st32(s5));
    s5 = ld(e.srf(esp + 0x5cu));
    s6 = 0.0;
    { double A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0863;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s6 = s0;
    if (!zf) goto L_9c0689;
    s1 = xsub<PC>(s1, s6);
    { double T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0x4cu, st32(s5));
    s5 = s0;
    s2 = xsub<PC>(s2, s5);
    { double T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x50u, st32(s4));
    s4 = s2;
    s4 = xmul<PC>(s4, e.r64f(0xce3d28u));
    s4 = xadd<PC>(s4, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x4cu));
    s4 = xadd<PC>(s4, ld(e.srf(esp + 0x40u)));
    s4 = xmul<PC>(s4, e.r64f(0xd7a280u));
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.srf(esp + 0x20u));
    { double A = s4, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_9c081f;
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = s4;
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x20u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s4 = s0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    if ((cf||zf)) goto L_9c05ba;
    s1 = xadd<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x24u, st32(s3));
    s1 = xmul<PC>(s1, s2);
    e.sw64f(esp + 0x6cu, s1);
    s0 = xdiv<PC>(ld(e.srf(esp + 0x24u)), s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    goto L_9c05d8;
L_9c05a9:;
    e.sw32(esp + 0x38u, x0.u[0]);
    s1 = s2;
    e.tick(); goto L_9c0463;
L_9c05ba:;
    s1 = xsub<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x24u, st32(s3));
    s1 = xmul<PC>(s1, s2);
    e.sw64f(esp + 0x6cu, s1);
    s1 = ld(e.srf(esp + 0x24u));
    s1 = -s1;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
L_9c05d8:;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c05e0u); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c05e0u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x68u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x18u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s1 = ld(e.srf(esp + 0x14u));
    s1 = -s1;
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    ecx = esp + 0x20u;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0x9c064fu); CallRet r = e.call(0x42be90u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c064fu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_AbsFloatByRef_Provisional
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x14u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c0664u); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c0664u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x68u));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s2 = xmul<PC>(s2, e.r64f(0xce3828u));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x28u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    goto L_9c07b6;
L_9c0689:;
    s1 = xadd<PC>(s1, s6);
    { double T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0x4cu, st32(s5));
    s5 = s0;
    s2 = xsub<PC>(s2, s5);
    { double T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x50u, st32(s4));
    s4 = s2;
    s4 = xmul<PC>(s4, e.r64f(0xce3d28u));
    s4 = xadd<PC>(s4, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x4cu));
    s4 = xadd<PC>(s4, ld(e.srf(esp + 0x40u)));
    s4 = xmul<PC>(s4, e.r64f(0xd7a280u));
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.srf(esp + 0x20u));
    s5 = s0;
    s5 = -s5;
    { double A = s5, B = s4; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_9c081f;
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = s4;
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x20u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s4 = s0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    if ((cf||zf)) goto L_9c06f8;
    s1 = xadd<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x24u, st32(s3));
    s1 = xmul<PC>(s1, s2);
    e.sw64f(esp + 0x6cu, s1);
    s0 = xdiv<PC>(ld(e.srf(esp + 0x24u)), s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    goto L_9c0716;
L_9c06f8:;
    s1 = xsub<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x24u, st32(s3));
    s1 = xmul<PC>(s1, s2);
    e.sw64f(esp + 0x6cu, s1);
    s1 = ld(e.srf(esp + 0x24u));
    s1 = -s1;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
L_9c0716:;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c071eu); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c071eu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x68u));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    ecx = esp + 0x20u;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0x9c0781u); CallRet r = e.call(0x42be90u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c0781u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_AbsFloatByRef_Provisional
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x14u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c0796u); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c0796u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x68u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x18u)));
    { double T = s2; s2 = s1; s1 = T; }
    s2 = xmul<PC>(s2, e.r64f(0xce3828u));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x28u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
L_9c07b6:;
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x28u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c0829;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x5cu));
L_9c07d6:;
    s1 = ld(e.srf(esp + 0x50u));
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x2cu)));
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = -s1;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c086d;
L_9c0800:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    if (zf) goto L_9c08f5;
L_9c0814:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(0xe0e2fbu));
    goto L_9c0ee1;
L_9c081f:;
    s0 = s4;
    s2 = s3;
    s0 = s1;
    e.tick(); goto L_9c07d6;
L_9c0829:;
    s1 = ld(e.srf(esp + 0x5cu));
    s2 = ld(e.srf(esp + 0x7cu));
    s3 = ld(e.srf(esp + 0x2cu));
    s0 = xmul<PC>(s0, s3);
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = -s1;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c08df;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    goto L_9c086d;
L_9c0863:;
    s0 = s5;
    s1 = s2;
L_9c086d:;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x5cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c08d8;
    s1 = ld(e.srf(esp + 0x58u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x38u, st32(s1));
    s1 = 0.0;
    s2 = ld(e.srf(esp + 0x38u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c08a9;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    goto L_9c08b5;
L_9c08a9:;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x38u)));
    e.sw32(esp + 0x38u, x1.u[0]);
L_9c08b5:;
    s1 = ld(e.srf(esp + 0x38u));
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xd7a270u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0ecb;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(0xe0e2fau));
    goto L_9c0ee1;
L_9c08d8:;
    goto L_9c0ecb;
L_9c08df:;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_9c08e7:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, x0.u[0]);
    if (zf) { e.tick(); goto L_9c0814; }
L_9c08f5:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(0xe0e2f9u));
    goto L_9c0ee1;
L_9c0900:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c0bd2;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x13u));
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c0967;
    s0 = ld(e.srf(esp + 0x1cu));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    s1 = s0;
    e.sw32(esp + 0x28u, x0.u[0]);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x18u)));
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xce3d28u));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = s0;
    s1 = xadd<PC>(s1, s0);
    e.sw64f(esp + 0x78u, s1);
    s2 = ld(e.srf(esp + 0x38u));
    s3 = 1.0;
    s2 = xsub<PC>(s3, s2);
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    goto L_9c09b9;
L_9c0967:;
    s0 = ld(e.srf(esp + 0x18u));
    s0 = -s0;
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s1 = xmul<PC>(s1, e.r64f(0xce3d28u));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = s0;
    s1 = xadd<PC>(s1, s0);
    e.sw64f(esp + 0x78u, s1);
    s2 = ld(e.srf(esp + 0x38u));
    s3 = 1.0;
    s2 = xsub<PC>(s3, s2);
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
L_9c09b9:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xadd<PC>(s1, e.sr64f(esp + 0x78u));
    e.swf(esp + 0x5cu, st32(s1));
    s1 = ld(e.srf(esp + 0x58u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x38u, st32(s1));
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    if (zf) goto L_9c0a6d;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0af7;
L_9c09f6:;
    s0 = ld(e.srf(esp + 0x1cu));
L_9c09fc:;
    s1 = ld(e.srf(esp + 0x5cu));
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x2cu)));
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x5cu, st32(s1));
    s1 = ld(e.srf(esp + 0x5cu));
    s2 = 0.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0b80;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s1 = ld(e.srf(esp + 0x18u));
    if (!zf) goto L_9c0aff;
    s1 = xsub<PC>(e.r64f(0xce3830u), s1);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xmul<PC>(s1, s0);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xd20a20u));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    goto L_9c0b31;
L_9c0a6d:;
    x2 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9c09f6; }
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x38u, x1.u[0]);
L_9c0a7f:;
    s1 = ld(e.srf(esp + 0x38u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = xmul<PC>(s1, e.r64f(0xd7a280u));
    e.swf(esp + 0x3cu, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x3cu)), s0);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c0aa2u); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c0aa2u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    e.swf(esp + 0x28u, st32(s0));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x40u)));
    e.sw32(esp + 0x58u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = 1.0;
    s1 = xsub<PC>(s2, s1);
    s1 = xmul<PC>(s1, e.sr64f(esp + 0x78u));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, s0);
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xsub<PC>(ld(e.srf(esp + 0x24u)), s1);
    e.swf(esp + 0x24u, st32(s1));
    e.tick(); goto L_9c09fc;
L_9c0af7:;
    e.sw32(esp + 0x38u, x0.u[0]);
    e.tick(); goto L_9c0a7f;
L_9c0aff:;
    s1 = xadd<PC>(s1, e.r64f(0xce3830u));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xmul<PC>(s1, s0);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xd20a20u));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
L_9c0b31:;
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = ld(e.srf(esp + 0x7cu));
    s2 = ld(e.srf(esp + 0x38u));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x2cu)));
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = -s1;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0b82;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.tick(); goto L_9c08e7;
L_9c0b80:;
L_9c0b82:;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x5cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0ecb;
    s0 = ld(e.srf(esp + 0x58u));
    ecx = esp + 0x38u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x38u, st32(s0));
    { e.retslot(esp - 4, 0x9c0bb1u); CallRet r = e.call(0x42be90u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c0bb1u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_AbsFloatByRef_Provisional
    s1 = ld(e.srf(esp + 0x5cu));
    s1 = xmul<PC>(s1, e.r64f(0xd7a270u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0ecb;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(0xe0e2fau));
    goto L_9c0ee1;
L_9c0bd2:;
    s0 = ld(e.srf(esp + 0x18u));
    { u8 A = (u8)ebx, B = (u8)(0x4u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x13u));
    if (!zf) goto L_9c0e4e;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c0c2b;
    s0 = xsub<PC>(s0, e.r64f(0xce3830u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, e.r64f(0xd20a20u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(s0, e.r64f(0xd7a210u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    goto L_9c0c6d;
L_9c0c2b:;
    s0 = xadd<PC>(s0, e.r64f(0xce3830u));
    s0 = -s0;
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, e.r64f(0xd20a20u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
L_9c0c6d:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x38u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s0 = xsub<PC>(e.r64f(0xd7a2b0u), s0);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x28u, st32(s0));
    if (zf) goto L_9c0d0b;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9c0d15;
L_9c0ca2:;
    s0 = ld(e.srf(esp + 0x1cu));
L_9c0ca6:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s1 = ld(e.srf(esp + 0x6cu));
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x2cu)));
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = e.r64f(0xce3d28u);
    if (!zf) goto L_9c0d9c;
    s3 = s2;
    s1 = xsub<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x28u, st32(s2));
    s1 = xmul<PC>(s1, s0);
    e.sw64f(esp + 0x58u, s1);
    s2 = ld(e.srf(esp + 0x28u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    goto L_9c0dca;
L_9c0d0b:;
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x28u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9c0ca2; }
L_9c0d15:;
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x9c0d1eu); CallRet r = e.call(0x42be90u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c0d1eu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_AbsFloatByRef_Provisional
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9c0d41u); CallRet r = e.call(0x42cf10u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9c0d41u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Geometry_AsinClamped
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s1 = ld(e.srf(esp + 0x38u));
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s2 = 1.0;
    s1 = xsub<PC>(s2, s1);
    s2 = ld(e.srf(esp + 0x14u));
    s3 = e.r64f(0xd7a308u);
    s2 = xmul<PC>(s2, s3);
    { double T = s3; s3 = s1; s1 = T; }
    s2 = xmul<PC>(s2, s3);
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = ld(e.srf(esp + 0x28u));
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    e.tick(); goto L_9c0ca6;
L_9c0d9c:;
    s1 = xadd<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x28u, st32(s2));
    s1 = xmul<PC>(s1, s0);
    e.sw64f(esp + 0x58u, s1);
    s2 = ld(e.srf(esp + 0x28u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
L_9c0dca:;
    s0 = ld(e.srf(esp + 0x14u));
    x0 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    s0 = -s0;
    x2 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x2cu)));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x7cu, st32(s0));
    if ((cf||zf)) goto L_9c0e0c;
    e.sw32(esp + 0x28u, x0.u[0]);
    goto L_9c0e19;
L_9c0e0c:;
    x3 = x1;
    x3.u[0] = bitsf(fbits(x3.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x28u, x3.u[0]);
L_9c0e19:;
    x0 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c0e2c;
    e.sw32(esp + 0x20u, x0.u[0]);
    goto L_9c0e36;
L_9c0e2c:;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x20u, x1.u[0]);
L_9c0e36:;
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) { e.tick(); goto L_9c0800; }
    s0 = e.sr64f(esp + 0x58u);
    goto L_9c0eb6;
L_9c0e4e:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s1 = e.r64f(0xce3830u);
    if (!zf) goto L_9c0e84;
    s0 = xadd<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = -s1;
    e.swf(esp + 0x28u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x24u, st32(s0));
    goto L_9c0eac;
L_9c0e84:;
    s0 = xsub<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x24u, st32(s0));
L_9c0eac:;
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
L_9c0eb6:;
    edx = esp + 0x28u;
    e.swf(esp + 0x28u, st32(s0));
    ecx = esp + 0x38u;
    { e.retslot(esp - 4, 0x9c0ec7u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c0ec7u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    e.swf(esp + 0x28u, st32(s0));
L_9c0ecb:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(0xe0e2f9u));
    if (!zf) goto L_9c0ed9;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(0xe0e2fbu));
L_9c0ed9:;
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)((u8)eax | e.r8(0xe0e2f8u)));
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
L_9c0ee1:;
    s0 = ld(e.srf(esp + 0x28u));
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    edi = e.r32(esi + 0x2cu);
    e.w32(esi + 0x5cu, x0.u[0]);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x28u, st32(s0));
    if (!zf) goto L_9c0f0d;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c0f0du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c0f0du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c0f0d:;
    s0 = ld(e.rf(edi + 0xecu));
    eax = edi + 0xccu;
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s1 = ld(e.srf(esp + 0x6cu));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c0f5b;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x38u, st32(s0));
    goto L_9c0f66;
L_9c0f5b:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
L_9c0f66:;
    s0 = ld(e.srf(esp + 0x38u));
    s1 = e.r64f(0xd7a358u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c0f80;
    x0 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    goto L_9c0f86;
L_9c0f80:;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
L_9c0f86:;
    s0 = ld(e.srf(esp + 0x34u));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c0fb0;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x38u, st32(s0));
    goto L_9c0fb2;
L_9c0fb0:;
L_9c0fb2:;
    s0 = ld(e.srf(esp + 0x38u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x68u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    e.swf(esp + 0x60u, st32(s0));
    if (!zf) goto L_9c1007;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1007u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1007u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1007:;
    x0 = X{{e.r32(edi + 0xf0u), 0u, 0u, 0u}};
    eax = edi + 0xccu;
    edx = esp + 0x58u;
    ecx = esp + 0x78u;
    e.sw32(esp + 0x5cu, x0.u[0]);
    { e.retslot(esp - 4, 0x9c1028u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1028u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(esi + 0x2cu);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x58u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x5cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x60u, x0.u[0]);
    if (!zf) goto L_9c1059;
    { e.retslot(esp - 4, 0x9c1059u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1059u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1059:;
    { u8 A = e.r8(0xe0e2fau), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c1241;
    edx = e.r32(esi + 0x4u);
    edi = e.r32(edx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c107b;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c107bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c107bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c107b:;
    s0 = ld(e.rf(edi + 0xfcu));
    ecx = esp + 0x78u;
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x34u)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x80u, st32(s0));
    { e.retslot(esp - 4, 0x9c10aeu); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c10aeu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x68u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0x6cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x60u)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.rf(esi + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(esi + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.wf(esi + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    e.wf(esi + 0x4cu, st32(s0));
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c111e;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c111eu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c111eu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c111e:;
    s0 = ld(e.rf(edi + 0xfcu));
    edx = esp + 0x78u;
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x44u)));
    ecx = esp + 0x68u;
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x48u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x4cu)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    e.swf(esp + 0x80u, st32(s0));
    { e.retslot(esp - 4, 0x9c116du); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c116du, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s1 = e.r64f(0xce3d10u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x68u, st32(s1));
    s1 = ld(e.srf(esp + 0x7cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x6cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x78u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x7cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x78u)));
    e.wf(esi + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x48u)));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.wf(esi + 0x4cu, st32(s0));
    ecx = e.r32(esi + 0x6cu);
    s0 = ld(e.rf(ecx));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x78u, st32(s1));
    s1 = ld(e.srf(esp + 0x5cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x7cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x60u)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x78u)));
    e.wf(esi + 0x44u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x7cu)));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.wf(esi + 0x4cu, st32(s0));
    goto L_9c16c0;
L_9c1241:;
    { u8 A = e.r8(0xe0e2f8u), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c15c0;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x68u));
    s1 = ld(e.srf(esp + 0x2cu));
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s2 = s1;
    e.w32(esi + 0x5cu, x0.u[0]);
    s0 = xdiv<PC>(s0, s2);
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x6cu)), s0);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x2cu, st32(s0));
    if (zf) goto L_9c12b7;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x2cu)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    goto L_9c12c3;
L_9c12b7:;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x30u)));
    e.sw32(esp + 0x30u, x0.u[0]);
L_9c12c3:;
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x78u, st32(s1));
    s1 = ld(e.srf(esp + 0x5cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x7cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x60u)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.rf(esi + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x7cu)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    e.wf(esi + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    e.wf(esi + 0x4cu, st32(s0));
    edx = e.r32(esi + 0x4u);
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x44u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4cu)));
    e.swf(esp + 0x30u, st32(s0));
    edi = e.r32(edx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c1365;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1365u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1365u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1365:;
    x0 = X{{e.r32(edi + 0x104u), 0u, 0u, 0u}};
    s0 = ld(e.rf(edi + 0xfcu));
    e.swf(esp + 0x68u, st32(s0));
    e.sw32(esp + 0x38u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x68u));
    ecx = esp + 0x4cu;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x50u, st32(s0));
    { e.retslot(esp - 4, 0x9c13a4u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c13a4u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = e.r64f(0xd7a358u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c13c2;
    x0 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    goto L_9c13c8;
L_9c13c2:;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
L_9c13c8:;
    s0 = ld(e.srf(esp + 0x14u));
    e.sw32(esp + 0x34u, x0.u[0]);
    s1 = e.r64f(0xd7a210u);
    s1 = xadd<PC>(s1, s0);
    s2 = ld(e.srf(esp + 0x34u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c142e;
    s1 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = ld(e.srf(esp + 0x38u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x40u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x68u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x6cu, st32(s1));
    goto L_9c1432;
L_9c142e:;
L_9c1432:;
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x74u;
    e.swf(esp, st32(s0));
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9c144du); CallRet r = e.call(0x4f4840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9c144du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Circle2D_TangentPointsFrom
    { u8 A = e.r8(0xe0e2f9u), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9c1480;
    s0 = ld(e.srf(esp + 0x78u));
    x0 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.w32(esi + 0x60u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x64u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    goto L_9c14a9;
L_9c1480:;
    s0 = ld(e.srf(esp + 0x58u));
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.w32(esi + 0x60u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x64u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
L_9c14a9:;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x6cu)));
    ecx = esp + 0x4cu;
    e.w32(esi + 0x68u, x0.u[0]);
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp + 0x50u, st32(s0));
    { e.retslot(esp - 4, 0x9c14cfu); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c14cfu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    edx = e.r32(esi + 0x6cu);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9c152d;
    x0 = X{{e.r32(0xd7a2f0u), 0u, 0u, 0u}};
    e.sw64f(esp + 0x40u, s0);
    edx = esp + 0x34u;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x38u, x0.u[0]);
    { e.retslot(esp - 4, 0x9c1509u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c1509u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    s0 = xdiv<PC>(e.sr64f(esp + 0x40u), s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x50u, st32(s0));
    goto L_9c152f;
L_9c152d:;
L_9c152f:;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c1545;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1545u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1545u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1545:;
    s0 = ld(e.rf(edi + 0xfcu));
    ecx = e.r32(esi + 0x4u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.wf(esi + 0x44u, st32(s0));
    edi = e.r32(ecx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c1568;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1568u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1568u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1568:;
    s0 = ld(e.rf(edi + 0x104u));
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.wf(esi + 0x4cu, st32(s0));
    e.w32(esi + 0x50u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x54u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.w32(esi + 0x58u, x0.u[0]);
    edx = e.r32(esi + 0x4u);
    edi = e.r32(edx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c15a9;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c15a9u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c15a9u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c15a9:;
    x0 = X{{e.r32(edi + 0x100u), 0u, 0u, 0u}};
    e.w32(esi + 0x64u, x0.u[0]);
    e.w32(esi + 0x54u, x0.u[0]);
    goto L_9c16d2;
L_9c15c0:;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c15d6;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c15d6u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c15d6u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c15d6:;
    s0 = ld(e.rf(edi + 0xecu));
    eax = edi + 0xccu;
    e.swf(esp + 0x4cu, st32(s0));
    ecx = esp + 0x4cu;
    s0 = ld(e.rf(eax + 0x28u));
    e.swf(esp + 0x50u, st32(s0));
    { e.retslot(esp - 4, 0x9c15f6u); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9c15f6u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    { u8 A = e.r8(0xe0e2f9u), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x78u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s1 = s0;
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x50u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x4cu, st32(s0));
    if (zf) goto L_9c1656;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x4cu)));
    e.sw32(esp + 0x4cu, x0.u[0]);
    goto L_9c1662;
L_9c1656:;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x50u)));
    e.sw32(esp + 0x50u, x0.u[0]);
L_9c1662:;
    ecx = e.r32(esi + 0x4u);
    edi = e.r32(ecx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c1678;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1678u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1678u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1678:;
    edx = e.r32(esi + 0x6cu);
    s0 = ld(e.rf(edx));
    eax = e.r32(esi + 0x4u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4cu)));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.wf(esi + 0x44u, st32(s0));
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c16a0;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c16a0u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c16a0u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c16a0:;
    ecx = e.r32(esi + 0x6cu);
    s0 = ld(e.rf(ecx));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x50u)));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.wf(esi + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x28u)));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x34u)));
    e.wf(esi + 0x48u, st32(s0));
L_9c16c0:;
    s0 = ld(e.rf(esi + 0x44u));
    e.wf(esi + 0x60u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    e.wf(esi + 0x64u, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    e.wf(esi + 0x68u, st32(s0));
L_9c16d2:;
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9c16e5;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c16e5u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c16e5u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c16e5:;
    edx = e.r32(esi + 0x6cu);
    s0 = ld(e.rf(edx + 0x4u));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x100u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x88u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x34u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c1715;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    goto L_9c171b;
L_9c1715:;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
L_9c171b:;
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, x0.u[0]);
    if (!zf) goto L_9c1734;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1734u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1734u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1734:;
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xsub<PC>(s0, e.r64f(0xd1f3f8u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x34u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c175a;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    goto L_9c1760;
L_9c175a:;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
L_9c1760:;
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, x0.u[0]);
    if (!zf) goto L_9c1779;
    ecx = edi;
    { e.retslot(esp - 4, 0x9c1779u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c1779u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9c1779:;
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xadd<PC>(s0, e.r64f(0xd1f3f8u));
    e.swf(esp + 0x34u, st32(s0));
    { e.retslot(esp - 4, 0x9c178eu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9c178eu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x210u));
    eax = (u32)(eax + 0x210u);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c17b3;
    x1 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    goto L_9c17b9;
L_9c17b3:;
    x1 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
L_9c17b9:;
    s0 = ld(e.rf(esi + 0x34u));
    e.sw32(esp + 0x34u, x1.u[0]);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = ld(e.srf(esp + 0x34u));
    if ((cf||zf)) goto L_9c17e0;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    s0 = s2;
    goto L_9c17f1;
L_9c17e0:;
    { double T = s2; s2 = s0; s0 = T; }
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c17eb;
    x0 = x1;
    goto L_9c17f1;
L_9c17eb:;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
L_9c17f1:;
    e.w32(esi + 0x34u, x0.u[0]);
    s2 = ld(e.rf(esi + 0x48u));
    e.swf(esp + 0x34u, st32(s2));
    s2 = ld(e.srf(esp + 0x34u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c181e;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.w32(esi + 0x48u, x0.u[0]);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_9c181e:;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9c1834;
    x0 = x1;
    e.w32(esi + 0x48u, x0.u[0]);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_9c1834:;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x48u, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9a8b20 BSP_BotStateDogfightManeuver_Tick: 481 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9a8b20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = ld(e.rf(esi + 0x38u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.wf(esi + 0x38u, st32(s0));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8b51;
    { e.retslot(esp - 4, 0x9a8b48u); CallRet r = e.call(0x9a86f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8b48u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateDogfightManeuver_Expire
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    ecx = esi;
    { e.retslot(esp - 4, 0x9a8b51u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8b51u, 0); eax = r.eax; edx = r.edx; }   // 
L_9a8b51:;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8b67;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a8b67u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8b67u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a8b67:;
    ecx = e.r32(0xe188a8u);
    edi = (u32)(edi + 0xfcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a8b79u); CallRet r = e.call(0x71c4f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a8b79u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Game_PointOutsideMapBounds
    { u8 A = e.r8(esi + 0x3cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    if (!zf) goto L_9a8b9b;
    ecx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(esi + 0x34u));
    s1 = ld(e.rf(ecx + 0xd4u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9a8b9b;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a8d9a;
L_9a8b9b:;
    s0 = ld(e.rf(esi + 0x2cu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_9a8ce5;
    s1 = xsub<PC>(ld(e.rf(esi + 0x28u)), s1);
    s0 = xadd<PC>(s0, s1);
    e.wf(esi + 0x2cu, st32(s0));
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8bce;
L_9a8bc0:;
    { u8 A = e.r8(esi + 0x3cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a8bce;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a8d73;
L_9a8bce:;
    ebp = e.r32(esi + 0x4u);
    edi = e.r32(ebp + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8be4;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a8be4u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8be4u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a8be4:;
    edx = e.r32(ebp);
    edx = e.r32(edx);
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a8bf2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a8bf2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x100u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x20u, st32(s0));
    if (zf) goto L_9a8c73;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8c32;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a8c32u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8c32u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a8c32:;
    s0 = ld(e.rf(edi + 0x100u));
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = -s0;
    x0 = x1;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(edi + 0xfcu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(edi + 0x104u)));
    s0 = xmul<PC>(s0, e.r64f(0xd7a250u));
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x20u, x1.u[0]);
    e.swf(esp + 0x1cu, st32(s0));
L_9a8c73:;
    ecx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(ecx + 0xd8u));
    edx = e.r32(ecx + 0x14u);
    s1 = ld(e.rf(edx + 0x230u));
    s1 = xmul<PC>(s1, e.r64f(0xd7a2b0u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8d09;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8d09;
    { e.retslot(esp - 4, 0x9a8c9cu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8c9cu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ebp = eax;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8cb3;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a8cb3u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8cb3u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a8cb3:;
    s0 = ld(e.rf(ebp + 0x210u));
    s1 = ld(e.rf(edi + 0x100u));
    s1 = xadd<PC>(s1, e.r64f(0xce3938u));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = e.r64f(0xce3ca8u);
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8cef;
    x0 = X{{e.r32(0xce3ae8u), 0u, 0u, 0u}};
    goto L_9a8cf5;
L_9a8ce5:;
    s0 = xsub<PC>(s0, s1);
    e.wf(esi + 0x2cu, st32(s0));
    e.tick(); goto L_9a8bc0;
L_9a8cef:;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
L_9a8cf5:;
    e.w32(esi + 0x20u, x0.u[0]);
    x0 = X{{e.r32(0xce397cu), 0u, 0u, 0u}};
    e.w32(esi + 0x24u, x0.u[0]);
    goto L_9a8d1d;
L_9a8d09:;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(esi + 0x20u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0xd8u));
    e.wf(esi + 0x24u, st32(s0));
L_9a8d1d:;
    s0 = ld(e.rf(esi + 0x24u));
    s1 = ld(e.rf(esi + 0x20u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8d50;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x38u, st32(s0));
    goto L_9a8d52;
L_9a8d50:;
L_9a8d52:;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.w32(esi + 0x30u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.w32(esi + 0x20u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.w32(esi + 0x24u, x0.u[0]);
L_9a8d73:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w8(esi + 0x3cu, 0x1u);
    e.w32(esi + 0x34u, x0.u[0]);
    if (zf) goto L_9a8d8d;
    x0 = X{{e.r32(0xce6454u), 0u, 0u, 0u}};
    goto L_9a8d95;
L_9a8d8d:;
    x0 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
L_9a8d95:;
    e.w32(esi + 0x38u, x0.u[0]);
L_9a8d9a:;
    { u8 A = e.r8(esi + 0x3cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8dbf;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x18u);
    eax = e.r32(edx + 0x268u);
    { u32 A = eax; u32 R = A >> 2; eax = R; }
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a8dbf;
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xmul<PC>(s0, e.r64f(0xceff98u));
    e.wf(esi + 0x38u, st32(s0));
L_9a8dbf:;
    s0 = ld(e.rf(esi + 0x24u));
    s1 = ld(e.rf(esi + 0x20u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8df4;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
L_9a8df4:;
    ecx = e.r32(esi + 0x4u);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9a8e05u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a8e05u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a8e0eu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a8e0eu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8e29;
    x1 = x0;
    goto L_9a8e35;
L_9a8e29:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
L_9a8e35:;
    ebx = 0u;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, x1.u[0]);
    if (!zf) goto L_9a8e8a;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = e.r64f(0xd1f998u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8f00;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx + 0x18u);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.w32(eax + 0x2c0u, x0.u[0]);
    ecx = 0x2u;
    e.w32(eax + 0x2ccu, ecx);
    s0 = ld(e.rf(esi + 0x30u));
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x18u);
    e.wf(eax + 0x2bcu, st32(s0));
    e.w32(eax + 0x2d0u, ecx);
L_9a8e8a:;
    edi = 0x1u;
L_9a8e8f:;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = 0xfbu;
    if (!zf) goto L_9a911a;
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x100u, (u32)(e.r32(eax + 0x100u) & ebp));
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    s0 = ld(e.rf(edx + 0xc68u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x1cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a8eccu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a8eccu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    s1 = e.r64f(0xd1f6c0u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a90ec;
    e.w32(esi + 0x18u, 0x2u);
    x0 = X{{e.r32(esi + 0x1cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a90a6;
    e.sw32(esp + 0x38u, x0.u[0]);
    goto L_9a90b8;
L_9a8f00:;
    x2 = X{{e.r32(0xd1f990u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a8f42;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    edi = 0x1u;
    e.w32(esi + 0x18u, edi);
    if ((cf||zf)) goto L_9a8f30;
    x0 = X{{e.r32(0xceb4b4u), 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
    e.tick(); goto L_9a8e8f;
L_9a8f30:;
    x0 = X{{e.r32(0xd1f98cu), 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
    e.tick(); goto L_9a8e8f;
L_9a8f42:;
    eax = e.r32(esi + 0x4u);
    ebp = e.r32(eax + 0x4u);
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a8f58;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9a8f58u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8f58u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a8f58:;
    edi = e.r32(esi + 0x4u);
    s0 = ld(e.rf(ebp + 0x100u));
    ecx = e.r32(edi + 0x4u);
    s0 = xsub<PC>(s0, ld(e.rf(ecx + 0x9b4u)));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xd1f988u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd1f984u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce54a0u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xcfd710u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a8fa5u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a8fa5u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    ecx = e.r32(edi + 0x4u);
    e.swf(esp + 0x38u, st32(s0));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x38u);
    edi = e.r32(edi + 0x8u);
    { e.retslot(esp - 4, 0x9a8fb6u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a8fb6u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.sw64f(esp + 0x18u, s0);
    ecx = edi;
    { e.retslot(esp - 4, 0x9a8fc1u); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a8fc1u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    s0 = xdiv<PC>(e.sr64f(esp + 0x18u), s0);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce54a0u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xcf4848u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xd1f988u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 1.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a8ffcu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a8ffcu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9a901a;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
L_9a901a:;
    s0 = ld(e.srf(esp + 0x24u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    e.w32(esi + 0x18u, 0x1u);
    s0 = ld(e.rf(0xce3958u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd1f980u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce380cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3ae8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a9058u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a9058u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a9070u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a9070u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x38u, st32(s0));
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x10u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = ld(e.srf(esp + 0x38u));
    e.wf(esi + 0x1cu, st32(s0));
    edi = 0x1u;
    if ((cf||zf)) { e.tick(); goto L_9a8e8f; }
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x38u)));
    e.w32(esi + 0x1cu, x0.u[0]);
    e.tick(); goto L_9a8e8f;
L_9a90a6:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x38u, x1.u[0]);
L_9a90b8:;
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(s0, e.r64f(0xce3d78u));
    s1 = e.r64f(0xd7a280u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a90dd;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
    goto L_9a911a;
L_9a90dd:;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
    goto L_9a911a;
L_9a90ec:;
    eax = e.r32(esi + 0x4u);
    s0 = ld(e.rf(esi + 0x1cu));
    eax = e.r32(eax + 0x18u);
    e.wf(eax + 0x2c4u, st32(s0));
    e.w32(eax + 0x2ccu, edi);
    ecx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(esi + 0x30u));
    eax = e.r32(ecx + 0x18u);
    e.wf(eax + 0x2bcu, st32(s0));
    e.w32(eax + 0x2d0u, 0x2u);
L_9a911a:;
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a9270;
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x100u, (u32)(e.r32(eax + 0x100u) & ebp));
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x18u);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x29cu, x0.u[0]);
    e.w8(eax + 0x2a0u, 0x1u);
    e.w32(eax + 0x2d0u, ebx);
    x0 = X{{e.r32(esi + 0x1cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_9a91a5;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x4u);
    x0 = X{{e.r32(ecx + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    eax = e.r32(eax + 0x18u);
    e.w32(eax + 0x2ccu, edi);
    if ((cf||zf)) goto L_9a9183;
    x0 = X{{e.r32(0xce380cu), 0u, 0u, 0u}};
    goto L_9a918b;
L_9a9183:;
    x0 = X{{e.r32(0xd1f97cu), 0u, 0u, 0u}};
L_9a918b:;
    e.w32(eax + 0x2c4u, x0.u[0]);
    x0 = X{{e.r32(0xcec724u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x14u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    goto L_9a926b;
L_9a91a5:;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    x0 = X{{e.r32(edx + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a91c0;
    e.sw32(esp + 0x38u, x0.u[0]);
    goto L_9a91d2;
L_9a91c0:;
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x38u, x2.u[0]);
L_9a91d2:;
    s0 = ld(e.srf(esp + 0x38u));
    ecx = e.r32(ecx + 0x18u);
    s1 = e.r64f(0xce3830u);
    e.w32(ecx + 0x2ccu, edi);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a91f5;
    e.w32(ecx + 0x2c4u, x1.u[0]);
    goto L_9a9205;
L_9a91f5:;
    x0 = X{{e.r32(0xd7a264u), 0u, 0u, 0u}};
    e.w32(ecx + 0x2c4u, x0.u[0]);
L_9a9205:;
    x0 = X{{e.r32(0xd05aacu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x14u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a9270;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x4u);
    s0 = ld(e.rf(ecx + 0xc64u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x30u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a923au); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a923au, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x38u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x38u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a9252;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    goto L_9a9260;
L_9a9252:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x38u)));
L_9a9260:;
    x1 = X{{e.r32(0xcec724u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
L_9a926b:;
    if ((cf||zf)) goto L_9a9270;
    e.w32(esi + 0x18u, ebx);
L_9a9270:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x18u);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(eax + 0x278u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w8(eax + 0x27cu, 0x1u);
    e.w32(eax + 0x2a8u, x0.u[0]);
    x0 = X{{e.r32(0xce380cu), 0u, 0u, 0u}};
    e.w8(eax + 0x2acu, 0x1u);
    e.w32(eax + 0x2d8u, ebx);
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0xdcu, x0.u[0]);
    ecx = e.r32(esi + 0x4u);
    x0 = X{{e.r32(0xd7a2f0u), 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(ecx + 0xe0u, x0.u[0]);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9b0fe0 BSP_BotStateLandStandby_Tick: 174 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9b0fe0(E& e, u32 ecx, u32 edx, u32 esp) {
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
    e.wf(eax + 0x2b4u, st32(s0));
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b1233u); CallRet r = e.call(0x9a1a20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9b1233u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotTask_CommandedHeading
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b123eu); CallRet r = e.call(0x9fabe0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b123eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Bot_SetDirectionFromHeadingPitch
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9b1ed0 BSP_BotStateLandFinal_Tick: 161 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9b1ed0(E& e, u32 ecx, u32 edx, u32 esp) {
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
    e.wf(ebp + 0x2b4u, st32(s0));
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
}

// 0x9a5f50 BSP_BotApproachDepthCharge_Update: 403 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9a5f50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a62ee;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a62ee;
    { u8 A = e.r8(eax + 0x3adu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a5f8a;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x34u, x0.u[0]);
    { e.retslot(esp - 4, 0x9a5f81u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a5f81u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x49cu));
    e.wf(esi + 0x38u, st32(s0));
L_9a5f8a:;
    ecx = e.r32(esi + 0xcu);
    s0 = ld(e.rf(ecx + 0x394u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a5fb4;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    goto L_9a5fba;
L_9a5fb4:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
L_9a5fba:;
    e.w32(esi + 0x3cu, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x394u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.srf(esp + 0x4u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a5fe6;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    goto L_9a5fec;
L_9a5fe6:;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
L_9a5fec:;
    ecx = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x38u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a5ffcu); CallRet r = e.call(0x7b94f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a5ffcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeaponController_HasDepthChargeOrdnance
    e.w8(esi + 0x74u, (u8)eax);
    eax = e.r32(esi + 0x94u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a62d7;
    ecx = e.r32(esi + 0xcu);
    edx = e.r32(ecx + 0x54u);
    edx = edx * 0x34u;
    { u8 A = e.r8(edx + eax + 0x1f8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = edx + eax + 0x1e8u;
    if (zf) goto L_9a602c;
    eax = e.r32(eax + 0x8u);
    goto L_9a602f;
L_9a602c:;
    eax = e.r32(eax + 0x4u);
L_9a602f:;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_9a6299;
    s0 = ld(e.srf(esp + 0x38u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x7cu;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a6048u); CallRet r = e.call(0x9fada0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a6048u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_Update
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x70u, x0.u[0]);
L_9a6050:;
    edi = e.r32(esi + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a6063;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a6063u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a6063u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a6063:;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a6070u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a6070u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    ecx = esp + 0x1cu;
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0x9a60a2u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a60a2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    ecx = esp + 0x1cu;
    e.wf(esi + 0x48u, st32(s0));
    { e.retslot(esp - 4, 0x9a60aeu); CallRet r = e.call(0x414eb0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a60aeu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Geometry_HeadingAngle
    e.wf(esi + 0x4cu, st32(s0));
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x50u);
    { e.retslot(esp - 4, 0x9a60bbu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a60bbu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a60cdu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a60cdu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    { u8 A = e.r8(esi + 0x75u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.wf(esi + 0x50u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s1 = ld(e.rf(esi + 0x44u));
    s1 = xadd<PC>(s1, e.r64f(0xd7a220u));
    if (zf) goto L_9a62f5;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9a62ff;
    ecx = e.r32(esi + 0xcu);
    { e.retslot(esp - 4, 0x9a60f8u); CallRet r = e.call(0x7b58d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a60f8u, 0); edx = r.edx; eax = r.eax; }   // BSP_PilotControl_AltLoadoutActive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a62ff;
L_9a6100:;
    eax = 0u;
L_9a6102:;
    { u8 A = e.r8(esi + 0x74u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.w8(esi + 0x75u, (u8)eax);
    if (zf) goto L_9a63f2;
    ecx = esi;
    { e.retslot(esp - 4, 0x9a6116u); CallRet r = e.call(0x9a3300u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a6116u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotApproachDepthCharge_UpdateFallLead
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x38u);
    { e.retslot(esp - 4, 0x9a6120u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a6120u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x1cu, st32(s0));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x48u));
    edx = esp + 0x1cu;
    e.sw64f(esp + 0x8u, s0);
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x9a6146u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a6146u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    s0 = xdiv<PC>(e.sr64f(esp + 0x8u), s0);
    x0 = X{{e.r32(0xce3930u), 0u, 0u, 0u}};
    edx = esp + 0x1cu;
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, x0.u[0]);
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x9a6169u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a6169u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x6cu)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x7cu;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a6180u); CallRet r = e.call(0x7b5350u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a6180u, 1); edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_SetProjTimeClamped
    ecx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(esi + 0x64u));
    eax = e.r32(ecx);
    e.swf(esp + 0x1cu, st32(s0));
    eax = e.r32(eax + 0x34u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a6196u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a6196u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    s1 = ld(e.srf(esp + 0x1cu));
    edi = e.r32(esi + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x30u, st32(s0));
    if (!zf) goto L_9a61c9;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a61c9u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a61c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a61c9:;
    s0 = ld(e.srf(esp + 0x28u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xfcu)));
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.wf(esi + 0xf0u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.wf(esi + 0xf4u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.wf(esi + 0xf8u, st32(s0));
    edx = e.r32(esi);
    edx = e.r32(edx);
    e.w32(esi + 0xf4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a6229u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a6229u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0xf0u)));
    ecx = esp + 0x10u;
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0xf8u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0x9a625bu); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a625bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    edi = e.r32(esi + 0x4u);
    e.swf(esp + 0x1cu, st32(s0));
    ecx = esp + 0x10u;
    { e.retslot(esp - 4, 0x9a626bu); CallRet r = e.call(0x414eb0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a626bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Geometry_HeadingAngle
    eax = e.r32(edi);
    edx = e.r32(eax + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9a6278u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a6278u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a6281u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a6281u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a6309;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    goto L_9a6317;
L_9a6299:;
    x0 = X{{e.r32(0xced724u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x48u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9a6050; }
    s0 = ld(e.rf(esi + 0x70u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.wf(esi + 0x70u, st32(s0));
    { e.retslot(esp - 4, 0x9a62bau); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a62bau, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x4bcu));
    s1 = ld(e.rf(esi + 0x70u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9a6050; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x7cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a62d7u); CallRet r = e.call(0x9fb5e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a62d7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_SetTarget
L_9a62d7:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w8(esi + 0x75u, 0x0u);
    e.w32(esi + 0x68u, x0.u[0]);
L_9a62e3:;
    s0 = ld(e.rf(esi + 0x54u));
    edi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.wf(esi + 0x54u, st32(s0));
L_9a62ee:;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a62f5:;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9a6100; }
L_9a62ff:;
    eax = 0x1u;
    e.tick(); goto L_9a6102;
L_9a6309:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x8u)));
L_9a6317:;
    s0 = ld(e.srf(esp + 0x1cu));
    e.sw32(esp + 0x10u, x0.u[0]);
    e.w32(esi + 0x68u, x0.u[0]);
    e.sw64f(esp + 0x28u, s0);
    x0 = X{{e.r32(0xceb4b0u), 0u, 0u, 0u}};
    edi = esi + 0x58u;
    edx = edi;
    ecx = esp + 0x8u;
    e.sw32(esp + 0x8u, x0.u[0]);
    { e.retslot(esp - 4, 0x9a6346u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a6346u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    s1 = e.sr64f(esp + 0x28u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a6370;
    s0 = ld(e.rf(esi + 0x48u));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.wf(esi + 0x60u, st32(s0));
    edi = e.sr32(esp); esp += 4;
    s0 = ld(e.rf(esi + 0x54u));
    e.w32(esi + 0x5cu, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.wf(esi + 0x54u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a6370:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x8u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(esi + 0x60u, st32(s0));
    s1 = ld(e.rf(edi));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9a63d6;
    s1 = e.r64f(0xd7a210u);
    edi = e.sr32(esp); esp += 4;
    s1 = xsub<PC>(s0, s1);
    e.wf(esi + 0x60u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    s0 = xmul<PC>(s0, e.r64f(0xd7a3a0u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x5cu)));
    e.wf(esi + 0x5cu, st32(s0));
    s0 = ld(e.rf(esi + 0x54u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.wf(esi + 0x54u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a63d6:;
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x54u));
    edi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.w32(esi + 0x5cu, x0.u[0]);
    e.wf(esi + 0x54u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a63f2:;
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x7cu;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a6400u); CallRet r = e.call(0x7b5350u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a6400u, 1); edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_SetProjTimeClamped
    edi = e.r32(esi + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a6413;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a6413u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a6413u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a6413:;
    s0 = ld(e.rf(edi + 0xfcu));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.wf(esi + 0xf0u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    e.wf(esi + 0xf4u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    e.wf(esi + 0xf8u, st32(s0));
    edi = e.r32(esi + 0xcu);
    ecx = edi;
    e.w32(esi + 0x58u, x0.u[0]);
    e.w32(esi + 0x68u, x0.u[0]);
    { e.retslot(esp - 4, 0x9a644eu); CallRet r = e.call(0x7b58d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a644eu, 0); edx = r.edx; eax = r.eax; }   // BSP_PilotControl_AltLoadoutActive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_9a62e3; }
    ecx = e.r32(edi + 0x3d0u);
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a64b7;
    { e.retslot(esp - 4, 0x9a6466u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a6466u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x10u, st32(s0));
    ecx = esp + 0x28u;
    s0 = ld(e.rf(eax + 0x8u));
    eax = e.r32(esi);
    edx = e.r32(eax);
    e.swf(esp + 0x14u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a6480u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a6480u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x1cu, st32(s0));
    ecx = esp + 0x8u;
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0xcu, st32(s0));
    { e.retslot(esp - 4, 0x9a64aeu); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a64aeu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    s1 = ld(e.rf(esi + 0x44u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a64dd;
L_9a64b7:;
    s0 = ld(e.rf(esi + 0x48u));
    s1 = ld(e.rf(esi + 0x44u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a64dd;
    s0 = ld(e.rf(esi + 0x54u));
    eax = 0x1u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    edi = e.sr32(esp); esp += 4;
    e.w8(esi + 0x75u, (u8)eax);
    e.wf(esi + 0x54u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a64dd:;
    s0 = ld(e.rf(esi + 0x54u));
    eax = 0u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    edi = e.sr32(esp); esp += 4;
    e.w8(esi + 0x75u, (u8)eax);
    e.wf(esi + 0x54u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x900d40 BSP_RobotConfig_ResolveAliasDepthChargeBot: 7 lenh exe, ret 0x0
template <int PC, class E> CallRet l_900d40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = 0xd17db0u;
    { e.retslot(esp - 4, 0x900d4du); CallRet r = e.call(0x900af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x900d4du, 0); eax = r.eax; edx = r.edx; }   // find_robot_config_00900af0
    e.w32(esi, eax);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9ade00 BSP_BotApproachDropKamikaze_Update: 165 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9ade00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.srf(esp + 0x4u));
    esp = (u32)(esp - 0x20u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x30u;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ade16u); CallRet r = e.call(0x9fada0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ade16u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_Update
    eax = e.r32(esi + 0xcu);
    s0 = ld(e.rf(eax + 0x398u));
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.wf(esi + 0xa8u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ade2fu); CallRet r = e.call(0x7b93e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ade2fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeaponController_HasDropKamikazeOrdnance
    { u32 A = e.r32(esi + 0x48u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w8(esi + 0xc1u, (u8)eax);
    if (zf) goto L_9ae051;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ade53;
    ecx = edi;
    { e.retslot(esp - 4, 0x9ade53u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ade53u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9ade53:;
    edx = e.r32(esi);
    edx = e.r32(edx);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ade60u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ade60u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9adeb0;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x2cu, st32(s0));
    goto L_9adebb;
L_9adeb0:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
L_9adebb:;
    s0 = ld(e.srf(esp + 0x24u));
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x1cu));
    e.w32(esi + 0xb4u, x0.u[0]);
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9adefe;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x8u, st32(s0));
    goto L_9adf00;
L_9adefe:;
L_9adf00:;
    { u8 A = e.r8(esi + 0xc0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.w32(esi + 0xb8u, x0.u[0]);
    if (zf) goto L_9ae023;
    eax = e.r32(esi + 0xcu);
    { u8 A = e.r8(eax + 0x369u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9adf34;
    { u8 A = e.r8(0xe17bf2u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ae037;
L_9adf34:;
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.rf(esi + 0xacu));
    s1 = xadd<PC>(s1, e.r64f(0xd7a220u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9ae037;
L_9adf4e:;
    eax = 0u;
L_9adf50:;
    { u8 A = e.r8(esi + 0xc1u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.w8(esi + 0xc0u, (u8)eax);
    if (!zf) goto L_9ae049;
    ecx = e.r32(esi + 0xcu);
    { u8 A = e.r8(ecx + 0x369u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9adf7c;
    { u8 A = e.r8(0xe17bf2u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ae049;
L_9adf7c:;
    edi = e.r32(ecx + 0x3d0u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    if (zf) goto L_9ae043;
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9adf9d;
    ecx = edi;
    { e.retslot(esp - 4, 0x9adf9du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9adf9du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9adf9d:;
    s0 = ld(e.rf(edi + 0xfcu));
    edx = e.r32(esi);
    edx = e.r32(edx);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x18u, st32(s0));
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9adfbeu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9adfbeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = ld(e.rf(esi + 0xb0u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9ae041;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.w8(esi + 0xc0u, (u8)(e.r8(esi + 0xc0u) & (u8)eax));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9ae023:;
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.rf(esi + 0xacu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9adf4e; }
L_9ae037:;
    eax = 0x1u;
    e.tick(); goto L_9adf50;
L_9ae041:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_9ae043:;
    e.w8(esi + 0xc0u, (u8)(e.r8(esi + 0xc0u) & (u8)eax));
L_9ae049:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9ae051:;
    e.w8(esi + 0xc0u, 0x0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9aefc0 BSP_BotStateKamikazeGoTowards_ReadyForAim: 47 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9aefc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u8 A = e.r8(edi + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9af025;
    s0 = ld(e.rf(edi + 0x18u));
    ecx = e.r32(edi + 0x4u);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.rf(ecx + 0x48u));
    s1 = xadd<PC>(s1, e.r64f(0xcf0dd8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9af023;
    s1 = ld(e.rf(ecx + 0x3cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9af01d;
    esi = e.r32(ecx + 0x4u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x17u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9aeffdu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9aeffdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9af025;
    { u8 A = e.r8(esi + 0xc24u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9af025;
    s0 = ld(e.rf(edi + 0x20u));
    eax = e.r32(edi + 0x4u);
    s1 = ld(e.rf(eax + 0x40u));
    s1 = -s1;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9af025;
L_9af01d:;
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_9af023:;
L_9af025:;
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x410fe0 BSP_BotStatePairs_Fill: 17 lenh exe, ret 0x10
template <int PC, class E> CallRet l_410fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_411009;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
L_410ff0:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_410ffe;
    esi = e.r32(eax);
    e.w32(ecx, esi);
    esi = e.r32(eax + 0x4u);
    e.w32(ecx + 0x4u, esi);
L_410ffe:;
    edx = (u32)(edx - 0x1u);
    ecx = (u32)(ecx + 0x8u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if (!(cf||zf)) { e.tick(); goto L_410ff0; }
    esi = e.sr32(esp); esp += 4;
L_411009:;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x9a3fe0 BSP_BotStateDepthChargeAim_Enter: 12 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9a3fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.w8(esi + 0x18u, (u8)eax);
    e.w32(esi + 0x1cu, x0.u[0]);
    e.w8(esi + 0x19u, (u8)eax);
    { e.retslot(esp - 4, 0x9a3ffbu); CallRet r = e.call(0x9a31a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a3ffbu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotApproachDepthCharge_PickAimOffset
    ecx = e.r32(esi + 0x4u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(0x9a3290u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_BotApproachDepthCharge_UpdateStickHalfLength
}

// 0x9bee30 BSP_BotStateFollow_CommandStep: 997 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9bee30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x5cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x4u;
    e.w8(ecx + 0x2e5u, 0x1u);
    { u8 A = e.r8(esi + 0x85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9bf9ea;
    edx = e.r32(edi);
    ebx = e.r32(edx + 0x4u);
    { u8 A = e.r8(ebx + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bee83;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bee6bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bee6bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = ebx + 0xccu;
    ecx = ebx + 0x110u;
    e.w8(ebx + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x9bee83u); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bee83u, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_9bee83:;
    ebx = (u32)(ebx + 0x110u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bee97u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bee97u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    ecx = e.r32(edi);
    ebx = e.r32(ecx + 0x4u);
    { u8 A = e.r8(ebx + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9beec4;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9beeacu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9beeacu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = ebx + 0xccu;
    ecx = ebx + 0x110u;
    e.w8(ebx + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x9beec4u); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9beec4u, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_9beec4:;
    ebp = e.r32(esi + 0x2cu);
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9beed7;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9beed7u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9beed7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9beed7:;
    eax = ebp + 0xccu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + 0x110u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = eax + 0x20u;
    ecx = esp + 0x68u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9beef2u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9beef2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    ebp = e.r32(esi + 0x2cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(edi);
    ebx = e.r32(edx + 0x4u);
    if (zf) goto L_9bf0eb;
    eax = (u32)e.r16(0xf876b8u);
    { u8 A = e.r8(ebp + eax * 8 + 0x9c2u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9bf0eb;
    s0 = ld(e.srf(esp + 0x58u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = ld(e.srf(esp + 0x5cu));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.rf(0xd049fcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf0eb;
    s0 = ld(e.rf(ebx + 0xc64u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(ebp + 0xc64u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bef76u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9bef76u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bef8e;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    goto L_9bef9c;
L_9bef8e:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x14u)));
L_9bef9c:;
    s0 = ld(e.rf(ebx + 0xc68u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x30u, st32(s0));
    e.sw32(esp + 0x3cu, x0.u[0]);
    s0 = ld(e.rf(ebp + 0xc68u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9befcdu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9befcdu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9befe5;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    goto L_9beff3;
L_9befe5:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x14u)));
L_9beff3:;
    edx = e.r32(ebx);
    eax = e.r32(edx + 0x50u);
    ecx = ebx;
    e.sw32(esp + 0x28u, x0.u[0]);
    { e.retslot(esp - 4, 0x9bf002u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf002u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9bf010u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf010u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf019u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9bf019u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf031;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    goto L_9bf03f;
L_9bf031:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x14u)));
L_9bf03f:;
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x38u);
    ecx = ebp;
    e.sw32(esp + 0x1cu, x0.u[0]);
    { e.retslot(esp - 4, 0x9bf04fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf04fu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.sw64f(esp + 0x3cu, s0);
    edx = e.r32(ebx);
    eax = e.r32(edx + 0x38u);
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bf05cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf05cu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    s0 = xsub<PC>(e.sr64f(esp + 0x3cu), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf078;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    goto L_9bf086;
L_9bf078:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x14u)));
L_9bf086:;
    x1 = X{{e.r32(0xcedf5cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(e.sr32(esp + 0x34u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf0eb;
    x2 = X{{e.r32(0xd20a18u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(e.sr32(esp + 0x28u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf0eb;
    { float A = fbits(x1.u[0]), B = fbits(e.sr32(esp + 0x1cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf0eb;
    x1 = X{{e.r32(0xce380cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf0eb;
    e.w8(ebx + 0x520u, 0x1u);
    ecx = e.r32(edi);
    edx = e.r32(ecx + 0x18u);
    e.w32(edx + 0x270u, ebp);
    eax = e.r32(ebp);
    edx = e.r32(eax + 0x34u);
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bf0d9u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9bf0d9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bf0e1u); CallRet r = e.call(0x9be050u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9bf0e1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PlaneUnit_CopyLeaderVelocity_Provisional
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9bf0eb:;
    eax = e.r32(edi);
    ecx = e.r32(eax + 0x18u);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(ecx + 0x270u, 0x0u);
    { u8 A = e.r8(esi + 0x84u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    if (zf) goto L_9bf29c;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9bf29c;
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bf12e;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9bf12eu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bf12eu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bf12e:;
    eax = ebp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf142u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bf142u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    ecx = ebx;
    e.sw32(esp + 0x50u, x0.u[0]);
    { e.retslot(esp - 4, 0x9bf16du); CallRet r = e.call(0x414e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bf16du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetDerivedAffineInverse
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf17cu); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bf17cu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x50u, x0.u[0]);
    if ((cf||zf)) goto L_9bf29c;
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x44u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x48u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x40u)), s0);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x48u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf1db;
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    goto L_9bf1e9;
L_9bf1db:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x48u)));
L_9bf1e9:;
    x1 = X{{e.r32(0xce7818u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf295;
    ecx = esp + 0x4cu;
    { e.retslot(esp - 4, 0x9bf203u); CallRet r = e.call(0x42be90u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf203u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_AbsFloatByRef_Provisional
    s1 = ld(e.rf(0xce7818u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf295;
    s0 = ld(e.srf(esp + 0x4cu));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, e.r64f(0xce3d88u));
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x20u, st32(s0));
    edx = esp + 0x2cu;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x2cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bf24fu); CallRet r = e.call(0x415620u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9bf24fu, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_Math_ClampFloatByRef
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    x0 = X{{e.r32(0xce3814u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, e.r64f(0xce7630u));
    edx = esp + 0x34u;
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xd05ea4u), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x1cu, st32(s0));
    edx = esp + 0x2cu;
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x2cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bf28fu); CallRet r = e.call(0x415620u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9bf28fu, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_Math_ClampFloatByRef
    e.swf(esp + 0x28u, st32(s0));
    goto L_9bf29c;
L_9bf295:;
    e.w8(esi + 0x84u, 0x0u);
L_9bf29c:;
    eax = e.r32(esi + 0x2cu);
    edx = e.r32(ebx);
    eax = (u32)(eax + 0xab0u);
    e.sw32(esp + 0x14u, eax);
    eax = e.r32(edi);
    eax = e.r32(eax + 0x4u);
    eax = (u32)(eax + 0xab0u);
    e.sw32(esp + 0x10u, eax);
    eax = e.r32(edx + 0x50u);
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bf2bfu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf2bfu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9bf2cdu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf2cdu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf2d6u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9bf2d6u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x38u, st32(s0));
    esp = (u32)(esp - 0x8u);
    s0 = ld(e.rf(ebx + 0xc70u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(ebp + 0xc70u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf305u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9bf305u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    x0 = X{{e.r32(ebp + 0xc68u), 0u, 0u, 0u}};
    e.swf(esp + 0x3cu, st32(s0));
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf322;
    e.sw32(esp + 0x34u, x0.u[0]);
    goto L_9bf334;
L_9bf322:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x34u, x1.u[0]);
L_9bf334:;
    s0 = ld(e.srf(esp + 0x34u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce54a0u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce74f8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9bf363u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9bf363u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    ecx = e.sr32(esp + 0x14u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    edx = e.sr32(esp + 0x10u);
    eax = e.r32(esi + 0x6cu);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp + 0x50u, s0);
    s1 = ld(e.rf(ecx + 0xa8u));
    s1 = xsub<PC>(s1, ld(e.rf(edx + 0xa8u)));
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xmul<PC>(s1, ld(e.rf(eax + 0x70u)));
    s2 = ld(e.rf(eax + 0x6cu));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s1 = ld(e.rf(eax + 0x74u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x5cu)));
    s2 = ld(e.rf(eax + 0x78u));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x68u)));
    s1 = xadd<PC>(s1, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(ebx + 0xc64u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(ebp + 0xc64u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf3f1u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9bf3f1u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    s1 = ld(e.srf(esp + 0x18u));
    ecx = e.sr32(esp + 0x14u);
    s2 = s1;
    edx = e.sr32(esp + 0x10u);
    s0 = xmul<PC>(s0, s2);
    eax = e.r32(esi + 0x6cu);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(ecx + 0xa4u));
    s1 = xmul<PC>(s1, s0);
    s1 = xsub<PC>(s1, ld(e.rf(edx + 0xa4u)));
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xmul<PC>(s1, ld(e.rf(eax + 0x80u)));
    s2 = ld(e.rf(eax + 0x7cu));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x28u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = ld(e.rf(eax + 0x84u));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x58u)));
    s3 = ld(e.rf(eax + 0x88u));
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x64u)));
    s2 = xadd<PC>(s2, s3);
    { double T = s2; s2 = s0; s0 = T; }
    s2 = xmul<PC>(s2, e.r64f(0xceff98u));
    s2 = xadd<PC>(s2, e.r64f(0xce65d0u));
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.srf(esp + 0x38u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    esp = (u32)(esp - 0x8u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(ebx + 0xc68u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(ebp + 0xc68u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf4a2u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9bf4a2u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    ecx = e.sr32(esp + 0x14u);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(ecx + 0xa0u));
    edx = e.sr32(esp + 0x10u);
    s0 = xsub<PC>(s0, ld(e.rf(edx + 0xa0u)));
    eax = e.r32(esi + 0x6cu);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x90u)));
    s1 = ld(e.rf(eax + 0x8cu));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1cu)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x3cu)));
    s1 = xmul<PC>(s1, ld(e.rf(eax + 0x98u)));
    s2 = ld(e.rf(eax + 0x94u));
    eax = e.r32(esi + 0x2cu);
    s2 = xmul<PC>(s2, e.sr64f(esp + 0x48u));
    x1 = X{{e.r32(eax + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = xadd<PC>(s1, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x3cu, st32(s0));
    if ((cf||zf)) goto L_9bf518;
    x0 = x1;
    goto L_9bf524;
L_9bf518:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x1.u[0]));
L_9bf524:;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce3800u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x10u, x0.u[0]);
    if ((cf||zf)) goto L_9bf6e9;
    ecx = e.r32(edi);
    eax = e.r32(ecx + 0x4u);
    { u8 A = e.r8(eax + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if (!zf) goto L_9bf56c;
    ecx = eax;
    { e.retslot(esp - 4, 0x9bf550u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bf550u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    eax = e.sr32(esp + 0x18u);
    edx = eax + 0xccu;
    ecx = eax + 0x110u;
    e.w8(eax + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x9bf56cu); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bf56cu, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_9bf56c:;
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x110u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf584u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bf584u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce5444u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x50u, x0.u[0]);
    if (!(cf||zf)) goto L_9bf5bb;
    e.sw32(esp + 0x50u, x1.u[0]);
L_9bf5bb:;
    edx = esp + 0x48u;
    ecx = esp + 0x60u;
    { e.retslot(esp - 4, 0x9bf5c8u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bf5c8u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.sw32(esp + 0x4cu, x0.u[0]);
    s1 = e.r64f(0xce3db0u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = ld(e.rf(0xd7a260u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_9bf613;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_9bf634;
L_9bf613:;
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf62e;
    e.sw32(esp + 0x18u, x0.u[0]);
    goto L_9bf634;
L_9bf62e:;
    e.sw32(esp + 0x18u, x1.u[0]);
L_9bf634:;
    s2 = ld(e.srf(esp + 0x4cu));
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf65c;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    goto L_9bf675;
L_9bf65c:;
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf66f;
    e.sw32(esp + 0x1cu, x0.u[0]);
    goto L_9bf675;
L_9bf66f:;
    e.sw32(esp + 0x1cu, x1.u[0]);
L_9bf675:;
    s0 = ld(e.srf(esp + 0x10u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce74f8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9bf6a8u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9bf6a8u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x34u, st32(s0));
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce74f8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9bf6dfu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9bf6dfu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s0));
L_9bf6e9:;
    ecx = e.r32(edi);
    eax = e.r32(ecx + 0x18u);
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(eax + 0x29cu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    e.w8(eax + 0x2a0u, 0x1u);
    ecx = 0u;
    e.w32(eax + 0x2d0u, ecx);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x18u);
    e.w32(eax + 0x284u, x1.u[0]);
    x1 = X{{e.r32(0xcee07cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.w8(eax + 0x288u, 0x1u);
    e.w32(eax + 0x2d4u, ecx);
    if ((cf||zf)) goto L_9bf75a;
    eax = e.r32(edi);
    eax = e.r32(eax + 0x18u);
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.w32(eax + 0x290u, x0.u[0]);
    e.w8(eax + 0x294u, 0x1u);
    e.w32(eax + 0x2ccu, ecx);
    goto L_9bf793;
L_9bf75a:;
    ecx = e.r32(esi + 0x2cu);
    s0 = ld(e.rf(ecx + 0xc68u));
    edx = e.sr32(esp + 0x14u);
    s0 = xsub<PC>(s0, ld(e.rf(edx + 0xa0u)));
    ecx = esp + 0x34u;
    e.swf(esp + 0x34u, st32(s0));
    { e.retslot(esp - 4, 0x9bf77au); CallRet r = e.call(0x605070u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bf77au, 0); eax = r.eax; edx = r.edx; }   // BSP_Math_WrapAngleInPlace_Provisional
    eax = e.r32(edi);
    s0 = ld(e.srf(esp + 0x34u));
    eax = e.r32(eax + 0x18u);
    e.wf(eax + 0x2c4u, st32(s0));
    e.w32(eax + 0x2ccu, 0x1u);
L_9bf793:;
    edx = e.r32(ebp);
    eax = e.r32(edx + 0x38u);
    ecx = ebp;
    { e.retslot(esp - 4, 0x9bf79du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf79du, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.sw64f(esp + 0x48u, s0);
    edx = e.r32(ebx);
    eax = e.r32(edx + 0x38u);
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bf7aau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf7aau, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    s0 = xsub<PC>(e.sr64f(esp + 0x48u), s0);
    x3 = X{{e.r32(0xcfbc84u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce6848u), 0u, 0u, 0u}};
    x2 = X{{e.r32(0xce3850u), 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(0xce38b8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = e.r64f(0xce3dc0u);
    if ((cf||zf)) goto L_9bf836;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf836;
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf7fc;
    s2 = s1;
    s2 = xsub<PC>(s2, s0);
    s2 = xmul<PC>(s2, e.r64f(0xceff98u));
    s0 = xsub<PC>(s0, s2);
    goto L_9bf82a;
L_9bf7fc:;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf80f;
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xce65d0u));
    goto L_9bf82c;
L_9bf80f:;
    { float A = fbits(x0.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf81e;
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xce65d0u));
    goto L_9bf82c;
L_9bf81e:;
    s2 = s0;
    s2 = xadd<PC>(s2, s1);
    s2 = xmul<PC>(s2, e.r64f(0xceff98u));
    s0 = xadd<PC>(s0, s2);
L_9bf82a:;
    { double T = s1; s1 = s0; s0 = T; }
L_9bf82c:;
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    { double T = s1; s1 = s0; s0 = T; }
L_9bf836:;
    x0 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    x4 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    { float A = fbits(x4.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x10u, x0.u[0]);
    if ((cf||zf)) goto L_9bf8b9;
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf8b9;
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf86f;
    s2 = ld(e.srf(esp + 0x5cu));
    s1 = xsub<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    s2 = xmul<PC>(s2, e.r64f(0xceff98u));
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    goto L_9bf8bb;
L_9bf86f:;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf88a;
    s1 = ld(e.srf(esp + 0x5cu));
    s1 = xmul<PC>(s1, e.r64f(0xce65d0u));
    e.swf(esp + 0x10u, st32(s1));
    goto L_9bf8bb;
L_9bf88a:;
    { float A = fbits(x0.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf8a1;
    s1 = ld(e.srf(esp + 0x5cu));
    s1 = xmul<PC>(s1, e.r64f(0xce65d0u));
    e.swf(esp + 0x10u, st32(s1));
    goto L_9bf8bb;
L_9bf8a1:;
    s2 = ld(e.srf(esp + 0x5cu));
    s3 = s2;
    s1 = xadd<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s2 = xmul<PC>(s2, e.r64f(0xceff98u));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    goto L_9bf8bb;
L_9bf8b9:;
L_9bf8bb:;
    eax = e.r32(esi + 0x6cu);
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0xa0u)));
    e.wf(esi + 0x90u, st32(s0));
    s0 = ld(e.rf(eax + 0x9cu));
    eax = e.r32(edi);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.wf(esi + 0x94u, st32(s0));
    ecx = e.r32(eax + 0x4u);
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x90u)));
    edx = e.r32(ecx);
    esi = e.r32(eax + 0x8u);
    eax = e.r32(edx + 0x38u);
    e.swf(esp + 0x34u, st32(s0));
    { e.retslot(esp - 4, 0x9bf8fbu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bf8fbu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bf912u); CallRet r = e.call(0x7c47f0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9bf912u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    s0 = xadd<PC>(s0, e.r64f(0xd20a10u));
    esp = (u32)(esp - 0x8u);
    ecx = esi;
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 1.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9bf933u); CallRet r = e.call(0x7c47f0u, ecx, A, 4, RET_ST0, edx); e.popchk(0x9bf933u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    s0 = xsub<PC>(s0, e.r64f(0xd20a08u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9bf94au); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9bf94au, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf964;
    x2 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    goto L_9bf96a;
L_9bf964:;
    x2 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_9bf96a:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    ecx = e.r32(edi);
    x1 = X{{0u, 0u, 0u, 0u}};
    eax = e.r32(ecx + 0x18u);
    x3 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x2.u[0]));
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf990;
    x0 = x1;
    goto L_9bf998;
L_9bf990:;
    { float A = fbits(x0.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf998;
    x0 = x3;
L_9bf998:;
    { float A = fbits(x1.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9bf9aa;
    { float A = fbits(x2.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bf9a7;
    x1 = x3;
    goto L_9bf9aa;
L_9bf9a7:;
    x1 = x2;
L_9bf9aa:;
    e.w32(eax + 0x278u, x1.u[0]);
    e.w8(eax + 0x27cu, 0x1u);
    e.w32(eax + 0x2a8u, x0.u[0]);
    e.w8(eax + 0x2acu, 0x1u);
    e.w32(eax + 0x2d8u, 0x0u);
    { e.retslot(esp - 4, 0x9bf9d7u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bf9d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x66cu));
    edx = e.r32(edi);
    ecx = e.r32(edx + 0x1cu);
    e.wf(ecx + 0x40u, st32(s0));
    goto L_9bfd39;
L_9bf9ea:;
    ebp = esi + 0x44u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bf9f5u); CallRet r = e.call(0x9f9e40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9bf9f5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PilotBot_CommandHeadingToPoint
    edx = e.r32(esi + 0x6cu);
    eax = e.r32(edi);
    s0 = ld(e.rf(edx + 0x38u));
    ecx = e.r32(eax + 0x18u);
    e.wf(ecx + 0x2e8u, st32(s0));
    edx = e.r32(edi);
    ebx = e.r32(edx + 0x4u);
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bfa1b;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bfa1bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfa1bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bfa1b:;
    s0 = ld(e.rf(ebp));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0xfcu)));
    ecx = esp + 0x54u;
    e.sw32(esp + 0x58u, x0.u[0]);
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.rf(ebp + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x104u)));
    e.swf(esp + 0x5cu, st32(s0));
    { e.retslot(esp - 4, 0x9bfa47u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bfa47u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    eax = e.r32(edi);
    e.swf(esp + 0x3cu, st32(s0));
    ebx = e.r32(eax + 0x4u);
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bfa60;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bfa60u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfa60u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bfa60:;
    s0 = ld(e.rf(esi + 0x30u));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x48u, st32(s0));
    ecx = esp + 0x54u;
    s0 = ld(e.rf(esi + 0x38u));
    e.sw32(esp + 0x58u, x0.u[0]);
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0xfcu)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x104u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x5cu, st32(s0));
    { e.retslot(esp - 4, 0x9bfaacu); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bfaacu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x3cu)));
    x0 = X{{e.r32(esi + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.swf(esp + 0x34u, st32(s0));
    s0 = 1.0;
    s1 = ld(e.srf(esp + 0x34u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bfadb;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_9bfae1;
L_9bfadb:;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
L_9bfae1:;
    s0 = ld(e.rf(esi + 0x48u));
    ecx = e.r32(edi);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x64u)));
    ebx = e.r32(ecx + 0x4u);
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x38u, st32(s0));
    if (!zf) goto L_9bfb0f;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bfb0fu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfb0fu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bfb0f:;
    s0 = ld(e.rf(esi + 0x30u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0xfcu)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x104u)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = ld(e.srf(esp + 0x54u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x3cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9bfb60;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x10u, st32(s0));
    goto L_9bfb6b;
L_9bfb60:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
L_9bfb6b:;
    s0 = ld(e.srf(esp + 0x54u));
    edx = e.r32(edi);
    s1 = ld(e.srf(esp + 0x10u));
    ebx = e.r32(edx + 0x4u);
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x5cu));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    if (!zf) goto L_9bfba2;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bfb9eu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfb9eu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    s0 = ld(e.srf(esp + 0x10u));
L_9bfba2:;
    x0 = X{{e.r32(ebx + 0xecu), 0u, 0u, 0u}};
    eax = ebx + 0xccu;
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    eax = e.r32(esi + 0x6cu);
    s1 = ld(e.rf(eax));
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bfbde;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    goto L_9bfbe4;
L_9bfbde:;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
L_9bfbe4:;
    eax = e.r32(edi);
    ebx = e.r32(eax + 0x4u);
    { u8 A = e.r8(ebx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, x0.u[0]);
    if (!zf) goto L_9bfbff;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9bfbffu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfbffu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bfbff:;
    s0 = ld(e.srf(esp + 0x34u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = edi;
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x100u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bfc26u); CallRet r = e.call(0x9f9ed0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bfc26u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchToPoint_Provisional
    s0 = ld(e.srf(esp + 0x2cu));
    ecx = e.r32(edi);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    ecx = e.r32(ecx + 0x8u);
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1cu)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    { e.retslot(esp - 4, 0x9bfc46u); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bfc46u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    ecx = e.r32(esi + 0x2cu);
    s0 = xmul<PC>(s0, e.r64f(0xd7a390u));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x38u);
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x9bfc5au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bfc5au, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    edx = e.r32(edi);
    e.swf(esp + 0x34u, st32(s0));
    eax = e.r32(edx + 0x8u);
    s0 = ld(e.rf(eax + 0x188u));
    ecx = e.r32(esi + 0x2cu);
    eax = (u32)(eax + 0x188u);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bfc8b;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    goto L_9bfc91;
L_9bfc8b:;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_9bfc91:;
    eax = e.r32(esi + 0x6cu);
    s0 = ld(e.srf(esp + 0x10u));
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x40u, x0.u[0]);
    s0 = ld(e.rf(eax + 0x4cu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x38u);
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9bfcc5u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bfcc5u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9bfcd6u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9bfcd6u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    esi = e.r32(esi + 0x6cu);
    eax = e.r32(edi);
    ebx = e.r32(eax + 0x18u);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9bfd0fu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9bfd0fu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.wf(ebx + 0x2b4u, st32(s0));
    e.w8(ebx + 0x2b0u, 0x0u);
    e.w32(ebx + 0x2d8u, 0x1u);
    { e.retslot(esp - 4, 0x9bfd2bu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfd2bu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x670u));
    ecx = e.r32(edi);
    edx = e.r32(ecx + 0x1cu);
    e.wf(edx + 0x40u, st32(s0));
L_9bfd39:;
    edi = e.r32(edi);
    esi = e.r32(edi + 0x18u);
    edi = e.r32(edi + 0x1cu);
    ecx = esi;
    { e.retslot(esp - 4, 0x9bfd48u); CallRet r = e.call(0x99b630u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bfd48u, 0); edx = r.edx; eax = r.eax; s0 = r.st0; }   // BSP_PilotCommand_GetPitchTargetOrLive
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bfd53u); CallRet r = e.call(0x9a1a20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9bfd53u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotTask_CommandedHeading
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bfd5eu); CallRet r = e.call(0x9fabe0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bfd5eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Bot_SetDirectionFromHeadingPitch
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9b2e50 BSP_BotApproachLand_ConstructComposite: 98 lenh exe, ret 0x8
template <int PC, class E> CallRet l_9b2e50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcaeb66u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b2e80u); CallRet r = e.call(0x9afe70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b2e80u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotApproachLand_ConstructLower
    edi = esi + 0xb8u;
    ebx = 0u;
    ecx = edi;
    e.sw32(esp + 0x18u, ebx);
    { e.retslot(esp - 4, 0x9b2e93u); CallRet r = e.call(0x411e20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b2e93u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateRegistry_Construct
    s0 = ld(e.rf(0xce3950u));
    edx = e.r32(esi + 0x30u);
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    ecx = esi + 0xccu;
    s0 = ld(e.rf(0xce3d08u));
    e.sw8(esp + 0x24u, 0x1u);
    e.swf(esp + 0x4u, st32(s0));
    e.w32(esi, 0xd1ff88u);
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.w32(edi, 0xd1ff84u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b2eceu); CallRet r = e.call(0x9c2ac0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x9b2eceu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BotStateMoveTo_Construct
    s0 = ld(e.rf(0xce3d08u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x108u;
    e.sw8(esp + 0x20u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b2ee9u); CallRet r = e.call(0x9c2980u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b2ee9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateFollow_Construct
    e.w32(esi + 0x1a4u, esi);
    e.w32(esi + 0x1acu, ebx);
    e.w32(esi + 0x1b0u, ebx);
    e.w32(esi + 0x1b4u, ebx);
    e.w32(esi + 0x1a8u, ebx);
    e.w8(esi + 0x1b8u, (u8)ebx);
    e.w32(esi + 0x1a0u, 0xd1fea4u);
    e.w32(esi + 0x1c4u, esi);
    e.w32(esi + 0x1ccu, ebx);
    e.w32(esi + 0x1d0u, ebx);
    e.w32(esi + 0x1d4u, ebx);
    e.w32(esi + 0x1c8u, ebx);
    e.w8(esi + 0x1d8u, (u8)ebx);
    e.w32(esi + 0x1c0u, 0xd1fef4u);
    e.w32(esi + 0x1e4u, esi);
    e.w32(esi + 0x1ecu, ebx);
    e.w32(esi + 0x1f0u, ebx);
    e.w32(esi + 0x1f4u, ebx);
    e.w32(esi + 0x1e8u, ebx);
    e.w8(esi + 0x1f8u, (u8)ebx);
    e.w32(esi + 0x1e0u, 0xd1ff14u);
    e.w32(esi + 0x204u, esi);
    e.w32(esi + 0x20cu, ebx);
    e.w32(esi + 0x210u, ebx);
    e.w32(esi + 0x214u, ebx);
    e.w32(esi + 0x208u, ebx);
    e.w8(esi + 0x218u, (u8)ebx);
    e.w32(esi + 0x200u, 0xd1ff44u);
    e.w32(esi + 0x22cu, esi);
    e.w32(esi + 0x234u, ebx);
    e.w32(esi + 0x238u, ebx);
    e.w32(esi + 0x23cu, ebx);
    e.w32(esi + 0x230u, ebx);
    e.w8(esi + 0x240u, (u8)ebx);
    e.w32(esi + 0x228u, 0xd1ff60u);
    e.w32(esi + 0x258u, esi);
    e.w32(esi + 0x260u, ebx);
    e.w32(esi + 0x264u, ebx);
    e.w32(esi + 0x268u, ebx);
    e.w32(esi + 0x25cu, ebx);
    e.w8(esi + 0x26cu, (u8)ebx);
    e.w32(esi + 0x254u, 0xd1fed4u);
    e.w8(esi + 0x274u, (u8)ebx);
    e.w8(esi + 0x275u, (u8)ebx);
    ecx = esi;
    e.sw8(esp + 0x18u, 0x9u);
    { e.retslot(esp - 4, 0x9b3015u); CallRet r = e.call(0x9af9a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b3015u, 0); eax = r.eax; edx = r.edx; }   // BSP_LandApproach_RegisterStates
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9b0300 BSP_BotStateLandLine_Tick: 398 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9b0300(E& e, u32 ecx, u32 edx, u32 esp) {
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
    e.wf(eax + 0x2b4u, st32(s0));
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
}

// 0x9ac910 BSP_BotStateKamikazeAim_Tick: 312 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9ac910(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = 0x1u;
    if (!zf) goto L_9ac94a;
    ecx = edi;
    { e.retslot(esp - 4, 0x9ac933u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ac933u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = edi + 0xccu;
    ecx = edi + 0x110u;
    e.w8(edi + 0x10cu, (u8)ebx);
    { e.retslot(esp - 4, 0x9ac94au); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ac94au, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_9ac94a:;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx);
    edx = e.r32(edx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ac959u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ac959u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = (u32)(edi + 0x110u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9ac96eu); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9ac96eu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.srf(esp + 0x30u));
    ecx = e.r32(esi + 0x4u);
    s1 = e.r64f(0xce7630u);
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    ebp = 0u;
    e.w32(ecx + 0x58u, ebp);
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x4u);
    { u8 A = e.r8(edx + 0xc24u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, x0.u[0]);
    edx = (edx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw8(esp + 0x13u, (u8)edx);
    if ((cf||zf)) goto L_9ac9b4;
    x0 = X{{e.r32(0xce38c8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
L_9ac9b4:;
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x2cu)), s0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(esi + 0x20u, st32(s0));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9aca3b;
    s0 = ld(e.rf(0xcf29a8u));
    edi = e.r32(ecx + 0x14u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = ebx;
    s0 = ld(e.rf(0xce74f8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aca08u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9aca08u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0xa8u)));
    eax = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x8u);
    ecx = ebx;
    e.wf(esi + 0x20u, st32(s0));
    eax = e.r32(eax + 0x14u);
    s0 = ld(e.rf(eax + 0xa4u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0xa0u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aca34u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9aca34u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x13u));
    e.wf(esi + 0x24u, st32(s0));
L_9aca3b:;
    { u8 A = e.r8(esi + 0x18u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x1cu));
    x3 = X{{0u, 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    if (zf) goto L_9acb6a;
    s0 = xmul<PC>(s0, e.r64f(0xd1fbc8u));
    x2 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x24u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.rf(0xd7a260u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9aca7e;
    x1 = x2;
    goto L_9aca8c;
L_9aca7e:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9aca8c;
    x1 = x0;
L_9aca8c:;
    ecx = e.r32(esi + 0x4u);
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xmul<PC>(s1, e.r64f(0xce4790u));
    eax = e.r32(ecx + 0x18u);
    e.w32(eax + 0x284u, x1.u[0]);
    e.w8(eax + 0x288u, (u8)ebx);
    e.w32(eax + 0x2d4u, ebp);
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x24u)));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acac8;
    x1 = x2;
    goto L_9acad6;
L_9acac8:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acad6;
    x1 = x0;
L_9acad6:;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x18u);
    e.w32(eax + 0x29cu, x1.u[0]);
    e.w8(eax + 0x2a0u, (u8)ebx);
    e.w32(eax + 0x2d0u, ebp);
    if (zf) goto L_9acafe;
    x1 = X{{e.r32(0xceb4b8u), 0u, 0u, 0u}};
    goto L_9acb06;
L_9acafe:;
    x1 = X{{e.r32(0xce3850u), 0u, 0u, 0u}};
L_9acb06:;
    { u8 A = e.r8(esi + 0x19u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x14u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xsub<PC>(s0, ld(e.rf(ecx + 0x60u)));
    e.swf(esp + 0x14u, st32(s0));
    if (zf) goto L_9acb28;
    e.sw32(esp + 0x18u, x0.u[0]);
    goto L_9acb2e;
L_9acb28:;
    e.sw32(esp + 0x18u, x2.u[0]);
L_9acb2e:;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 1.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acb42;
    e.sw32(esp + 0x14u, x0.u[0]);
    goto L_9acb4e;
L_9acb42:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x1.u[0]);
L_9acb4e:;
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(ecx + 0x18u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    s0 = xmul<PC>(s0, e.r64f(0xcf0ac0u));
    e.wf(eax + 0x2c4u, st32(s0));
    goto L_9acc0f;
L_9acb6a:;
    s0 = xmul<PC>(s0, e.r64f(0xce3d88u));
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x24u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.rf(0xd7a260u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_9acb94;
    x2 = x1;
    goto L_9acba2;
L_9acb94:;
    x2 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acba2;
    x2 = x0;
L_9acba2:;
    ecx = e.r32(esi + 0x4u);
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xmul<PC>(s1, e.r64f(0xcf3f20u));
    eax = e.r32(ecx + 0x18u);
    e.w32(eax + 0x284u, x2.u[0]);
    e.w8(eax + 0x288u, (u8)ebx);
    e.w32(eax + 0x2d4u, ebp);
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x24u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9acbe7;
    x1 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acbe7;
    x1 = x0;
L_9acbe7:;
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x18u);
    e.w32(eax + 0x29cu, x1.u[0]);
    e.w8(eax + 0x2a0u, (u8)ebx);
    e.w32(eax + 0x2d0u, ebp);
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx + 0x18u);
    e.w32(eax + 0x2c4u, x3.u[0]);
L_9acc0f:;
    e.w32(eax + 0x2ccu, ebx);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x19u));
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9acc3d;
    ecx = e.r32(esi + 0x4u);
    ecx = e.r32(ecx + 0x4u);
    x1 = X{{e.r32(ecx + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(e.r32(0xce398cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acc39;
    e.w8(esi + 0x19u, 0x0u);
    goto L_9acc57;
L_9acc39:;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9acc57;
L_9acc3d:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0x4u);
    x1 = X{{e.r32(0xd1fbc0u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(e.r32(ecx + 0xc68u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acc57;
    e.w8(esi + 0x19u, (u8)ebx);
L_9acc57:;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x18u);
    e.w32(eax + 0x278u, x0.u[0]);
    e.w8(eax + 0x27cu, (u8)ebx);
    e.w32(eax + 0x2a8u, x3.u[0]);
    e.w8(eax + 0x2acu, (u8)ebx);
    e.w32(eax + 0x2d8u, ebp);
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_9acc8e;
    x0 = X{{e.r32(0xd1fbbcu), 0u, 0u, 0u}};
    goto L_9acc96;
L_9acc8e:;
    x0 = X{{e.r32(0xd1f3c8u), 0u, 0u, 0u}};
L_9acc96:;
    ecx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x9acca4u); CallRet r = e.call(0x9ac0b0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9acca4u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotApproachKamikaze_DistanceToAimPoint
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = e.r64f(0xce47a0u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9accf6;
    s2 = e.r64f(0xce4d70u);
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9accdc;
    x0 = X{{e.r32(0xce386cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    s1 = xdiv<PC>(s1, ld(e.srf(esp + 0x14u)));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s1));
    goto L_9accf8;
L_9accdc:;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    s1 = xdiv<PC>(s1, ld(e.srf(esp + 0x14u)));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s1));
    goto L_9accf8;
L_9accf6:;
L_9accf8:;
    ecx = e.r32(esi + 0x4u);
    s1 = ld(e.rf(ecx + 0x3cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acd7b;
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acd73;
    s2 = s1;
    s2 = -s2;
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    { double T = s2; s2 = s0; s0 = T; }
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acd73;
    s2 = ld(e.srf(esp + 0x1cu));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acd77;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acd7b;
    { u8 A = e.r8(esi + 0x18u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9acd61;
    s0 = ld(e.rf(esi + 0x1cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.wf(esi + 0x1cu, st32(s0));
    s1 = ld(e.rf(0xce3854u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9acd5b;
    e.w8(esi + 0x18u, (u8)ebx);
L_9acd5b:;
    { u8 A = e.r8(esi + 0x18u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9acd83;
L_9acd61:;
    ecx = e.r32(ecx + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.w8(ecx + 0x2e4u, (u8)ebx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9acd73:;
    goto L_9acd79;
L_9acd77:;
    s0 = s1;
L_9acd79:;
L_9acd7b:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
L_9acd83:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9ad1f0 BSP_BotStateDropKamikazeFollow_Tick: 98 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9ad1f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0xa0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ad385;
    x0 = X{{e.r32(esi + 0x98u), 0u, 0u, 0u}};
    x3 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    eax = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x98u;
    if ((cf||zf)) goto L_9ad341;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x1u;
    e.w32(eax + 0xbcu, ebx);
    s0 = ld(e.rf(edi));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edi, st32(s0));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_9ad2e4;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx + 0x18u);
    x0 = X{{e.r32(0xcedf5cu), 0u, 0u, 0u}};
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.w32(eax + 0x2c4u, x3.u[0]);
    e.w32(eax + 0x2ccu, ebx);
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x18u);
    e.w32(eax + 0x2bcu, x0.u[0]);
    e.w32(eax + 0x2d0u, 0x2u);
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x4u);
    x1 = X{{e.r32(eax + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9ad29a;
    x0 = x1;
    goto L_9ad2a1;
L_9ad29a:;
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x1.u[0]));
L_9ad2a1:;
    x1 = X{{e.r32(0xd05aa8u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9ad2c7;
    x0 = X{{e.r32(eax + 0xc64u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x3.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9ad2c2;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x0.u[0]));
    x0 = x2;
L_9ad2c2:;
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9ad2e4;
L_9ad2c7:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = esp + 0x10u;
    ecx = edi;
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x9ad2e0u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9ad2e0u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.wf(edi, st32(s0));
    goto L_9ad2fc;
L_9ad2e4:;
    ecx = e.r32(esi + 0x4u);
    e.w8(esi + 0xa0u, (u8)ebx);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0x9ad2f5u); CallRet r = e.call(0x7bbba0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ad2f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_Unit_RequestOrdnanceRelease
    eax = e.r32(esi + 0x4u);
    e.w32(eax + 0x2cu, (u32)(e.r32(eax + 0x2cu) + 0xffffffffu));
L_9ad2fc:;
    edx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(esi + 0x9cu));
    eax = e.r32(edx + 0x18u);
    x0 = X{{e.r32(0xcedf5cu), 0u, 0u, 0u}};
    e.wf(eax + 0x2b4u, st32(s0));
    e.w32(eax + 0x2d8u, ebx);
    e.w8(eax + 0x2b0u, 0x0u);
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x18u);
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x2bcu, x0.u[0]);
    e.w32(eax + 0x2d0u, 0x2u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9ad341:;
    ecx = e.r32(eax + 0xcu);
    { u32 A = e.r32(ecx + 0x3d0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9ad357;
    e.w32(eax + 0xbcu, 0x3u);
L_9ad357:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xcu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    e.w32(esi + 0x8cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ad376u); CallRet r = e.call(0x9c1fd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ad376u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotStateFollow_Tick
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x1cu);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x40u, x0.u[0]);
    edi = e.sr32(esp); esp += 4;
L_9ad385:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9b09c0 BSP_BotStateLandAbort_Tick: 391 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9b09c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x40u);
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = 0.0;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi + 0x4u);
    eax = e.r32(eax + 0x18u);
    e.w32(eax + 0x2c4u, x0.u[0]);
    esi = edi + 0x4u;
    ebx = 0x1u;
    e.w32(eax + 0x2ccu, ebx);
    ecx = e.r32(esi);
    eax = e.r32(ecx + 0x18u);
    e.w32(eax + 0x278u, x1.u[0]);
    e.w8(eax + 0x27cu, (u8)ebx);
    e.w32(eax + 0x2a8u, x0.u[0]);
    e.w8(eax + 0x2acu, (u8)ebx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    e.swf(esp, st32(s0));
    e.w32(eax + 0x2d8u, ebp);
    eax = e.r32(esi);
    edx = esp + 0x48u;
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x1.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0a40u); CallRet r = e.call(0x7c07a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b0a40u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Plane_ArmDirectionHoldHeadingScaled
    ecx = e.r32(esi);
    e.w8(edi + 0x20u, 0x0u);
    eax = e.r32(ecx + 0x4u);
    edx = e.r32(eax + 0x72cu);
    ecx = eax + 0x72cu;
    eax = e.r32(edx + 0x38u);
    { e.retslot(esp - 4, 0x9b0a5au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b0a5au, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9b0e74;
    ecx = e.r32(esi);
    ebp = e.r32(ecx + 0x4u);
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9b0a77;
    ecx = ebp;
    { e.retslot(esp - 4, 0x9b0a77u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b0a77u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b0a77:;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x34u);
    ebp = (u32)(ebp + 0xfcu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0a8du); CallRet r = e.call(0x6bcc90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b0a8du, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_AirOpsHolder_LocalLessT
    x0 = X{{e.r32(0xce3850u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x30u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b0c5c;
    s0 = ld(e.srf(esp + 0x30u));
    s1 = e.r64f(0xce3880u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0cbc;
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    { e.retslot(esp - 4, 0x9b0ac0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0ac0u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x10u, st32(s0));
    ecx = e.r32(esi);
    edx = e.r32(ecx + 0x34u);
    s0 = ld(e.rf(edx + 0x88u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0aeau); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b0aeau, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = e.r64f(0xce4d70u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0b67;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0b15;
    e.sw32(esp + 0x14u, x0.u[0]);
    goto L_9b0b27;
L_9b0b15:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x14u, x1.u[0]);
L_9b0b27:;
    edi = e.r32(esi);
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(edi + 0x34u);
    s1 = ld(e.rf(eax + 0xb0u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0b67;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x9b0b45u); CallRet r = e.call(0x42be90u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0b45u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_AbsFloatByRef_Provisional
    s1 = ld(e.rf(0xcec724u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0b67;
    eax = e.r32(edi + 0x18u);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.w32(eax + 0x2c0u, x0.u[0]);
    goto L_9b0c52;
L_9b0b67:;
    s0 = ld(e.srf(esp + 0x10u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b0b78u); CallRet r = e.call(0x7ba2e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9b0b78u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_HeadingToDirectionXZ
    s0 = ld(e.srf(esp + 0x20u));
    s1 = e.r64f(0xd7a220u);
    ecx = e.r32(esi);
    edi = e.r32(ecx + 0x4u);
    s0 = xmul<PC>(s0, s1);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x3cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x40u, st32(s0));
    if (!zf) goto L_9b0bb1;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b0bb1u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b0bb1u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b0bb1:;
    s0 = ld(e.srf(esp + 0x38u));
    edx = e.r32(esi);
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xfcu)));
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x2cu, st32(s0));
    ecx = e.r32(edx + 0x34u);
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0c07u); CallRet r = e.call(0x6bcc90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b0c07u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_AirOpsHolder_LocalLessT
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x20u, x0.u[0]);
    x1 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x1.u[0]);
    x1 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x1.u[0]);
    if (cf) goto L_9b0c41;
    eax = e.r32(esi);
    s0 = xadd<PC>(s0, e.r64f(0xd7a280u));
    eax = e.r32(eax + 0x18u);
    goto L_9b0c4c;
L_9b0c41:;
    ecx = e.r32(esi);
    s0 = xsub<PC>(s0, e.r64f(0xd7a280u));
    eax = e.r32(ecx + 0x18u);
L_9b0c4c:;
    e.wf(eax + 0x2c0u, st32(s0));
L_9b0c52:;
    e.w32(eax + 0x2ccu, 0x2u);
L_9b0c5c:;
    esi = e.r32(esi);
    eax = e.r32(esi + 0x4u);
    edi = e.r32(esi + 0x8u);
    esi = e.r32(esi + 0x18u);
    ecx = eax + 0xab0u;
    { e.retslot(esp - 4, 0x9b0c72u); CallRet r = e.call(0x7d99c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0c72u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneFlight_ForwardSpeed
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s0));
    ecx = edi;
    s0 = ld(e.rf(edi + 0x1ecu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(edi + 0x18cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd0cba0u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9b0c9du); CallRet r = e.call(0x7c47f0u, ecx, A, 4, RET_ST0, edx); e.popchk(0x9b0c9du, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b0ca6u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b0ca6u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    edi = e.sr32(esp); esp += 4;
    e.wf(esi + 0x2bcu, st32(s0));
    e.w32(esi + 0x2d0u, ebx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9b0cbc:;
    edx = e.r32(esi);
    ecx = e.r32(edx + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x50u);
    { e.retslot(esp - 4, 0x9b0cc8u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0cc8u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x10u, st32(s0));
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x34u);
    s0 = ld(e.rf(ecx + 0x88u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0cf2u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b0cf2u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.swf(esp + 0x1cu, st32(s0));
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce685cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0d5d;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0d1c;
    e.sw32(esp + 0x18u, x0.u[0]);
    goto L_9b0d2e;
L_9b0d1c:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x18u, x1.u[0]);
L_9b0d2e:;
    s0 = e.r64f(0xce3830u);
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b0d5a;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce38b8u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9b0d5a;
    x1 = X{{e.r32(0xd1fef0u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0d5d;
L_9b0d5a:;
    e.w8(edi + 0x20u, (u8)ebx);
L_9b0d5d:;
    s0 = ld(e.srf(esp + 0x10u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9b0d6eu); CallRet r = e.call(0x7ba2e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9b0d6eu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_HeadingToDirectionXZ
    s0 = ld(e.srf(esp + 0x20u));
    s1 = e.r64f(0xd7a220u);
    edx = e.r32(esi);
    edi = e.r32(edx + 0x4u);
    s0 = xmul<PC>(s0, s1);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x48u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x4cu, st32(s0));
    if (!zf) goto L_9b0da7;
    ecx = edi;
    { e.retslot(esp - 4, 0x9b0da7u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b0da7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9b0da7:;
    s0 = ld(e.rf(edi + 0xfcu));
    eax = e.r32(esi);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp + 0x2cu, st32(s0));
    ecx = e.r32(eax + 0x34u);
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0dfdu); CallRet r = e.call(0x6bcc90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b0dfdu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_AirOpsHolder_LocalLessT
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x20u, x0.u[0]);
    x1 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x1.u[0]);
    x1 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x1.u[0]);
    if (cf) goto L_9b0e37;
    ecx = e.r32(esi);
    s0 = xadd<PC>(s0, e.r64f(0xd7a280u));
    eax = e.r32(ecx + 0x18u);
    goto L_9b0e42;
L_9b0e37:;
    edx = e.r32(esi);
    s0 = xsub<PC>(s0, e.r64f(0xd7a280u));
    eax = e.r32(edx + 0x18u);
L_9b0e42:;
    e.w32(eax + 0x2ccu, 0x2u);
    e.wf(eax + 0x2c0u, st32(s0));
    s0 = 1.0;
    eax = e.r32(esi);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0e6au); CallRet r = e.call(0x9fb800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9b0e6au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchFromAltitude
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9b0e74:;
    eax = e.r32(esi);
    e.w8(edi + 0x21u, (u8)ebx);
    edx = e.r32(eax + 0x8u);
    s0 = ld(e.rf(edx + 0x1ecu));
    ecx = e.r32(eax + 0x18u);
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.w32(ecx + 0x2d0u, ebx);
    e.wf(ecx + 0x2bcu, st32(s0));
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    { e.retslot(esp - 4, 0x9b0ea3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9b0ea3u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x18u, st32(s0));
    ecx = e.r32(esi);
    edx = e.r32(ecx + 0x34u);
    s0 = ld(e.rf(edx + 0x88u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9b0ecdu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9b0ecdu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x1cu, st32(s0));
    eax = e.sr32(esp + 0x1cu);
    s1 = e.r64f(0xce3830u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x1cu, eax);
    s2 = ld(e.srf(esp + 0x1cu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0f1b;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9b0f0d;
    s0 = xsub<PC>(s0, e.r64f(0xce3d28u));
    goto L_9b0f13;
L_9b0f0d:;
    s0 = xadd<PC>(s0, e.r64f(0xce3d28u));
L_9b0f13:;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
L_9b0f1b:;
    esi = e.r32(esi);
    ecx = e.r32(esi + 0x8u);
    s1 = ld(e.rf(ecx + 0x1b0u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x30u, st32(s1));
    edi = e.r32(esi + 0x18u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce6448u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = s0;
    s2 = e.r64f(0xd7a280u);
    s1 = xmul<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.rf(0xd06bb0u));
    e.swf(esp + 0x4u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    s1 = -s1;
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9b0f7au); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9b0f7au, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.w8(edi + 0x288u, (u8)ebx);
    e.wf(edi + 0x284u, st32(s0));
    e.w32(edi + 0x2d4u, ebp);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x40u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9bfd70 BSP_BotStateFollow_UpdateStationPoint: 108 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9bfd70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9bfeb1;
    eax = e.r32(eax + 0x3d0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9bfeb1;
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9bfeb1;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bfda6u); CallRet r = e.call(0x6cef40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9bfda6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ObserverMember_SetTarget_006cef40
    s0 = ld(e.rf(esi + 0x8cu));
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0xcu);
    e.wf(ecx + 0x3e8u, st32(s0));
    eax = e.r32(esi + 0x4u);
    edx = e.r32(eax + 0x4u);
    ecx = e.r32(edx + 0x9d0u);
    ebp = esi + 0x30u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bfdd1u); CallRet r = e.call(0x7f23a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bfdd1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PlaneSquadron_FormationStationPoint
    edx = e.r32(esi + 0x4u);
    e.w8(esi + 0x85u, 0x0u);
    edi = e.r32(edx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bfdee;
    ecx = edi;
    { e.retslot(esp - 4, 0x9bfdeeu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfdeeu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bfdee:;
    s0 = ld(e.rf(edi + 0xfcu));
    ecx = esp + 0x10u;
    s0 = xsub<PC>(s0, ld(e.rf(ebp)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xsub<PC>(s0, ld(e.rf(ebp + 0x4u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.rf(ebp + 0x8u)));
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0x9bfe1eu); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9bfe1eu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    eax = e.r32(esi + 0x6cu);
    s1 = ld(e.rf(eax + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bfea8;
    ecx = e.r32(esi + 0x4u);
    edi = e.r32(ecx + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bfe40;
    ecx = edi;
    { e.retslot(esp - 4, 0x9bfe40u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfe40u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bfe40:;
    ebp = edi + 0xccu;
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9bfe59;
    ecx = edi;
    { e.retslot(esp - 4, 0x9bfe59u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfe59u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9bfe59:;
    s0 = ld(e.rf(edi + 0xf0u));
    edx = e.r32(esi + 0x6cu);
    s0 = xmul<PC>(s0, ld(e.rf(ebp + 0x24u)));
    eax = edi + 0xccu;
    s1 = ld(e.rf(eax + 0x20u));
    s1 = xmul<PC>(s1, ld(e.rf(ebp + 0x20u)));
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.rf(eax + 0x28u));
    s1 = xmul<PC>(s1, ld(e.rf(ebp + 0x28u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.rf(edx + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bfea0;
    edi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    ebp = e.sr32(esp); esp += 4;
    e.w8(esi + 0x85u, (u8)eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_9bfea0:;
    eax = 0u;
    e.w8(esi + 0x85u, (u8)eax);
L_9bfea8:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_9bfeb1:;
    e.w8(esi + 0x85u, 0x0u);
    ecx = e.r32(esi + 0x2cu);
    esi = (u32)(esi + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9bfed0;
    edx = esi;
    { e.retslot(esp - 4, 0x9bfec9u); CallRet r = e.call(0x6952a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bfec9u, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_UnregisterPair
    e.w32(esi + 0x14u, 0x0u);
L_9bfed0:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x411960 BSP_BotStateVector_InsertCount: 218 lenh exe, ret 0x10
template <int PC, class E> CallRet l_411960(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5e070u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    eax = e.sr32(ebp + 0x14u);
    edx = e.r32(eax + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(eax);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x1cu, ecx);
    e.sw32(ebp - 0x18u, edx);
    if (!zf) goto L_41199c;
    edi = 0u;
    goto L_4119a4;
L_41199c:;
    edi = e.r32(esi + 0xcu);
    edi = (u32)(edi - eax);
    { u32 A = edi; u32 R = (u32)((i32)A >> 3); edi = R; }
L_4119a4:;
    edx = e.sr32(ebp + 0x10u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_411b8e;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4119b7;
    ecx = 0u;
    goto L_4119bf;
L_4119b7:;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
L_4119bf:;
    ebx = 0x1fffffffu;
    ebx = (u32)(ebx - ecx);
    { u32 A = ebx, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_4119cf;
    { e.retslot(esp - 4, 0x4119cfu); CallRet r = e.call(0x411860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4119cfu, 0); eax = r.eax; edx = r.edx; }   // 
L_4119cf:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4119d7;
    ecx = 0u;
    goto L_4119df;
L_4119d7:;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
L_4119df:;
    ecx = (u32)(ecx + edx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_411adc;
    ecx = edi;
    { u32 A = ecx; u32 R = A >> 1; ecx = R; }
    ebx = 0x1fffffffu;
    ebx = (u32)(ebx - ecx);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_4119fc;
    edi = 0u;
    goto L_4119fe;
L_4119fc:;
    edi = (u32)(edi + ecx);
L_4119fe:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_411a06;
    ecx = 0u;
    goto L_411a0e;
L_411a06:;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
L_411a0e:;
    ecx = (u32)(ecx + edx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_411a27;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_411a1c;
    ecx = 0u;
    goto L_411a24;
L_411a1c:;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
L_411a24:;
    edi = ecx + edx;
L_411a27:;
    edx = 0u;
    ecx = edi;
    { e.retslot(esp - 4, 0x411a30u); CallRet r = e.call(0x410400u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x411a30u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStatePairs_Allocate
    ebx = e.sr32(ebp + 0xcu);
    ecx = e.r32(esi + 0x4u);
    e.sw8(ebp - 0x14u, 0x0u);
    edx = e.sr32(ebp - 0x14u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(ebp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = ebx;
    e.sw32(ebp + 0x14u, eax);
    e.sw32(ebp - 0x4u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x411a55u); CallRet r = e.call(0x410c00u, ecx, A, 4, RET_EAX, edx); e.popchk(0x411a55u, 4); edx = r.edx; eax = r.eax; esp += 16; }   // BSP_BotStatePairs_CopyForward
    edx = e.sr32(ebp + 0x10u);
    ecx = ebp - 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x411a65u); CallRet r = e.call(0x4114d0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x411a65u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_BotStatePairs_FillAndAdvance
    edx = e.r32(esi + 0x8u);
    e.sw8(ebp + 0xcu, 0x0u);
    ecx = e.sr32(ebp + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x411a7du); CallRet r = e.call(0x410c00u, ecx, A, 4, RET_EAX, edx); e.popchk(0x411a7du, 4); edx = r.edx; eax = r.eax; esp += 16; }   // BSP_BotStatePairs_CopyForward
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_411a88;
    eax = 0u;
    goto L_411a90;
L_411a88:;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
L_411a90:;
    ebx = e.sr32(ebp + 0x10u);
    ebx = (u32)(ebx + eax);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_411aa2;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x411a9fu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x411a9fu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_411aa2:;
    eax = e.sr32(ebp + 0x14u);
    edx = eax + edi * 8;
    ecx = eax + ebx * 8;
    e.w32(esi + 0xcu, edx);
    e.w32(esi + 0x8u, ecx);
    e.w32(esi + 0x4u, eax);
    ecx = e.sr32(ebp - 0xcu);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_411adc:;
    ebx = e.r32(esi + 0x8u);
    edi = e.sr32(ebp + 0xcu);
    eax = ebx;
    eax = (u32)(eax - edi);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_411b52;
    eax = edx * 8;
    e.sw32(ebp + 0x14u, eax);
    eax = (u32)(eax + edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x411b03u); CallRet r = e.call(0x411670u, ecx, A, 3, RET_EAX, edx); e.popchk(0x411b03u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_BotStatePairs_CopyAndAdvance
    eax = e.r32(esi + 0x8u);
    edx = eax;
    ecx = ebp - 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0x10u);
    edx = (u32)(edx - edi);
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    ecx = (u32)(ecx - edx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(ebp - 0x4u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x411b26u); CallRet r = e.call(0x4114d0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x411b26u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_BotStatePairs_FillAndAdvance
    eax = e.sr32(ebp + 0x14u);
    e.w32(esi + 0x8u, (u32)(e.r32(esi + 0x8u) + eax));
    esi = e.r32(esi + 0x8u);
    ecx = ebp - 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi - eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x411b3cu); CallRet r = e.call(0x410fa0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x411b3cu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStatePairs_AssignRange
    esp = (u32)(esp + 0xcu);
    ecx = e.sr32(ebp - 0xcu);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_411b52:;
    ecx = edx * 8;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = ebx;
    eax = (u32)(eax - ecx);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(ebp + 0x14u, ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(ebp + 0x10u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x411b6du); CallRet r = e.call(0x411670u, ecx, A, 3, RET_EAX, edx); e.popchk(0x411b6du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_BotStatePairs_CopyAndAdvance
    edx = e.sr32(ebp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x8u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x411b7bu); CallRet r = e.call(0x4112e0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x411b7bu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStatePairs_ShiftBackward
    ecx = e.sr32(ebp + 0x14u);
    eax = ebp - 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + edi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x411b8bu); CallRet r = e.call(0x410fa0u, ecx, A, 6, RET_EAX, edx); e.popchk(0x411b8bu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStatePairs_AssignRange
    esp = (u32)(esp + 0x18u);
L_411b8e:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x8fdac0 BSP_RobotConfig_DestructDepthChargeBot: 12 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8fdac0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w32(esi, 0xd17dc0u);
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8fdae0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8fdad6u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8fdad6u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x8u, 0x0u);
L_8fdae0:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9a3c60 BSP_BotStateDepthChargeGoAway_Enter: 37 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9a3c60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false, sf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(0xf876b0u);
    { u32 A = eax, B = (u32)(0x80000001u); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; eax = R; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!sf) goto L_9a3c75;
    { u32 A = eax, B = 1; u32 R = (u32)(A - B); eax = R; (void)B; }
    eax = (u32)(eax | 0xfffffffeu);
    { u32 A = eax, B = 1; u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)B; }
L_9a3c75:;
    if (zf) goto L_9a3c81;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    goto L_9a3c89;
L_9a3c81:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_9a3c89:;
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x20u, x0.u[0]);
    { u8 A = e.r8(eax + 0x74u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a3c9e;
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    goto L_9a3ca9;
L_9a3c9e:;
    ecx = e.r32(eax + 0xcu);
    x0 = X{{e.r32(ecx + 0x394u), 0u, 0u, 0u}};
L_9a3ca9:;
    s0 = ld(e.rf(0xcfd710u));
    esp = (u32)(esp - 0x8u);
    e.w32(esi + 0x18u, x0.u[0]);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce386cu));
    e.w8(eax + 0x76u, 0x0u);
    edx = e.r32(esi + 0x4u);
    e.swf(esp, st32(s0));
    edi = e.r32(edx + 0x8u);
    ecx = 0x1u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a3cd8u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a3cd8u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x268u)));
    edi = e.sr32(esp); esp += 4;
    e.wf(esi + 0x1cu, st32(s0));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9a3cf0 BSP_BotStateDepthChargeGoAway_Heading: 112 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_9a3cf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x3cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(ecx + 0x48u));
    eax = e.r32(ecx + 0x4u);
    e.swf(esp + 0xcu, st32(s0));
    esp = (u32)(esp - 0x8u);
    s0 = 1.0;
    edx = esi + 0x20u;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(esi + 0x1cu));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx);
    eax = e.r32(eax);
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a3d2au); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a3d2au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x9a3d32u); CallRet r = e.call(0x9fd570u, ecx, A, 6, RET_ST0, edx); e.popchk(0x9a3d32u, 6); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 24; }   // BSP_Bot_FlyToPointHeading
    e.swf(esp + 0x8u, st32(s0));
    x0 = X{{e.r32(0xceb4b0u), 0u, 0u, 0u}};
    eax = e.r32(esi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(0xceb4d4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(0xce5444u), 0u, 0u, 0u}};
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0x40u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    ecx = e.r32(eax + 0x4u);
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(eax + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x9a3d9au); CallRet r = e.call(0x7f0280u, ecx, A, 6, RET_EAX, edx); e.popchk(0x9a3d9au, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_Bot_NearFieldUnitAvoidanceProbe
    s0 = ld(e.srf(esp + 0x34u));
    edx = e.r32(esi + 0x4u);
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    ecx = e.r32(edx + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x50u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0xcu, st32(s0));
    { e.retslot(esp - 4, 0x9a3db9u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a3db9u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a3dccu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a3dccu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = e.r64f(0xd1f6d0u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a3dea;
    x0 = X{{e.r32(0xd1f6c8u), 0u, 0u, 0u}};
    goto L_9a3e08;
L_9a3dea:;
    s1 = e.r64f(0xd1f6c0u);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a3e02;
    x0 = X{{e.r32(0xceb664u), 0u, 0u, 0u}};
    goto L_9a3e08;
L_9a3e02:;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
L_9a3e08:;
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    x2 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    e.sw32(esp + 0x4u, x0.u[0]);
    if ((cf||zf)) goto L_9a3e27;
    { float A = fbits(x1.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9a3e31;
L_9a3e27:;
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a3e43;
    { float A = fbits(x2.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a3e43;
L_9a3e31:;
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, e.r64f(0xcec730u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x4u, st32(s0));
L_9a3e43:;
    eax = e.r32(esi + 0x4u);
    s0 = ld(e.srf(esp + 0x4u));
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9a3e58u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a3e58u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a3e61u); CallRet r = e.call(0x438aa0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a3e61u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_AddWrappedAngle
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0x9a4940 BSP_BotStateDepthChargeDone_Tick: 238 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9a4940(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.srf(esp + 0x4u));
    esp = (u32)(esp - 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a4955u); CallRet r = e.call(0x9c1fd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a4955u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotStateFollow_Tick
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0xcu);
    x1 = X{{e.r32(esi + 0x98u), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    edi = e.r32(ecx + 0x3d0u);
    if ((cf||zf)) goto L_9a4ae5;
    e.w32(eax + 0x78u, 0x3u);
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x1cu);
    e.w32(eax + 0x40u, x0.u[0]);
    ecx = e.r32(esi + 0x4u);
    e.w8(ecx + 0x76u, 0x1u);
    s0 = ld(e.rf(esi + 0x98u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    ecx = e.r32(esi + 0x4u);
    e.wf(esi + 0x98u, st32(s0));
    s0 = e.r64f(0xce3d90u);
    s1 = ld(e.rf(ecx + 0x60u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a49c0;
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(esi + 0x98u, x1.u[0]);
L_9a49c0:;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x98u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_9a4a86;
    s0 = ld(e.rf(ecx + 0x60u));
    s1 = ld(e.rf(ecx + 0x5cu));
    s1 = xadd<PC>(s1, ld(e.rf(ecx + 0x58u)));
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9a4a86;
    x1 = X{{e.r32(ecx + 0x68u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(e.r32(0xce380cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9a4a86;
    ecx = e.r32(ecx + 0x18u);
    e.w32(ecx + 0x2bcu, x0.u[0]);
    x0 = X{{e.r32(0xce69c8u), 0u, 0u, 0u}};
    ebx = 0x2u;
    e.w32(ecx + 0x2d0u, ebx);
    edi = e.r32(esi + 0x4u);
    s0 = ld(e.rf(edi + 0x50u));
    edx = esp + 0xcu;
    e.sw32(esp + 0xcu, x0.u[0]);
    e.swf(esp + 0x2cu, st32(s0));
    x0 = X{{e.r32(0xd06888u), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    ecx = esp + 0x30u;
    e.sw32(esp + 0x14u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a4a48u); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a4a48u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    s0 = ld(e.srf(esp + 0x2cu));
    ecx = e.r32(edi + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9a4a5au); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a4a5au, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a4a63u); CallRet r = e.call(0x438aa0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a4a63u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_AddWrappedAngle
    eax = e.r32(esi + 0x4u);
    e.swf(esp + 0x2cu, st32(s0));
    eax = e.r32(eax + 0x18u);
    s0 = ld(e.srf(esp + 0x2cu));
    edi = e.sr32(esp); esp += 4;
    e.wf(eax + 0x2c0u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x2ccu, ebx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a4a86:;
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0x9a4a8eu); CallRet r = e.call(0x7bbba0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a4a8eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Unit_RequestOrdnanceRelease
    eax = e.r32(esi + 0x4u);
    ecx = (u32)(ecx | 0xffffffffu);
    e.w32(eax + 0x2cu, (u32)(e.r32(eax + 0x2cu) + ecx));
    e.w32(esi + 0x9cu, (u32)(e.r32(esi + 0x9cu) + ecx));
    eax = e.r32(esi + 0x9cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) goto L_9a4ab7;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(esi + 0x98u, x0.u[0]);
L_9a4ab7:;
    ecx = e.r32(esi + 0x4u);
    { e.retslot(esp - 4, 0x9a4abfu); CallRet r = e.call(0x9a3290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a4abfu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotApproachDepthCharge_UpdateStickHalfLength
    { u32 A = e.r32(esi + 0x9cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_9a4cd2;
    x0 = X{{e.r32(0xce69c8u), 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x98u, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a4ae5:;
    { e.retslot(esp - 4, 0x9a4aeau); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a4aeau, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x66cu));
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0x1cu);
    e.wf(edx + 0x40u, st32(s0));
    if (zf) goto L_9a4cd2;
    eax = (u32)e.r16(0xf876b8u);
    ecx = e.r32(esi + 0x4u);
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(edi + eax * 8 + 0x9c1u));
    e.w8(ecx + 0x76u, (u8)edx);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a4b25;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a4b25u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a4b25u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a4b25:;
    s0 = ld(e.rf(edi + 0x100u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = e.r64f(0xce3d90u);
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a4b58;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x8cu, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a4b58:;
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = e.r32(esi + 0x4u);
    if (!zf) goto L_9a4b6b;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a4b6bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a4b6bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a4b6b:;
    eax = e.r32(ebx);
    edx = e.r32(eax);
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a4b78u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a4b78u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    ecx = esp + 0x10u;
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0x9a4baau); CallRet r = e.call(0x414eb0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a4baau, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Geometry_HeadingAngle
    eax = e.r32(edi);
    edx = e.r32(eax + 0x50u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp, st32(s0));
    { e.retslot(esp - 4, 0x9a4bb7u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a4bb7u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a4bc0u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9a4bc0u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x2cu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a4bd8;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    goto L_9a4be6;
L_9a4bd8:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x2cu)));
L_9a4be6:;
    e.sw32(esp + 0x2cu, x0.u[0]);
    { e.retslot(esp - 4, 0x9a4bf1u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a4bf1u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    edi = e.r32(esi + 0x4u);
    ecx = esp + 0x10u;
    ebx = eax;
    { e.retslot(esp - 4, 0x9a4bffu); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a4bffu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce54a0u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce380cu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a4c36u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a4c36u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s1 = ld(e.rf(edi + 0x24u));
    s1 = xmul<PC>(s1, ld(e.rf(ebx + 0x4a8u)));
    eax = e.r32(edi + 0x8u);
    esp = (u32)(esp - 0x14u);
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x268u)));
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xd7a238u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xcfd710u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce77b0u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a4c89u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a4c89u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x24u)), s0);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce7804u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce6448u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a4cccu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a4cccu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.wf(esi + 0x8cu, st32(s0));
L_9a4cd2:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9a76e0 BSP_BotStateDogfightAim_Tick_Provisional: 208 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9a76e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    eax = e.r32(ebx + 0x4u);
    { u32 A = e.r32(eax + 0xb4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ebx + 0x4u;
    if (zf) goto L_9a79ae;
    x0 = X{{e.r32(eax + 0xf4u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a7712;
    ecx = 0x1u;
    goto L_9a7714;
L_9a7712:;
    ecx = 0u;
L_9a7714:;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w8(ebx + 0x25u, (u8)ecx);
    if (zf) goto L_9a7780;
    e.w32(eax + 0x100u, (u32)(e.r32(eax + 0x100u) & 0xfbu));
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(eax + 0xb4u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x34u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a773eu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a773eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(ebp);
    edx = e.r32(edx + 0x34u);
    edi = eax;
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a774fu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a774fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x4u)));
    ebp = e.sr32(esp); esp += 4;
    s1 = ld(e.rf(eax));
    s1 = xmul<PC>(s1, ld(e.rf(edi)));
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.rf(eax + 0x8u));
    s1 = xmul<PC>(s1, ld(e.rf(edi + 0x8u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a777b;
    eax = 0x1u;
    goto L_9a777d;
L_9a777b:;
    eax = 0u;
L_9a777d:;
    e.w8(ebx + 0x25u, (u8)eax);
L_9a7780:;
    { u8 A = e.r8(ebx + 0x25u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a779b;
    eax = e.r32(esi);
    s0 = ld(e.rf(eax + 0xd4u));
    s1 = ld(e.rf(ebx + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a779b;
    e.w8(ebx + 0x24u, 0x1u);
L_9a779b:;
    edi = e.r32(esi);
    ecx = e.r32(edi + 0x1cu);
    { u8 A = e.r8(ecx + 0x48u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    if (zf) goto L_9a77bf;
    x0 = X{{e.r32(0xcf1430u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_9a782a;
L_9a77bf:;
    s0 = ld(e.rf(edi + 0xd4u));
    edx = e.r32(edi + 0x14u);
    s1 = ld(e.rf(edx + 0x230u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a782a;
    x0 = X{{e.r32(edi + 0xf8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{e.r32(edi + 0xfcu), 0u, 0u, 0u}};
    ecx = esp + 0xcu;
    e.sw32(esp + 0x10u, x0.u[0]);
    { e.retslot(esp - 4, 0x9a77f9u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a77f9u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce3958u));
    e.swf(esp + 0xcu, st32(s0));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3868u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a7826u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a7826u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0xcu, st32(s0));
L_9a782a:;
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x28u)));
    s0 = xadd<PC>(s0, ld(e.rf(ebx + 0x18u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.wf(ebx + 0x18u, st32(s0));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a7850;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(ebx + 0x18u, x0.u[0]);
L_9a7850:;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a785du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a785du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a7869u); CallRet r = e.call(0x9f9e40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a7869u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PilotBot_CommandHeadingToPoint
    ecx = e.r32(esi);
    edx = e.r32(ecx);
    x0 = X{{e.r32(ecx + 0xd8u), 0u, 0u, 0u}};
    edx = e.r32(edx);
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a7884u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a7884u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(esi);
    edi = e.r32(eax + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a7899;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a7899u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a7899u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a7899:;
    s0 = ld(e.srf(esp + 0x28u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x100u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a78c0u); CallRet r = e.call(0x9f9ed0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9a78c0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchToPoint_Provisional
    { u8 A = e.r8(ebx + 0x25u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a790b;
    edi = e.r32(esi);
    s0 = ld(e.rf(edi + 0xd4u));
    ecx = e.r32(edi + 0x14u);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ecx + 0x230u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce69c8u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(ebx + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9a78fdu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9a78fdu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x18u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a7909u); CallRet r = e.call(0x7b4ed0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a7909u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_PilotPlan_SetDirectThrottle
    goto L_9a794d;
L_9a790b:;
    edx = e.r32(esi);
    ecx = e.r32(edx + 0xb4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x38u);
    { e.retslot(esp - 4, 0x9a791au); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a791au, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x28u, st32(s0));
    eax = e.r32(esi);
    s0 = ld(e.rf(eax + 0xd4u));
    ecx = e.r32(eax + 0x18u);
    eax = e.r32(eax + 0x14u);
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x20cu)));
    e.w8(ecx + 0x2b0u, 0x1u);
    e.w32(ecx + 0x2d8u, 0x1u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.wf(ecx + 0x2b4u, st32(s0));
L_9a794d:;
    { e.retslot(esp - 4, 0x9a7952u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a7952u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x678u));
    ecx = e.r32(esi);
    edx = e.r32(ecx + 0x1cu);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.wf(edx + 0x40u, st32(s0));
    eax = e.r32(esi);
    e.w32(eax + 0xdcu, x0.u[0]);
    ecx = e.r32(esi);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(ecx + 0xe0u, x0.u[0]);
    esi = e.r32(esi);
    edx = e.r32(esi + 0x1cu);
    eax = e.r32(edx + 0x74u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if (zf) goto L_9a79ae;
    { u32 A = eax, B = (u32)(e.r32(esi + 0xb4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a79ae;
    ecx = e.r32(eax + 0x9d4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a79ae;
    { u32 A = ecx, B = (u32)(e.r32(esi + 0xccu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a79ae;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a79aeu); CallRet r = e.call(0x9a7650u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a79aeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotTaskDogfight_SetTarget
L_9a79ae:;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9a85b0 BSP_BotStateDogfightManeuver_IsThreatened: 89 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9a85b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi + 0x4u);
    { u32 A = e.r32(eax + 0xb4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a86df;
    edx = e.r32(eax + 0x4u);
    eax = e.r32(eax + 0xb4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a85d7u); CallRet r = e.call(0x7bbc10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a85d7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Unit_PilotTargetIs
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a86df;
    eax = e.r32(edi + 0x4u);
    ecx = (u32)e.r16(0xf876b8u);
    edx = e.r32(eax + 0xb4u);
    { u8 A = e.r8(edx + ecx * 8 + 0x9c0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9a860d;
    eax = e.r32(eax + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9a8605u); CallRet r = e.call(0x7b9140u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9a8605u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Unit_CanDropOrdnance
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9a86df;
L_9a860d:;
    { u8 A = e.sr8(esp + 0x20u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a861d;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a861d:;
    eax = e.r32(edi + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(eax + 0xb4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + 0x4u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a863b;
    ecx = esi;
    { e.retslot(esp - 4, 0x9a863bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a863bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a863b:;
    ecx = ebx;
    { e.retslot(esp - 4, 0x9a8642u); CallRet r = e.call(0x414e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a8642u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetDerivedAffineInverse
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xfcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9a8653u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9a8653u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce38b8u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    esi = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x1cu, x0.u[0]);
    ebx = e.sr32(esp); esp += 4;
    if ((cf||zf)) goto L_9a86df;
    ecx = e.r32(edi + 0x4u);
    s0 = ld(e.srf(esp + 0xcu));
    edx = e.r32(ecx + 0x14u);
    s1 = ld(e.rf(edx + 0x230u));
    s1 = xmul<PC>(s1, e.r64f(0xce3d78u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a86dd;
    s1 = ld(e.srf(esp + 0x4u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = xdiv<PC>(s1, s0);
    ecx = esp + 0x10u;
    e.sw32(esp + 0x18u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x8u)), s0);
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0x9a86c0u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a86c0u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    s1 = 1.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9a86d4;
    eax = 0x1u;
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a86d4:;
    eax = 0u;
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9a86dd:;
L_9a86df:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9ac160 BSP_BotStateKamikazeGoTowards_Enter: 12 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9ac160(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(esi + 0x4u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.w8(esi + 0x1du, (u8)eax);
    e.w8(esi + 0x1cu, (u8)eax);
    e.w32(esi + 0x20u, x0.u[0]);
    { e.retslot(esp - 4, 0x9ac17bu); CallRet r = e.call(0x9ab850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ac17bu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotApproachKamikaze_RedrawAltitudes
    ecx = e.r32(esi + 0x4u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(0x9abf60u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_BotApproachKamikaze_RedrawAimError
}

// 0x9ad720 BSP_BotApproachDropKamikaze_Construct: 109 lenh exe, ret 0x8
template <int PC, class E> CallRet l_9ad720(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcae708u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    eax = e.sr32(esp + 0x18u);
    eax = e.r32(eax + 0x50u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9ad754u); CallRet r = e.call(0x9abab0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9ad754u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotApproachDropKamikaze_ConstructBase
    edi = esi + 0xc4u;
    ebx = 0u;
    ecx = edi;
    e.sw32(esp + 0x20u, ebx);
    { e.retslot(esp - 4, 0x9ad767u); CallRet r = e.call(0x411e20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ad767u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateRegistry_Construct
    s0 = ld(e.rf(esi + 0xacu));
    x0 = X{{e.r32(esi + 0xa8u), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x38u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x38u));
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi + 0xd8u;
    s0 = ld(e.srf(esp + 0x1cu));
    e.sw8(esp + 0x2cu, 0x1u);
    s0 = xsub<PC>(s0, e.r64f(0xd7a220u));
    e.w32(esi, 0xd1fc60u);
    e.w32(edi, 0xd1fc5cu);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9ad7cbu); CallRet r = e.call(0x9c2ac0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x9ad7cbu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BotStateMoveTo_Construct
    s0 = ld(e.rf(0xce3d08u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x114u;
    e.sw8(esp + 0x28u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9ad7e6u); CallRet r = e.call(0x9c2980u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9ad7e6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateFollow_Construct
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x1b0u, esi);
    e.w32(esi + 0x1b8u, ebx);
    e.w32(esi + 0x1bcu, ebx);
    e.w32(esi + 0x1c0u, ebx);
    e.w32(esi + 0x1b4u, ebx);
    e.w32(esi + 0x1acu, 0xd1fbecu);
    e.w32(esi + 0x1c4u, x0.u[0]);
    s0 = ld(e.rf(0xce3d08u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    edi = esi + 0x1c8u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x28u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9ad836u); CallRet r = e.call(0x9c2980u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9ad836u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateFollow_Construct
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(edi, 0xd1fc08u);
    e.w8(edi + 0xa0u, (u8)ebx);
    e.w32(edi + 0x98u, x0.u[0]);
    s0 = ld(e.rf(0xce3d08u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    edi = esi + 0x26cu;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x28u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9ad86fu); CallRet r = e.call(0x9c2980u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9ad86fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateFollow_Construct
    e.w32(edi, 0xd1fc08u);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w8(edi + 0xa0u, (u8)ebx);
    e.w32(edi + 0x98u, x0.u[0]);
    e.w32(esi + 0x314u, esi);
    e.w32(esi + 0x31cu, ebx);
    e.w32(esi + 0x320u, ebx);
    e.w32(esi + 0x324u, ebx);
    e.w32(esi + 0x318u, ebx);
    e.w32(esi + 0x310u, 0xd1fc40u);
    e.w32(esi + 0x338u, esi);
    e.w32(esi + 0x340u, ebx);
    e.w32(esi + 0x344u, ebx);
    e.w32(esi + 0x348u, ebx);
    e.w32(esi + 0x33cu, ebx);
    e.w32(esi + 0x334u, 0xd1fc24u);
    e.w8(esi + 0x34cu, (u8)ebx);
    ecx = esi;
    e.sw8(esp + 0x20u, 0x8u);
    { e.retslot(esp - 4, 0x9ad8edu); CallRet r = e.call(0x9ab740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ad8edu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotTaskDropKamikaze_RegisterStateNames
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9ae060 BSP_BotStateDropKamikazeFollow_ArmRelease: 30 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9ae060(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    x0 = X{{e.r32(0xce3854u), 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    e.w32(esi + 0x98u, x0.u[0]);
    ecx = e.r32(eax + 0x4u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x38u);
    { e.retslot(esp - 4, 0x9ae083u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9ae083u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x8u, st32(s0));
    ecx = e.r32(esi + 0x4u);
    ecx = e.r32(ecx + 0x8u);
    { e.retslot(esp - 4, 0x9ae092u); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9ae092u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0x4u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9ae0b7;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    e.w32(esi + 0x9cu, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_9ae0b7:;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.w32(esi + 0x9cu, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9bc8e0 BSP_BotStateMoveOnPathPath_Tick: 33 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9bc8e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x4u);
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0x4u;
    ecx = e.r32(eax + 0x18u);
    e.w8(ecx + 0x26cu, 0x1u);
    ecx = e.r32(esi);
    edx = e.r32(ecx);
    edx = e.r32(edx);
    eax = esp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bc901u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9bc901u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi);
    eax = e.r32(ecx + 0x18u);
    ecx = e.r32(ecx + 0xcu);
    s0 = ld(e.rf(ecx + 0x3a0u));
    esp = (u32)(esp - 0x8u);
    e.wf(eax + 0x2b4u, st32(s0));
    e.w8(eax + 0x2b0u, 0x0u);
    s0 = 1.0;
    e.w32(eax + 0x2d8u, 0x1u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9bc93du); CallRet r = e.call(0x9fb800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9bc93du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_PilotBot_CommandPitchFromAltitude
    edx = esp + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bc949u); CallRet r = e.call(0x9f9e40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9bc949u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PilotBot_CommandHeadingToPoint
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9be150 BSP_BotFollowParameters_Copy: 87 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9be150(E& e, u32 ecx, u32 edx, u32 esp) {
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
    s0 = ld(e.rf(ecx + 0x18u));
    e.wf(eax + 0x18u, st32(s0));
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
    s0 = ld(e.rf(ecx + 0x30u));
    e.wf(eax + 0x30u, st32(s0));
    s0 = ld(e.rf(ecx + 0x34u));
    e.wf(eax + 0x34u, st32(s0));
    s0 = ld(e.rf(ecx + 0x38u));
    e.wf(eax + 0x38u, st32(s0));
    s0 = ld(e.rf(ecx + 0x3cu));
    e.wf(eax + 0x3cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x40u));
    e.wf(eax + 0x40u, st32(s0));
    s0 = ld(e.rf(ecx + 0x44u));
    e.wf(eax + 0x44u, st32(s0));
    s0 = ld(e.rf(ecx + 0x48u));
    e.wf(eax + 0x48u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4cu));
    e.wf(eax + 0x4cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x50u));
    e.wf(eax + 0x50u, st32(s0));
    s0 = ld(e.rf(ecx + 0x54u));
    e.wf(eax + 0x54u, st32(s0));
    s0 = ld(e.rf(ecx + 0x58u));
    e.wf(eax + 0x58u, st32(s0));
    s0 = ld(e.rf(ecx + 0x5cu));
    e.wf(eax + 0x5cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x60u));
    e.wf(eax + 0x60u, st32(s0));
    s0 = ld(e.rf(ecx + 0x64u));
    e.wf(eax + 0x64u, st32(s0));
    edx = (u32)e.r8(ecx + 0x68u);
    e.w8(eax + 0x68u, (u8)edx);
    edx = (u32)e.r8(ecx + 0x69u);
    e.w8(eax + 0x69u, (u8)edx);
    s0 = ld(e.rf(ecx + 0x6cu));
    e.wf(eax + 0x6cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x70u));
    e.wf(eax + 0x70u, st32(s0));
    s0 = ld(e.rf(ecx + 0x74u));
    e.wf(eax + 0x74u, st32(s0));
    s0 = ld(e.rf(ecx + 0x78u));
    e.wf(eax + 0x78u, st32(s0));
    s0 = ld(e.rf(ecx + 0x7cu));
    e.wf(eax + 0x7cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x80u));
    e.wf(eax + 0x80u, st32(s0));
    s0 = ld(e.rf(ecx + 0x84u));
    e.wf(eax + 0x84u, st32(s0));
    s0 = ld(e.rf(ecx + 0x88u));
    e.wf(eax + 0x88u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8cu));
    e.wf(eax + 0x8cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x90u));
    e.wf(eax + 0x90u, st32(s0));
    s0 = ld(e.rf(ecx + 0x94u));
    e.wf(eax + 0x94u, st32(s0));
    s0 = ld(e.rf(ecx + 0x98u));
    e.wf(eax + 0x98u, st32(s0));
    s0 = ld(e.rf(ecx + 0x9cu));
    e.wf(eax + 0x9cu, st32(s0));
    s0 = ld(e.rf(ecx + 0xa0u));
    e.wf(eax + 0xa0u, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9becd0 BSP_BotState_BlendDesiredSpeed: 53 lenh exe, ret 0xc -> st0
template <int PC, class E> CallRet l_9becd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x9becdau); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9becdau, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    edi = eax;
    { e.retslot(esp - 4, 0x9bece1u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9bece1u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.srf(esp + 0x18u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x5d0u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x5ccu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9bed14u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x9bed14u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x18u, st32(s0));
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    if (zf) goto L_9bed72;
    { u32 A = e.r32(eax + 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9bed72;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9bed2fu); CallRet r = e.call(0x7ef2c0u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9bed2fu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Squadron_WingmenWaitValue
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9bed47;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    goto L_9bed4c;
L_9bed47:;
    x0 = X{{e.sr32(esp), 0u, 0u, 0u}};
L_9bed4c:;
    s0 = ld(e.srf(esp + 0x8u));
    e.sw32(esp + 0x10u, x0.u[0]);
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, s0, edx};
L_9bed72:;
    s0 = ld(e.srf(esp + 0x8u));
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, s0, edx};
}

// 0x996460 BSP_BotConditionTimed_Save: 57 lenh exe, ret 0x4
template <int PC, class E> CallRet l_996460(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1ea28u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce4ad0u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ebx = ecx;
    ecx = esi;
    { e.retslot(esp - 4, 0x996496u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x996496u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.r32(ebx + 0x4u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9964c2;
    edx = e.r32(esi);
    ecx = 0xd1ea1cu;
    eax = 0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9964afu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x9964afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edx = e.r32(edi);
    eax = e.r32(edx + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9964b9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9964b9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0x9964c2u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9964c2u, 0); eax = r.eax; edx = r.edx; }   // 
L_9964c2:;
    s0 = ld(e.rf(ebx + 0x8u));
    esp = (u32)(esp - 0x8u);
    s0 = xsub<PC>(s0, ld(e.rf(0xf876a4u)));
    eax = esp;
    e.w32(eax, 0x2u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x20u, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x20u));
    e.wf(eax + 0x4u, st32(s0));
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce7318u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x9964fcu); CallRet r = e.call(eax, ecx, A, 8, RET_EAX, edx); e.popchk(0x9964fcu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x996bb0 BSP_BotCondition_LoadFromReader: 19 lenh exe, ret 0xc
template <int PC, class E> CallRet l_996bb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcad458u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0xcu, 0x0u);
    { e.retslot(esp - 4, 0x996bd7u); CallRet r = e.call(0x9968d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x996bd7u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotCondition_CreateFromArchive
    ecx = esp + 0x14u;
    esi = eax;
    e.sw32(esp + 0xcu, 0xffffffffu);
    { e.retslot(esp - 4, 0x996beau); CallRet r = e.call(0x410630u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x996beau, 0); eax = r.eax; edx = r.edx; }   // BSP_ArchiveReaderRef_Destroy
    ecx = e.sr32(esp + 0x4u);
    eax = esi;
    ;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x996d00 BSP_BotConditionTurnAway_Save: 34 lenh exe, ret 0x4
template <int PC, class E> CallRet l_996d00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x996d0eu); CallRet r = e.call(0x996ca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x996d0eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotTargetCondition_Save
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1ea7cu);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce4ad0u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x996d3bu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0x996d3bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x5u);
    edi = (u32)(edi + 0x1cu);
    e.w32(eax + 0x4u, edi);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8fa4u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x996d67u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0x996d67u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x996eb0 BSP_BotConditionFarAway_Save: 47 lenh exe, ret 0x4
template <int PC, class E> CallRet l_996eb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x996ebeu); CallRet r = e.call(0x996ca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x996ebeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotTargetCondition_Save
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1ea60u);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce4ad0u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x996eebu); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0x996eebu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x5u);
    ecx = edi + 0x1cu;
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xcf8fa4u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x996f17u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0x996f17u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    x0 = X{{e.r32(edi + 0x28u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x2u);
    e.w32(eax + 0x4u, x0.u[0]);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd1eaa0u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x996f47u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0x996f47u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9aed20 BSP_BotApproachKamikaze_Construct: 111 lenh exe, ret 0x8
template <int PC, class E> CallRet l_9aed20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcae95cu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    eax = e.sr32(esp + 0x18u);
    eax = e.r32(eax + 0x50u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x2cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aed54u); CallRet r = e.call(0x9ab920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aed54u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotApproachKamikaze_ConstructBase
    ebp = esi + 0xdcu;
    ebx = 0u;
    ecx = ebp;
    e.sw32(esp + 0x20u, ebx);
    { e.retslot(esp - 4, 0x9aed67u); CallRet r = e.call(0x411e20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9aed67u, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateRegistry_Construct
    s0 = ld(e.rf(esi + 0x48u));
    x0 = X{{e.r32(esi + 0x4cu), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x38u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x38u));
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi + 0xf0u;
    s0 = ld(e.srf(esp + 0x1cu));
    e.sw8(esp + 0x2cu, 0x1u);
    e.swf(esp, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi, 0xd1fd34u);
    e.w32(ebp, 0xd1fd30u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9aedb8u); CallRet r = e.call(0x9c2ac0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x9aedb8u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_BotStateMoveTo_Construct
    s0 = ld(e.rf(0xce3d08u));
    ecx = esi + 0x12cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x28u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aedd3u); CallRet r = e.call(0x9c2980u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aedd3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateFollow_Construct
    s0 = ld(e.rf(0xce3d08u));
    ecx = esi + 0x1c4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x28u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aedeeu); CallRet r = e.call(0x9c2980u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aedeeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateFollow_Construct
    x0 = X{{e.r32(0xcffd60u), 0u, 0u, 0u}};
    eax = esi + 0x25cu;
    e.w32(eax + 0x4u, esi);
    e.w32(eax + 0xcu, ebx);
    e.w32(eax + 0x10u, ebx);
    e.w32(eax + 0x14u, ebx);
    e.w32(eax + 0x18u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x8u, ebx);
    e.w32(eax, 0xd1fb84u);
    e.w8(eax + 0x1cu, (u8)ebx);
    e.w8(eax + 0x1du, (u8)ebx);
    e.w32(eax + 0x20u, x0.u[0]);
    edi = esi + 0x280u;
    e.w32(edi + 0x4u, esi);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, ebx);
    e.w32(edi + 0x14u, ebx);
    e.w32(edi + 0x8u, ebx);
    e.w32(edi, 0xd1fba0u);
    e.w8(edi + 0x18u, (u8)ebx);
    e.w8(edi + 0x19u, (u8)ebx);
    e.sw8(esp + 0x20u, 0x6u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1fd1cu; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aee57u); CallRet r = e.call(0x411e70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aee57u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateRegistry_Add
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1fd0cu; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aee64u); CallRet r = e.call(0x411e70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aee64u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateRegistry_Add
    eax = esi + 0x12cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1fcfcu; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aee77u); CallRet r = e.call(0x411e70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aee77u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateRegistry_Add
    eax = esi + 0x1c4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1fce8u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aee8au); CallRet r = e.call(0x411e70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aee8au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateRegistry_Add
    eax = esi + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd1fcd8u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9aee9du); CallRet r = e.call(0x411e70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9aee9du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_BotStateRegistry_Add
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9ad180 BSP_BotStateDropKamikazeFollow_Enter: 18 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9ad180(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w8(esi + 0xa0u, 0x0u);
    e.w32(esi + 0x98u, x0.u[0]);
    { e.retslot(esp - 4, 0x9ad19fu); CallRet r = e.call(0x9bed80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ad19fu, 0); eax = r.eax; edx = r.edx; }   // BSP_BotStateFollow_Enter_Provisional
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0xcu);
    e.w32(ecx + 0x3e4u, 0x3u);
    { e.retslot(esp - 4, 0x9ad1b4u); CallRet r = e.call(0x7ed260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ad1b4u, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneSquadron_AssignFormationIndices
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = e.r32(esi + 0x4u);
    e.w32(esi + 0x8cu, x0.u[0]);
    ecx = e.r32(ecx + 0x8u);
    { e.retslot(esp - 4, 0x9ad1cfu); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9ad1cfu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    e.wf(esi + 0x9cu, st32(s0));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9af0a0 BSP_BotApproachKamikaze_Update: 117 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9af0a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x4u));
    esp = (u32)(esp - 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x1cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x58u, 0x1u);
    e.swf(esp, st32(s0));
    edi = esi + 0x68u;
    ecx = edi;
    e.w32(eax + 0x34u, x0.u[0]);
    e.w32(eax + 0x38u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9af0d0u); CallRet r = e.call(0x9fada0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9af0d0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BotApproachTargetRef_Update
    ecx = e.r32(esi + 0x80u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x5du));
    e.w8(esi + 0x5cu, (u8)eax);
    if (zf) goto L_9af223;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9af0edu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x9af0edu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9af107;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(edi + 0x50u, x0.u[0]);
    e.w32(edi + 0x4cu, x0.u[0]);
    e.w32(edi + 0x48u, x0.u[0]);
    e.w8(edi + 0x41u, 0x1u);
L_9af107:;
    edi = e.r32(esi + 0x4u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9af11a;
    ecx = edi;
    { e.retslot(esp - 4, 0x9af11au); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9af11au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9af11a:;
    edx = e.r32(esi);
    edx = e.r32(edx);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9af127u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x9af127u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0xcu;
    e.sw32(esp + 0x10u, x0.u[0]);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0x9af152u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9af152u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    ecx = e.r32(esi + 0x4u);
    e.wf(esi + 0x54u, st32(s0));
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x204u);
    { e.retslot(esp - 4, 0x9af162u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9af162u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = e.r64f(0xce3dc0u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9af180;
    x0 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    goto L_9af186;
L_9af180:;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_9af186:;
    s0 = ld(e.rf(esi + 0x54u));
    e.sw32(esp + 0x28u, x0.u[0]);
    e.swf(esp + 0x8u, st32(s0));
    x0 = X{{e.r32(0xce3958u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x8u));
    s1 = s0;
    s1 = xdiv<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.wf(esi + 0x60u, st32(s1));
    x1 = X{{e.r32(esi + 0x60u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9af1c2;
    x0 = X{{e.r32(0xce3850u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_9af1c2;
    x0 = x1;
L_9af1c2:;
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x28u, x0.u[0]);
    if ((cf||zf)) goto L_9af1d5;
    x0 = x1;
    goto L_9af1ed;
L_9af1d5:;
    s1 = e.r64f(0xce7630u);
    s2 = ld(e.srf(esp + 0x28u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9af1ed;
    x0 = X{{e.r32(0xce38c8u), 0u, 0u, 0u}};
L_9af1ed:;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0xacu, x0.u[0]);
    if (!zf) goto L_9af221;
    s1 = ld(e.rf(esi + 0x48u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9af214;
    eax = 0x1u;
    edi = e.sr32(esp); esp += 4;
    e.w8(esi + 0x5cu, (u8)eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9af214:;
    eax = 0u;
    edi = e.sr32(esp); esp += 4;
    e.w8(esi + 0x5cu, (u8)eax);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_9af221:;
L_9af223:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9b1420 BSP_BotStateLandBegin_Steer: 631 lenh exe, ret 0x4
template <int PC, class E> CallRet l_9b1420(E& e, u32 ecx, u32 edx, u32 esp) {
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
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9b1cc4u); CallRet r = e.call(0x9b1300u, ecx, A, 3, RET_ST0, edx); e.popchk(0x9b1cc4u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_BotApproachLand_MinSpeed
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
    e.w32(eax + 0x2b4u, x0.u[0]);
    e.w8(eax + 0x2b0u, 0x1u);
    e.w32(eax + 0x2d8u, 0x1u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x9b55d0 BSP_BotStateFollow_DestructBody3: 20 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9b55d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcaed88u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    ecx = esi + 0x18u;
    e.sw32(esp + 0x10u, 0x0u);
    { e.retslot(esp - 4, 0x9b55fdu); CallRet r = e.call(0x6cdd70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b55fdu, 0); eax = r.eax; edx = r.edx; }   // BSP_FollowObserverMember_Destroy
    ecx = esi;
    e.sw32(esp + 0x10u, 0xffffffffu);
    { e.retslot(esp - 4, 0x9b560cu); CallRet r = e.call(0x7b45f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9b560cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LandSharedState_Destroy
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace ba
