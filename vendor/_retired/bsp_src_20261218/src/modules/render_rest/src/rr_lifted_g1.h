#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "rr_lift.h"
namespace rr {

// 0xa8bd20 BSP_DirectionalShadow_FitCascade: 1715 lenh exe, ret 0xc
template <int PC, class E> CallRet l_a8bd20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{}, x5{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x348u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ecx = e.r32(ebp + 0x30u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8bd34u); CallRet r = e.call(0xb6fc30u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa8bd34u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Camera_GetFovAspectProduct
    e.swf(esp + 0x10u, st32(s0));
    eax = e.r32(ebp + 0x30u);
    s0 = ld(e.rf(eax + 0x1c4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8bd60u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8bd60u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x48u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8bd7fu); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8bd7fu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x10u, st32(s0));
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x48u));
    x3 = X{{e.sr32(esp + 0x35cu), 0u, 0u, 0u}};
    s1 = s0;
    x0 = x2;
    s2 = ld(e.srf(esp + 0x35cu));
    x1 = x2;
    s3 = s2;
    e.sw32(esp + 0x230u, x3.u[0]);
    s1 = xmul<PC>(s1, s3);
    e.sw32(esp + 0x23cu, x3.u[0]);
    { double T = s2; s2 = s1; s1 = T; }
    e.sw32(esp + 0x248u, x3.u[0]);
    e.sw32(esp + 0x254u, x3.u[0]);
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x360u));
    x4 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    s3 = s2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x4.u[0]));
    s0 = xmul<PC>(s0, s3);
    e.sw32(esp + 0x228u, x0.u[0]);
    { double T = s2; s2 = s0; s0 = T; }
    e.sw32(esp + 0x24cu, x0.u[0]);
    e.sw32(esp + 0x234u, x4.u[0]);
    e.swf(esp + 0x48u, st32(s2));
    e.sw32(esp + 0x240u, x4.u[0]);
    s2 = ld(e.srf(esp + 0x10u));
    x3 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    s3 = s2;
    x0 = x2;
    s1 = xmul<PC>(s1, s3);
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x3.u[0]));
    { double T = s2; s2 = s1; s1 = T; }
    e.sw32(esp + 0x258u, x0.u[0]);
    e.sw32(esp + 0x264u, x3.u[0]);
    e.swf(esp + 0x10u, st32(s2));
    e.sw32(esp + 0x270u, x3.u[0]);
    x5 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, s1);
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x5.u[0]));
    e.sw32(esp + 0x22cu, x1.u[0]);
    e.sw32(esp + 0x238u, x1.u[0]);
    e.swf(esp + 0x5cu, st32(s0));
    x1 = x2;
    x4 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    x2 = X{{e.sr32(esp + 0x360u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x4.u[0]));
    e.sw32(esp + 0x244u, x5.u[0]);
    e.sw32(esp + 0x250u, x5.u[0]);
    e.sw32(esp + 0x25cu, x1.u[0]);
    e.sw32(esp + 0x260u, x2.u[0]);
    e.sw32(esp + 0x268u, x1.u[0]);
    e.sw32(esp + 0x26cu, x2.u[0]);
    e.sw32(esp + 0x274u, x4.u[0]);
    esi = e.r32(ebp + 0x30u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x278u, x2.u[0]);
    e.sw32(esp + 0x27cu, x0.u[0]);
    e.sw32(esp + 0x280u, x4.u[0]);
    e.sw32(esp + 0x284u, x2.u[0]);
    if (!zf) goto L_a8bef5;
    ecx = esi;
    { e.retslot(esp - 4, 0xa8bef5u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8bef5u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_a8bef5:;
    esi = (u32)(esi + 0xf0u);
    ecx = 0x10u;
    edi = esp + 0x194u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    esi = 0u;
    goto L_a8bf10;
L_a8bf10:;
    ecx = esp + 0x194u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + esi + 0x230u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8bf29u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8bf29u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.rf(eax));
    e.swf(esp + esi + 0x134u, st32(s0));
    esi = (u32)(esi + 0xcu);
    { u32 A = esi, B = (u32)(0x60u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + esi + 0x12cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + esi + 0x130u, st32(s0));
    if (cf) { e.tick(); goto L_a8bf10; }
    s0 = ld(e.srf(esp + 0x164u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x170u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x168u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x174u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x16cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x178u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x17cu)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x180u)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x184u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x188u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18cu)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x190u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = e.r64f(0xd7a348u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x134u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x140u)));
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x138u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x144u)));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x13cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x148u)));
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x14cu)));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x150u)));
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x154u)));
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x158u)));
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x50u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x15cu)));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x54u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x160u)));
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x40u, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x38u));
    x1 = X{{e.r32(ebp + 0x3cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    x4 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { double T = s1; s1 = s0; s0 = T; }
    x2 = x4;
    x3 = x0;
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(ebp + 0x38u));
    s1 = e.r64f(0xce4bd8u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(ebp + 0x3cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(ebp + 0x40u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0xc8u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0xccu, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0xd0u, st32(s0));
    if ((cf||zf)) goto L_a8c169;
    e.sw32(esp + 0x14u, x1.u[0]);
    goto L_a8c17b;
L_a8c169:;
    x5 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x5.u[0] = bitsf(fbits(x5.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x14u, x5.u[0]);
L_a8c17b:;
    x1 = X{{e.r32(ebp + 0x38u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8c18d;
    e.sw32(esp + 0x44u, x1.u[0]);
    goto L_a8c19f;
L_a8c18d:;
    x5 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x5.u[0] = bitsf(fbits(x5.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x44u, x5.u[0]);
L_a8c19f:;
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8c1b3;
    x2 = x0;
    x3 = x4;
L_a8c1b3:;
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x2.u[0]);
    e.w32(eax + 0x8u, x3.u[0]);
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd8u;
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa8c1deu); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa8c1deu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x58u, x0.u[0]);
    esi = esp + 0x134u;
    edi = 0x8u;
    goto L_a8c210;
L_a8c210:;
    ecx = esp + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8c224u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8c224u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.srf(esp + 0x68u));
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_a8c23e;
    e.sw32(esp + 0x34u, x0.u[0]);
L_a8c23e:;
    s1 = ld(e.srf(esp + 0x58u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a8c24e;
    e.sw32(esp + 0x58u, x0.u[0]);
L_a8c24e:;
    esi = (u32)(esi + 0xcu);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edi = R; (void)R; }
    if (!zf) { e.tick(); goto L_a8c210; }
    s0 = ld(e.srf(esp + 0x58u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = s0;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x34u));
    eax = esp + 0x194u;
    s3 = s2;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s1 = xsub<PC>(s1, s3);
    ecx = esp + 0xd8u;
    s3 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = xdiv<PC>(s3, s1);
    ecx = esp + 0x90u;
    e.sw32(esp + 0x19cu, x1.u[0]);
    e.sw32(esp + 0x1a0u, x0.u[0]);
    e.sw32(esp + 0x1a4u, x0.u[0]);
    e.sw32(esp + 0x1a8u, x0.u[0]);
    e.sw32(esp + 0x1acu, x0.u[0]);
    e.sw32(esp + 0x1b0u, x1.u[0]);
    e.sw32(esp + 0x1b4u, x0.u[0]);
    e.sw32(esp + 0x1b8u, x0.u[0]);
    e.sw32(esp + 0x1bcu, x0.u[0]);
    e.sw32(esp + 0x1c0u, x0.u[0]);
    e.sw32(esp + 0x1c8u, x0.u[0]);
    e.sw32(esp + 0x1ccu, x0.u[0]);
    e.sw32(esp + 0x1d0u, x0.u[0]);
    e.sw32(esp + 0x1d8u, x1.u[0]);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x1c4u, st32(s2));
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x1d4u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8c323u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8c323u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ebx = e.sr32(esp + 0x364u);
    x1 = X{{e.sr32(esp + 0xe0u), 0u, 0u, 0u}};
    x2 = X{{e.sr32(esp + 0xf0u), 0u, 0u, 0u}};
    x3 = X{{e.sr32(esp + 0x100u), 0u, 0u, 0u}};
    x0 = X{{e.sr32(esp + 0xd4u), 0u, 0u, 0u}};
    x4 = X{{e.sr32(esp + 0x110u), 0u, 0u, 0u}};
    edx = ebx;
    { u32 A = edx; u32 R = A << 6; edx = R; }
    esi = edx + ebp;
    e.w32(esi + 0x3b8u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0xe4u), 0u, 0u, 0u}};
    e.w32(esi + 0x3c8u, x2.u[0]);
    x2 = X{{e.sr32(esp + 0xf4u), 0u, 0u, 0u}};
    e.w32(esi + 0x3d8u, x3.u[0]);
    x3 = X{{e.sr32(esp + 0x104u), 0u, 0u, 0u}};
    e.w32(esi + 0x3acu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xd8u), 0u, 0u, 0u}};
    e.w32(esi + 0x3bcu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0xe8u), 0u, 0u, 0u}};
    e.w32(esi + 0x3ccu, x2.u[0]);
    x2 = X{{e.sr32(esp + 0xf8u), 0u, 0u, 0u}};
    e.w32(esi + 0x3dcu, x3.u[0]);
    x3 = X{{e.sr32(esp + 0x108u), 0u, 0u, 0u}};
    eax = ebx;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    e.w32(esi + 0x3b0u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xdcu), 0u, 0u, 0u}};
    e.w32(esi + 0x3c0u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0xecu), 0u, 0u, 0u}};
    e.w32(esi + 0x3d0u, x2.u[0]);
    x2 = X{{e.sr32(esp + 0xfcu), 0u, 0u, 0u}};
    e.w32(esi + 0x3e0u, x3.u[0]);
    x3 = X{{e.sr32(esp + 0x10cu), 0u, 0u, 0u}};
    eax = (u32)(eax + ebp);
    e.w32(esi + 0x3b4u, x0.u[0]);
    e.w32(esi + 0x3c4u, x1.u[0]);
    e.w32(esi + 0x3d4u, x2.u[0]);
    e.w32(esi + 0x3e4u, x3.u[0]);
    e.w32(esi + 0x3e8u, x4.u[0]);
    e.sw32(esp + 0x224u, eax);
    eax = (u32)(eax + 0x4acu);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x2.u[0]);
    e.w32(eax + 0xcu, x3.u[0]);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + ebx * 4 + 0x20u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8c472u); CallRet r = e.call(0xb6fec0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8c472u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetContextDepthScalePointer
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    edi = e.r32(ebp + 0x30u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(ebp + 0x38u)));
    e.sw32(esp + 0x18u, x1.u[0]);
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(ebp + 0x3cu)));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(ebp + 0x40u)));
    e.sw32(esp + 0x1cu, x1.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    if (!zf) goto L_a8c4b1;
    ecx = edi;
    { e.retslot(esp - 4, 0xa8c4b1u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8c4b1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_a8c4b1:;
    s0 = ld(e.rf(edi + 0x114u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, ld(e.rf(edi + 0x110u)));
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.rf(edi + 0x118u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x20u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(ebp + 0x4ecu));
    e.sw64f(esp + 0x4cu, s1);
    s0 = xmul<PC>(s0, s0);
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    x1 = X{{e.sr32(esp + 0x360u), 0u, 0u, 0u}};
    s0 = xdiv<PC>(e.sr64f(esp + 0x4cu), s0);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x35cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    e.sw32(esp + 0x14u, x1.u[0]);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x360u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x35cu));
    s3 = s2;
    s3 = xsub<PC>(s1, s3);
    s1 = xdiv<PC>(s1, s3);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = ld(e.srf(esp + 0x4cu));
    { double A = s4, B = s3; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s3 = s4;
    if (cf) goto L_a8c585;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s1 = xsub<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s2 = xadd<PC>(s2, e.r64f(0xd7a268u));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x34u, st32(s2));
    s3 = s2;
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x44u, st32(s2));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    goto L_a8c58d;
L_a8c585:;
    s1 = s2;
    s0 = s1;
L_a8c58d:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = 0.0;
    x2 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x34u));
    eax = 0u;
    e.sw32(esp + 0x194u, x1.u[0]);
    e.sw32(esp + 0x198u, x0.u[0]);
    e.sw32(esp + 0x19cu, x0.u[0]);
    e.sw32(esp + 0x1a0u, x0.u[0]);
    e.sw32(esp + 0x1a4u, x0.u[0]);
    e.sw32(esp + 0x1a8u, x1.u[0]);
    e.sw32(esp + 0x1acu, x0.u[0]);
    e.sw32(esp + 0x1b0u, x0.u[0]);
    e.sw32(esp + 0x1b4u, x0.u[0]);
    e.sw32(esp + 0x1b8u, x0.u[0]);
    e.sw32(esp + 0x1bcu, x1.u[0]);
    e.sw32(esp + 0x1c0u, x0.u[0]);
    e.sw32(esp + 0x1c4u, x0.u[0]);
    e.sw32(esp + 0x1c8u, x0.u[0]);
    e.sw32(esp + 0x1ccu, x2.u[0]);
    e.sw32(esp + 0x1d0u, x1.u[0]);
    ecx = eax + 0x8u;
L_a8c636:;
    s2 = ld(e.srf(esp + eax + 0x22cu));
    eax = (u32)(eax + 0xcu);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s3 = xmul<PC>(s3, s0);
    s4 = ld(e.srf(esp + eax + 0x21cu));
    e.swf(esp + 0x4cu, st32(s4));
    s4 = ld(e.srf(esp + eax + 0x224u));
    e.swf(esp + 0x10u, st32(s4));
    s4 = ld(e.srf(esp + 0x10u));
    s5 = s4;
    s5 = xmul<PC>(s5, s0);
    s6 = ld(e.srf(esp + 0x4cu));
    s7 = s6;
    s7 = xadd<PC>(s7, s3);
    s7 = xadd<PC>(s7, s5);
    s7 = xadd<PC>(s7, s0);
    e.swf(esp + 0x18u, st32(s7));
    s6 = xmul<PC>(s6, s0);
    s2 = xadd<PC>(s2, s6);
    { double T = s6; s6 = s2; s2 = T; }
    s5 = xadd<PC>(s5, s6);
    s5 = xadd<PC>(s5, s0);
    e.swf(esp + 0x1cu, st32(s5));
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    s2 = xadd<PC>(s2, s3);
    s2 = xadd<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    e.swf(esp + eax + 0x128u, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + eax + 0x12cu, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.swf(esp + eax + 0x130u, st32(s2));
    if (!zf) { e.tick(); goto L_a8c636; }
    s0 = s1;
    ecx = esp + 0x288u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x18u));
    edx = esp + 0x31cu;
    s1 = s0;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = xadd<PC>(s1, s0);
    ecx = esp + 0x19cu;
    s2 = ld(e.srf(esp + 0x148u));
    e.sw32(esp + 0x294u, x0.u[0]);
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x13cu)));
    e.sw32(esp + 0x298u, x0.u[0]);
    e.sw32(esp + 0x29cu, x0.u[0]);
    e.sw32(esp + 0x2a0u, x0.u[0]);
    e.swf(esp + 0x18u, st32(s2));
    e.sw32(esp + 0x2a8u, x0.u[0]);
    s2 = ld(e.srf(esp + 0x18u));
    e.sw32(esp + 0x2acu, x0.u[0]);
    s2 = xdiv<PC>(s1, s2);
    e.sw32(esp + 0x2b0u, x0.u[0]);
    e.sw32(esp + 0x2b4u, x0.u[0]);
    e.sw32(esp + 0x2bcu, x1.u[0]);
    e.sw32(esp + 0x2c0u, x0.u[0]);
    e.sw32(esp + 0x2c4u, x0.u[0]);
    e.sw32(esp + 0x2ccu, x0.u[0]);
    e.swf(esp + 0x290u, st32(s2));
    s2 = ld(e.srf(esp + 0x158u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x14cu)));
    e.swf(esp + 0x18u, st32(s2));
    s1 = xdiv<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x2a4u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s1;
    s3 = s0;
    s3 = xsub<PC>(s2, s3);
    s2 = xdiv<PC>(s2, s3);
    e.swf(esp + 0x2b8u, st32(s2));
    s2 = s0;
    s2 = xmul<PC>(s2, s1);
    { double T = s2; s2 = s0; s0 = T; }
    s1 = xsub<PC>(s2, s1);
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x2c8u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8c7b2u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8c7b2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = e.r32(ebp + 0x30u);
    { e.retslot(esp - 4, 0xa8c7bau); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8c7bau, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    s0 = ld(e.rf(ebp + 0x3cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(ebp + 0x38u));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(ebp + 0x40u));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(eax));
    s3 = ld(e.srf(esp + 0x4cu));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x20u));
    s4 = ld(e.srf(esp + 0x48u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.rf(eax + 0x4u));
    s3 = xmul<PC>(s3, s0);
    s4 = ld(e.rf(eax + 0x14u));
    s4 = xmul<PC>(s4, s1);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x24u));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x2cu, st32(s3));
    s3 = ld(e.rf(eax + 0x8u));
    s0 = xmul<PC>(s0, s3);
    s3 = ld(e.rf(eax + 0x18u));
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(eax + 0x28u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = ld(e.srf(esp + 0x30u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_a8c88e;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s0));
    goto L_a8c899;
L_a8c88e:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
L_a8c899:;
    s0 = ld(e.srf(esp + 0x28u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x14u));
    eax = esp + 0x288u;
    s2 = s1;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, s2);
    ecx = esp + 0x1d8u;
    { double T = s1; s1 = s0; s0 = T; }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2d0u;
    e.swf(esp + 0x20u, st32(s1));
    e.sw32(esp + 0x2dcu, x0.u[0]);
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x24u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x2d0u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x2d4u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x2d8u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8c906u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8c906u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x1e0u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8c91a;
    eax = 0x1u;
    goto L_a8c91c;
L_a8c91a:;
    eax = 0u;
L_a8c91c:;
    s0 = ld(e.srf(esp + 0x1e0u));
    x3 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s1 = s0;
    e.w8(ebx + ebp + 0x3a0u, (u8)eax);
    s1 = std::fabs(s1);
    e.sw32(esp + 0x88u, x3.u[0]);
    e.swf(esp + 0x10u, st32(s1));
    e.sw32(esp + 0x8cu, x0.u[0]);
    s1 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x90u, x0.u[0]);
    s2 = ld(e.rf(0xd7a23cu));
    e.sw32(esp + 0x94u, x0.u[0]);
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s1 = 1.0;
    e.sw32(esp + 0x98u, x0.u[0]);
    s0 = xdiv<PC>(s1, s0);
    e.sw32(esp + 0x9cu, x3.u[0]);
    e.sw32(esp + 0xa0u, x0.u[0]);
    e.sw32(esp + 0xa4u, x0.u[0]);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb0u, x3.u[0]);
    e.sw32(esp + 0xb4u, x0.u[0]);
    e.sw32(esp + 0xb8u, x0.u[0]);
    e.sw32(esp + 0xbcu, x0.u[0]);
    e.sw32(esp + 0xc0u, x0.u[0]);
    e.sw32(esp + 0xc4u, x3.u[0]);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1d4u)));
    if (cf) goto L_a8cfee;
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s1));
    e.sw32(esp + 0xd0u, x1.u[0]);
    s1 = s0;
    e.sw32(esp + 0xc8u, x0.u[0]);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1d8u)));
    e.sw32(esp + 0xccu, x0.u[0]);
    x1 = x3;
    x2 = x0;
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1dcu)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8ca5a;
    x4 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x4.u[0]);
    x4 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    goto L_a8ca71;
L_a8ca5a:;
    x4 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x5 = x4;
    x5.u[0] = bitsf(fbits(x5.u[0]) - fbits(e.sr32(esp + 0x2cu)));
    e.sw32(esp + 0x14u, x5.u[0]);
L_a8ca71:;
    x5 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    { float A = fbits(x5.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8ca84;
    e.sw32(esp + 0x44u, x5.u[0]);
    goto L_a8ca8e;
L_a8ca84:;
    x4.u[0] = bitsf(fbits(x4.u[0]) - fbits(x5.u[0]));
    e.sw32(esp + 0x44u, x4.u[0]);
L_a8ca8e:;
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8caa2;
    x1 = x0;
    x2 = x3;
L_a8caa2:;
    esp = (u32)(esp - 0xcu);
    eax = esp;
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    ecx = esp + 0xe4u;
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x2.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa8cacdu); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa8cacdu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x1e4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1e8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1ecu, x0.u[0]);
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1fcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x200u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x204u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0x208u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x210u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x214u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x218u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x21cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x3cu), 0u, 0u, 0u}};
    eax = esp + 0x1e4u;
    e.sw32(esp + 0x220u, x0.u[0]);
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2dcu;
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x320u;
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8cc08u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8cc08u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    edi = 0u;
    e.sw32(esp + 0x44u, 0x8u);
L_a8cc12:;
    s0 = ld(e.srf(esp + edi + 0x228u));
    edx = esp + 0x2d8u;
    e.swf(esp + edi + 0xd4u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + edi + 0x230u));
    eax = esp + 0x1cu;
    e.swf(esp + edi + 0xdcu, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + edi + 0x238u));
    ecx = esp + 0x68u;
    e.swf(esp + edi + 0xe4u, st32(s0));
    x0 = X{{e.sr32(esp + edi + 0xdcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x68u, x0.u[0]);
    x0 = X{{e.sr32(esp + edi + 0xe0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, x0.u[0]);
    x0 = X{{e.sr32(esp + edi + 0xe4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x70u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x74u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8cc8du); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8cc8du, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + edi + 0xd4u, st32(s1));
    s1 = ld(e.srf(esp + 0x64u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + edi + 0xd8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.swf(esp + edi + 0xdcu, st32(s0));
    s0 = ld(e.srf(esp + edi + 0xdcu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    x5 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x84u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8cd0c;
    x3 = X{{e.sr32(esp + 0x84u), 0u, 0u, 0u}};
    goto L_a8cd0f;
L_a8cd0c:;
    x3 = x5;
L_a8cd0f:;
    s1 = ld(e.srf(esp + edi + 0xd8u));
    e.sw32(esp + 0x34u, x3.u[0]);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    x4 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x80u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8cd40;
    x2 = X{{e.sr32(esp + 0x80u), 0u, 0u, 0u}};
    goto L_a8cd43;
L_a8cd40:;
    x2 = x4;
L_a8cd43:;
    s2 = ld(e.srf(esp + edi + 0xd4u));
    e.sw32(esp + 0x5cu, x2.u[0]);
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x7cu));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8cd6e;
    x1 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    goto L_a8cd71;
L_a8cd6e:;
    x1 = x0;
L_a8cd71:;
    s3 = ld(e.srf(esp + 0x78u));
    e.sw32(esp + 0x4cu, x1.u[0]);
    { double T = s3; s3 = s0; s0 = T; }
    e.sw32(esp + 0x7cu, x1.u[0]);
    { double A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    e.sw32(esp + 0x80u, x2.u[0]);
    e.sw32(esp + 0x84u, x3.u[0]);
    if ((cf||zf)) goto L_a8cda3;
    x2 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    goto L_a8cda6;
L_a8cda3:;
    x2 = x5;
L_a8cda6:;
    s2 = ld(e.srf(esp + 0x74u));
    e.sw32(esp + 0x58u, x2.u[0]);
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8cdc0;
    x1 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    goto L_a8cdc3;
L_a8cdc0:;
    x1 = x4;
L_a8cdc3:;
    s1 = ld(e.srf(esp + 0x70u));
    e.sw32(esp + 0x48u, x1.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8cddb;
    x0 = X{{e.sr32(esp + 0x70u), 0u, 0u, 0u}};
L_a8cddb:;
    edi = (u32)(edi + 0xcu);
    { u32 A = e.sr32(esp + 0x44u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x44u, R); (void)R; }
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x1.u[0]);
    e.sw32(esp + 0x78u, x2.u[0]);
    if (!zf) { e.tick(); goto L_a8cc12; }
    s0 = ld(e.srf(esp + 0x34u));
    esp = (u32)(esp - 0x18u);
    s1 = e.r64f(0xce7630u);
    ecx = esp + 0x14cu;
    s0 = xadd<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x14u, st32(s1));
    s0 = xsub<PC>(ld(e.srf(esp + 0x70u)), s0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x74u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xa8ce59u); CallRet r = e.call(0xb62a10u, ecx, A, 6, RET_EAX, edx); e.popchk(0xa8ce59u, 6); edx = r.edx; eax = r.eax; esp += 24; }   // BSP_Matrix_OrthoOffCenterLH
    { u8 A = e.r8(ebx + ebp + 0x3a0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0xd4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0xd8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xdcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0xe0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0xe4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0xe8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0xecu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0xf0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0xf4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0xf8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0xfcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x100u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x104u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x108u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x110u, x0.u[0]);
    if (!zf) goto L_a8da09;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x88u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    e.sw32(esp + 0x90u, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    e.sw32(esp + 0x9cu, x1.u[0]);
    e.sw32(esp + 0xa0u, x0.u[0]);
    e.sw32(esp + 0xa4u, x0.u[0]);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb0u, x1.u[0]);
    e.sw32(esp + 0xb4u, x0.u[0]);
    e.sw32(esp + 0xb8u, x0.u[0]);
    e.sw32(esp + 0xbcu, x0.u[0]);
    e.sw32(esp + 0xc0u, x0.u[0]);
    e.sw32(esp + 0xc4u, x1.u[0]);
    goto L_a8da09;
L_a8cfee:;
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    e.swf(esp + 0x60u, st32(s1));
    e.sw32(esp + 0x38u, x0.u[0]);
    s1 = s0;
    e.sw32(esp + 0x3cu, x0.u[0]);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1d8u)));
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    e.swf(esp + 0x64u, st32(s1));
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1dcu)));
    edi = 0u;
    e.sw32(esp + 0x4cu, 0x8u);
    e.swf(esp + 0x68u, st32(s0));
    goto L_a8d058;
L_a8d050:;
    x3 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_a8d058:;
    s0 = ld(e.srf(esp + edi + 0x228u));
    ecx = esp + 0x318u;
    e.swf(esp + edi + 0xd4u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + edi + 0x230u));
    edx = esp + 0x74u;
    e.swf(esp + edi + 0xdcu, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + edi + 0x238u));
    ecx = esp + 0x20u;
    e.swf(esp + edi + 0xe4u, st32(s0));
    x0 = X{{e.sr32(esp + edi + 0xdcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.sr32(esp + edi + 0xe0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.sr32(esp + edi + 0xe4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x3.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8d0cbu); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8d0cbu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x1cu, st32(s0));
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    s0 = ld(e.rf(eax + 0xcu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + edi + 0xd4u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + edi + 0xd8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + edi + 0xdcu, st32(s0));
    s0 = ld(e.srf(esp + edi + 0xdcu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    x5 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_a8d146;
    x3 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    goto L_a8d149;
L_a8d146:;
    x3 = x5;
L_a8d149:;
    s1 = ld(e.srf(esp + edi + 0xd8u));
    e.sw32(esp + 0x58u, x3.u[0]);
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x4 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_a8d176;
    x2 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    goto L_a8d179;
L_a8d176:;
    x2 = x4;
L_a8d179:;
    s2 = ld(e.srf(esp + edi + 0xd4u));
    e.sw32(esp + 0x44u, x2.u[0]);
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x38u));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x10u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if ((cf||zf)) goto L_a8d1a6;
    x1 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    goto L_a8d1a9;
L_a8d1a6:;
    x1 = x0;
L_a8d1a9:;
    s3 = ld(e.srf(esp + 0x30u));
    e.sw32(esp + 0x5cu, x1.u[0]);
    { double A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    e.sw32(esp + 0x38u, x1.u[0]);
    e.sw32(esp + 0x3cu, x2.u[0]);
    e.sw32(esp + 0x40u, x3.u[0]);
    if ((cf||zf)) goto L_a8d1d3;
    x2 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    goto L_a8d1d6;
L_a8d1d3:;
    x2 = x5;
L_a8d1d6:;
    s2 = ld(e.srf(esp + 0x2cu));
    e.sw32(esp + 0x34u, x2.u[0]);
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d1ee;
    x1 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    goto L_a8d1f1;
L_a8d1ee:;
    x1 = x4;
L_a8d1f1:;
    s1 = ld(e.srf(esp + 0x28u));
    e.sw32(esp + 0x14u, x1.u[0]);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d207;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_a8d207:;
    edi = (u32)(edi + 0xcu);
    { u32 A = e.sr32(esp + 0x4cu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x4cu, R); (void)R; }
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x1.u[0]);
    e.sw32(esp + 0x30u, x2.u[0]);
    if (!zf) { e.tick(); goto L_a8d050; }
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xc8u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0xccu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0xd0u, st32(s0));
    s0 = ld(e.srf(esp + 0x134u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x140u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x138u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x144u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x13cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x148u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x14cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x150u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x154u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x158u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x15cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x160u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = e.r64f(0xd7a348u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.srf(esp + 0x170u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x164u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x168u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x174u)));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x16cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x178u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x17cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x180u)));
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x184u)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x188u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x18cu)));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x190u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x3cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = ld(e.srf(esp + 0x30u));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x10u)));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_a8d469;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    goto L_a8d474;
L_a8d469:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
L_a8d474:;
    s0 = ld(e.srf(esp + 0x28u));
    esp = (u32)(esp - 0xcu);
    s1 = ld(e.srf(esp + 0x1cu));
    eax = esp;
    s2 = s1;
    edx = esp + 0x6cu;
    s0 = xmul<PC>(s0, s2);
    ecx = esp + 0x140u;
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.wf(eax + 0x8u, st32(s0));
    eax = esp + 0xd4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa8d4c9u); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa8d4c9u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x1e4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1e8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1ecu, x0.u[0]);
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1f8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1fcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x200u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x204u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0x208u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x210u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x214u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x218u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x21cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x220u, x0.u[0]);
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    edi = esp + 0xd8u;
    e.sw32(esp + 0x5cu, 0x8u);
    goto L_a8d602;
L_a8d600:;
L_a8d602:;
    x0 = X{{e.r32(edi - 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(edi), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.r32(edi + 0x4u), 0u, 0u, 0u}};
    ecx = esp + 0x1e4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x74u;
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x2cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8d646u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8d646u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = 1.0;
    s2 = s1;
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.wf(edi - 0x4u, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s2 = xmul<PC>(s2, s1);
    e.wf(edi, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.wf(edi + 0x4u, st32(s1));
    s1 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    x5 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x10u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_a8d6b4;
    x4 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    goto L_a8d6b7;
L_a8d6b4:;
    x4 = x5;
L_a8d6b7:;
    s2 = ld(e.rf(edi));
    e.sw32(esp + 0x14u, x4.u[0]);
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x2cu));
    x3 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x10u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if ((cf||zf)) goto L_a8d6df;
    x2 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    goto L_a8d6e2;
L_a8d6df:;
    x2 = x3;
L_a8d6e2:;
    s3 = ld(e.rf(edi - 0x4u));
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s4 = ld(e.srf(esp + 0x10u));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s3 = s4;
    if ((cf||zf)) goto L_a8d705;
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    goto L_a8d708;
L_a8d705:;
    x1 = x0;
L_a8d708:;
    s4 = ld(e.srf(esp + 0x40u));
    e.sw32(esp + 0x28u, x1.u[0]);
    { double A = s4, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s3;
    e.sw32(esp + 0x2cu, x2.u[0]);
    e.sw32(esp + 0x30u, x4.u[0]);
    if ((cf||zf)) goto L_a8d72c;
    x2 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    goto L_a8d72f;
L_a8d72c:;
    x2 = x5;
L_a8d72f:;
    s3 = ld(e.srf(esp + 0x3cu));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d741;
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    goto L_a8d744;
L_a8d741:;
    x1 = x3;
L_a8d744:;
    s2 = ld(e.srf(esp + 0x38u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d754;
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
L_a8d754:;
    s1 = ld(e.rf(edi + 0x4u));
    e.sw32(esp + 0x38u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s1));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s1 = ld(e.rf(edi - 0x4u));
    e.sw32(esp + 0x3cu, x1.u[0]);
    s2 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x40u, x2.u[0]);
    s3 = s2;
    s1 = xdiv<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x34u, st32(s2));
    s2 = 0.0;
    s3 = ld(e.srf(esp + 0x34u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d798;
    x1 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    goto L_a8d7a1;
L_a8d798:;
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x34u)));
L_a8d7a1:;
    e.sw32(esp + 0x4cu, x1.u[0]);
    s3 = ld(e.srf(esp + 0x4cu));
    s4 = ld(e.srf(esp + 0x58u));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a8d7bb;
    e.sw32(esp + 0x58u, x1.u[0]);
L_a8d7bb:;
    s3 = ld(e.rf(edi));
    s1 = xdiv<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x34u, st32(s2));
    s2 = ld(e.srf(esp + 0x34u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d7d7;
    x1 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    goto L_a8d7e0;
L_a8d7d7:;
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x34u)));
L_a8d7e0:;
    e.sw32(esp + 0x48u, x1.u[0]);
    s1 = ld(e.srf(esp + 0x48u));
    s2 = ld(e.srf(esp + 0x44u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_a8d7fa;
    e.sw32(esp + 0x44u, x1.u[0]);
L_a8d7fa:;
    edi = (u32)(edi + 0xcu);
    { u32 A = e.sr32(esp + 0x5cu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x5cu, R); (void)R; }
    if (!zf) { e.tick(); goto L_a8d600; }
    { u8 A = e.r8(ebx + ebp + 0x3a0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s1 = ld(e.srf(esp + 0x58u));
    s1 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    if (zf) goto L_a8d864;
    s1 = e.r64f(0xd7a318u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d83e;
    x1 = X{{e.r32(0xd7a23cu), 0u, 0u, 0u}};
    goto L_a8d841;
L_a8d83e:;
    x1 = x4;
L_a8d841:;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x1.u[0]));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x10u, x4.u[0]);
    e.sw32(esp + 0x88u, x1.u[0]);
    goto L_a8d8b3;
L_a8d864:;
    s0 = xmul<PC>(s0, e.r64f(0xceff98u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = e.r64f(0xd7a318u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8d888;
    x0 = X{{e.r32(0xd7a23cu), 0u, 0u, 0u}};
    goto L_a8d88e;
L_a8d888:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_a8d88e:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x2.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
L_a8d8b3:;
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x14u));
    x2 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    s2 = s1;
    e.sw32(esp + 0xd4u, x2.u[0]);
    s2 = xsub<PC>(s0, s2);
    x2 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    e.sw32(esp + 0xc4u, x1.u[0]);
    e.sw32(esp + 0xb0u, x1.u[0]);
    s0 = xdiv<PC>(s0, s2);
    e.sw32(esp + 0x9cu, x1.u[0]);
    e.sw32(esp + 0xe8u, x2.u[0]);
    e.sw32(esp + 0x100u, x1.u[0]);
    e.sw32(esp + 0xc0u, x0.u[0]);
    e.sw32(esp + 0xbcu, x0.u[0]);
    e.sw32(esp + 0xb8u, x0.u[0]);
    e.sw32(esp + 0xb4u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xa4u, x0.u[0]);
    e.sw32(esp + 0xa0u, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x90u, x0.u[0]);
    e.sw32(esp + 0x8cu, x0.u[0]);
    e.sw32(esp + 0xd8u, x0.u[0]);
    e.sw32(esp + 0xdcu, x0.u[0]);
    e.sw32(esp + 0xe0u, x0.u[0]);
    e.sw32(esp + 0xe4u, x0.u[0]);
    e.sw32(esp + 0xecu, x0.u[0]);
    e.sw32(esp + 0xf0u, x0.u[0]);
    e.sw32(esp + 0xf4u, x0.u[0]);
    e.sw32(esp + 0xf8u, x0.u[0]);
    e.sw32(esp + 0x104u, x0.u[0]);
    e.sw32(esp + 0x108u, x0.u[0]);
    e.sw32(esp + 0x110u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    x2 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s0 = -s0;
    e.sw32(esp + 0xfcu, x2.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x310u, st32(s0));
    x1 = X{{e.sr32(esp + 0x310u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10cu, x1.u[0]);
L_a8da09:;
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x138u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8da25u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8da25u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0xd4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0xd8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xdcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0xe0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0xe4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0xe8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0xecu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0xf0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0xf4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0xf8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0xfcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x100u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x104u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x108u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x3cu), 0u, 0u, 0u}};
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x138u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1ecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2e4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x298u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x30u);
    edx = esp + 0x1acu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x244u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x130u, x0.u[0]);
    { e.retslot(esp - 4, 0xa8db4cu); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8db4cu, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8db53u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8db53u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8db5au); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8db5au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8db61u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8db61u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8db68u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8db68u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x44u, st32(s0));
    ecx = esi + 0x44u;
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(ecx + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(ecx + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(ecx + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(ecx + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(ecx + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    edx = esi + 0x244u;
    e.wf(ecx + 0x20u, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(ecx + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(ecx + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(ecx + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(ecx + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(ecx + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(ecx + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    eax = esp + 0x22cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.wf(ecx + 0x3cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8dbdeu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8dbdeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x144u, st32(s0));
    ecx = ebx + 0x4bu;
    s0 = ld(e.rf(eax + 0x4u));
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    e.wf(esi + 0x148u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x14cu, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(esi + 0x150u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(esi + 0x154u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(esi + 0x158u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(esi + 0x15cu, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(esi + 0x160u, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(esi + 0x164u, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(esi + 0x168u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(esi + 0x16cu, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(esi + 0x170u, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(esi + 0x174u, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(esi + 0x178u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(esi + 0x17cu, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    eax = e.sr32(esp + 0x224u);
    e.wf(esi + 0x180u, st32(s0));
    s0 = ld(e.rf(eax + 0x4acu));
    e.wf(esi + 0x14cu, st32(s0));
    s0 = ld(e.rf(ecx + ebp));
    e.wf(esi + 0x15cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4b4u));
    e.wf(esi + 0x16cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4b8u));
    e.wf(esi + 0x17cu, st32(s0));
    ecx = e.r32(ebp + 0x30u);
    { e.retslot(esp - 4, 0xa8dcafu); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8dcafu, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    ecx = e.r32(ebp + ebx * 4 + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8dcb9u); CallRet r = e.call(0xb71490u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8dcb9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewMatrix
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x22cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1ecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x140u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x298u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2ecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1acu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8dcf5u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8dcf5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8dcfcu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8dcfcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8dd03u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8dd03u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = e.r32(ebp + ebx * 4 + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8dd0du); CallRet r = e.call(0xb6fd60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8dd0du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetProjectionMatrix
    s0 = ld(e.rf(ebp + 0x8u));
    edx = e.r32(ebp + ebx * 4 + 0x20u);
    edi = e.sr32(esp); esp += 4;
    e.wf(edx + 0x178u, st32(s0));
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x348u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xa8fcf0 SystemShadowMap_GetDepthTexture: 9 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a8fcf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(0xf8bbf0u);
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8fd08;
    { u8 A = e.r8(eax + 0xdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8fd08;
    ecx = eax;
    { e.ret_esp(esp + 4u); return e.call(0xa8fdb0u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp SystemShadowTarget_GetDepthTexture
L_a8fd08:;
    eax = e.r32(ecx + 0x384u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xadc5f0 BSP_TerrainBlockU16_Sample: 20 lenh exe, ret 0xc
template <int PC, class E> CallRet l_adc5f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x38u);
    eax = eax * e.sr32(esp + 0xcu);
    eax = (u32)(eax + e.sr32(esp + 0x8u));
    edx = e.r32(ecx + 0x40u);
    eax = (u32)e.r16(edx + eax * 2);
    { u16 A = (u16)eax, B = (u16)(0xffffu); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_adc61c;
    eax = e.sr32(esp + 0x4u);
    x0 = X{{e.r32(0xd7a240u), 0u, 0u, 0u}};
    e.w32(eax, x0.u[0]);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_adc61c:;
    s0 = ld(e.rf(ecx + 0x34u));
    edx = (u32)(u16)eax;
    eax = e.sr32(esp + 0x4u);
    e.sw32(esp + 0xcu, edx);
    s1 = (double)(i32)e.sr32(esp + 0xcu);
    s0 = xmul<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(ecx + 0x2cu)));
    e.wf(eax, st32(s0));
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xad7a30 BSP_FoliageSystem_RenderForCamera_Provisional: 82 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ad7a30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb9588u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x20u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = ecx;
    if (zf) goto L_ad7b3d;
    ecx = e.r32(esi + 0xa4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7ab9;
    { u32 V = 0xd5d224u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7a70u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xad7a70u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x48u);
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7a8au); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7a8au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0xa4u, eax);
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_ad7b1b;
    ecx = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad7ab0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7ab0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7ab7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7ab7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_ad7b1b;
L_ad7ab9:;
    edx = e.r32(0xf8c210u);
    s0 = ld(e.rf(edx + 0x8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad7acdu); CallRet r = e.call(0xb40820u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad7acdu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_MaterialEffect_SetIndexedFloatBits
    eax = e.r32(0xf8c210u);
    s0 = ld(e.rf(eax + 0x8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0xa4u);
    e.swf(esp, st32(s0));
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad7ae6u); CallRet r = e.call(0xb40820u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad7ae6u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_MaterialEffect_SetIndexedFloatBits
    ecx = e.r32(0xf8c210u);
    s0 = ld(e.rf(ecx + 0x8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    ecx = e.r32(esi + 0xa4u);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad7b0eu); CallRet r = e.call(0xb40820u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad7b0eu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_MaterialEffect_SetIndexedFloatBits
    ecx = e.r32(esi + 0xa4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7b1bu); CallRet r = e.call(0xb400c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7b1bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MaterialEffect_SetByte13C
L_ad7b1b:;
    { u8 A = e.r8(esi + 0x6u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_ad7b2b;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7b29u); CallRet r = e.call(0xad7360u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7b29u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FoliageSystem_RenderGroups_Provisional
    goto L_ad7b30;
L_ad7b2b:;
    { e.retslot(esp - 4, 0xad7b30u); CallRet r = e.call(0xad7440u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7b30u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowOwner_DispatchEntryPass
L_ad7b30:;
    { u8 A = e.r8(esi + 0x5u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7b3d;
    ecx = esi;
    { e.retslot(esp - 4, 0xad7b3du); CallRet r = e.call(0xad72a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7b3du, 0); eax = r.eax; edx = r.edx; }   // BSP_FoliageSystem_DebugDraw_Provisional
L_ad7b3d:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xada240 BSP_TerrainHeightField_SegmentHit: 139 lenh exe, ret 0xc
template <int PC, class E> CallRet l_ada240(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x30u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x40u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xada24fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada24fu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xada256u); CallRet r = e.call(0xb6e0d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada256u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_GetInverseWorldMatrix
    edi = e.sr32(esp + 0x40u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xada267u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xada267u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    edx = e.r32(esi);
    eax = e.r32(edx + 0x40u);
    ecx = esi;
    { e.retslot(esp - 4, 0xada270u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada270u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0xada277u); CallRet r = e.call(0xb6e0d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada277u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_GetInverseWorldMatrix
    ebx = e.sr32(esp + 0x44u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xada288u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xada288u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.srf(esp + 0x18u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x40u, st32(s2));
    s2 = ld(e.srf(esp + 0x40u));
    s2 = std::fabs(s2);
    e.swf(esp + 0x40u, st32(s2));
    s2 = ld(e.srf(esp + 0x40u));
    s3 = ld(e.rf(0xd7a23cu));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    s3 = ld(e.srf(esp + 0x20u));
    s4 = ld(e.srf(esp + 0x14u));
    if ((cf||zf)) goto L_ada2fc;
    s5 = s3;
    s5 = xsub<PC>(s5, s4);
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.srf(esp + 0x40u));
    s5 = std::fabs(s5);
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.srf(esp + 0x40u));
    { double T = s5; s5 = s2; s2 = T; }
    { double A = s5, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s4;
    if ((cf||zf)) goto L_ada2fe;
    edx = e.sr32(esp + 0x48u);
    s0 = s3;
    s1 = s2;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = s1;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xada2f3u); CallRet r = e.call(0xaecc40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xada2f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // vsub_vertical_00aecc40
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_ada2fc:;
    s2 = s4;
L_ada2fe:;
    s4 = ld(e.rf(esi + 0x80u));
    eax = esp + 0x24u;
    e.swf(esp + 0x40u, st32(s4));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s4 = ld(e.srf(esp + 0x44u));
    ecx = esp + 0x10u;
    s5 = s4;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(s0, s5);
    edx = esp + 0x20u;
    { double T = s4; s4 = s0; s0 = T; }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x88u;
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.rf(esi + 0x84u));
    e.swf(esp + 0x4cu, st32(s4));
    s4 = ld(e.srf(esp + 0x4cu));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x2cu, st32(s4));
    { double T = s3; s3 = s1; s1 = T; }
    s0 = xsub<PC>(s3, s0);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xada358u); CallRet r = e.call(0xaea2b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xada358u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_TerrainQuadtree_RayWalk
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ada3c1;
    s0 = ld(e.rf(esi + 0x80u));
    edi = e.sr32(esp + 0x48u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(edi + 0x4u, x0.u[0]);
    ecx = esi;
    e.wf(edi, st32(s0));
    s0 = ld(e.rf(esi + 0x84u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.wf(edi + 0x8u, st32(s0));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x40u);
    { e.retslot(esp - 4, 0xada38fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada38fu, 0); eax = r.eax; edx = r.edx; }   // 
    esi = eax;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ada39e;
    ecx = esi;
    { e.retslot(esp - 4, 0xada39eu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada39eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ada39e:;
    esi = (u32)(esi + 0xf0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xada3b1u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xada3b1u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.rf(eax));
    e.wf(edi, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(edi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edi + 0x8u, st32(s0));
L_ada3c1:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)ebx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x922c80 BSP_Entity_IsSurfaceTarget: 120 lenh exe, ret 0x0
template <int PC, class E> CallRet l_922c80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)edx);
    if (zf) goto L_922db1;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_922db1;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922ca2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x922ca2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_922db1;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922cb5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x922cb5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_922db1;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922cc8u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x922cc8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_922d14;
    { e.retslot(esp - 4, 0x922cd3u); CallRet r = e.call(0x922b70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x922cd3u, 0); eax = r.eax; edx = r.edx; }   // BSP_Entity_CastToSubmarine
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_922d0e;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x922cdfu); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x922cdfu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    ecx = esi;
    edi = eax;
    { e.retslot(esp - 4, 0x922ce8u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x922ce8u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    s0 = ld(e.rf(eax + 0x4u));
    s1 = ld(e.rf(edi + 0x49cu));
    edi = e.sr32(esp); esp += 4;
    s1 = -s1;
    s1 = xmul<PC>(s1, e.r64f(0xd7a348u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_922db1;
L_922d0e:;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_922d14:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x45u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922d1du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x922d1du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_922d0e; }
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x46u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922d2cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x922d2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_922d0e; }
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = 0x1cu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922d3bu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x922d3bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_922d0e; }
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x18ecu);
    eax = e.r32(eax + ecx * 4 + 0x21a4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922d59u); CallRet r = e.call(0x8ddf90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x922d59u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SzurkeNyil_ContainsUnit
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_922d0e; }
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_922db1;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x5cu);
    { u32 V = 0x35u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x922d6cu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x922d6cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esi;
    if (zf) goto L_922d95;
    { e.retslot(esp - 4, 0x922d77u); CallRet r = e.call(0x427eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x922d77u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldPositionRefreshed
    s0 = e.r64f(0xce3938u);
    s1 = ld(e.rf(eax + 0x4u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_922d8f;
    esi = e.sr32(esp); esp += 4;
    eax = 0x1u;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_922d8f:;
    esi = e.sr32(esp); esp += 4;
    eax = 0u;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_922d95:;
    { e.retslot(esp - 4, 0x922d9au); CallRet r = e.call(0x922b90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x922d9au, 0); eax = r.eax; edx = r.edx; }   // BSP_Entity_CastToLandFort
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_922db1;
    ecx = e.r32(eax + 0x538u);
    { u32 A = e.r32(ecx + 0x178u), B = (u32)(0x1bu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_922d0e; }
L_922db1:;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xada900 BSP_TerrainHeightField_HeightAt: 41 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ada900(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = ld(e.rf(esi + 0x1cu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s1 = 1.0;
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s0));
    if (!zf) goto L_ada922;
    ecx = edi;
    { e.retslot(esp - 4, 0xada922u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada922u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ada922:;
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x120u)));
    edi = e.r32(esi + 0x2cu);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x80u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0xcu, st32(s0));
    if (!zf) goto L_ada94a;
    ecx = edi;
    { e.retslot(esp - 4, 0xada94au); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada94au, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ada94a:;
    s0 = ld(e.srf(esp + 0x18u));
    eax = e.r32(esi);
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x128u)));
    edx = e.r32(eax + 0x48u);
    esp = (u32)(esp - 0x8u);
    ecx = esi;
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x84u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xada97du); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xada97du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xad7360 BSP_FoliageSystem_RenderGroups_Provisional: 80 lenh exe, ret 0x4
template <int PC, class E> CallRet l_ad7360(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x10u);
    eax = e.r32(ebp + 0x198u);
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, ecx);
    if (zf) goto L_ad73dc;
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad73dc;
    esi = e.r32(ecx + 0x68u);
    { u32 A = esi, B = (u32)(e.r32(ecx + 0x6cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = ecx + 0x64u;
    if ((cf||zf)) goto L_ad7390;
    { e.retslot(esp - 4, 0xad738du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad738du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = ecx;
L_ad7390:;
    ebx = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ad739d;
    { e.retslot(esp - 4, 0xad739du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad739du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad739d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad73a5;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad73aa;
L_ad73a5:;
    { e.retslot(esp - 4, 0xad73aau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad73aau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad73aa:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad73d8;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad73b7;
    { e.retslot(esp - 4, 0xad73b7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad73b7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad73b7:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad73c1;
    { e.retslot(esp - 4, 0xad73c1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad73c1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad73c1:;
    ecx = e.r32(esi);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad73c9u); CallRet r = e.call(0xae4cf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad73c9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_BushGroup_Render_Provisional
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad73d3;
    { e.retslot(esp - 4, 0xad73d3u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad73d3u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad73d3:;
    esi = (u32)(esi + 0x4u);
    e.tick(); goto L_ad7390;
L_ad73d8:;
    ecx = e.sr32(esp + 0x10u);
L_ad73dc:;
    edi = e.r32(ecx + 0x58u);
    { u32 A = edi, B = (u32)(e.r32(ecx + 0x5cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    esi = ecx + 0x54u;
    if ((cf||zf)) goto L_ad73f0;
    { e.retslot(esp - 4, 0xad73ecu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad73ecu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad73f0:;
    ebx = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ad73fd;
    { e.retslot(esp - 4, 0xad73fdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad73fdu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad73fd:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7405;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad740a;
L_ad7405:;
    { e.retslot(esp - 4, 0xad740au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad740au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad740a:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7437;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7417;
    { e.retslot(esp - 4, 0xad7417u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7417u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7417:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7421;
    { e.retslot(esp - 4, 0xad7421u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7421u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7421:;
    ecx = e.r32(edi);
    { e.retslot(esp - 4, 0xad7428u); CallRet r = e.call(0xae1c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7428u, 0); eax = r.eax; edx = r.edx; }   // BSP_Shadow_ClearNodeArray
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7432;
    { e.retslot(esp - 4, 0xad7432u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7432u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7432:;
    edi = (u32)(edi + 0x4u);
    e.tick(); goto L_ad73f0;
L_ad7437:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xab8530 BSP_TextContext_EnsureDrawSections: 208 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ab8530(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb7f59u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    esi = ecx;
    e.sw32(esp + 0xcu, ebx);
    { u32 A = e.r32(esi + 0x188u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_ab86cb;
    ecx = 0x184u;
    { e.retslot(esp - 4, 0xab856au); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab856au, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    edi = eax;
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, ebx);
    if (zf) goto L_ab85a2;
    { u32 V = 0xd15ec4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab8586u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xab8586u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x18u;
    ebx = 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x2cu, 0x1u);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab85a0u); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab85a0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    goto L_ab85a4;
L_ab85a2:;
    eax = 0u;
L_ab85a4:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x188u, eax);
    e.sw32(esp + 0x28u, edi);
    if (zf) goto L_ab85d5;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ab85d5;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xab85ceu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab85ceu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xab85d5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xab85d5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ab85d5:;
    eax = e.r32(esi + 0x188u);
    e.w32(eax + 0x138u, (u32)(e.r32(eax + 0x138u) & 0xfffffffcu));
    ecx = 0xbcu;
    { e.retslot(esp - 4, 0xab85ecu); CallRet r = e.call(0xb73b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab85ecu, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_AllocationContextEntry
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0x3u);
    if (zf) goto L_ab8607;
    ecx = eax;
    { e.retslot(esp - 4, 0xab8603u); CallRet r = e.call(0xb73d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab8603u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_Construct
    ebx = eax;
    goto L_ab8609;
L_ab8607:;
    ebx = 0u;
L_ab8609:;
    s0 = ld(e.rf(0xd7a260u));
    ecx = e.r32(esi + 0x188u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x30u, edi);
    e.swf(esp, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xab862bu); CallRet r = e.call(0xb75170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xab862bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GeneratedModel_SetGeometry
    { e.retslot(esp - 4, 0xab8630u); CallRet r = e.call(0x533fa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab8630u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Create
    edi = eax;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab863au); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab863au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    { u32 V = 0xd5c25cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab8648u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xab8648u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x18u;
    e.sw32(esp + 0x28u, 0x4u);
    { e.retslot(esp - 4, 0xab8659u); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab8659u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ebp = eax;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0xffffffffu);
    if (zf) goto L_ab8682;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xab867bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab867bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xab8682u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xab8682u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ab8682:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab868au); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab868au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab8694u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xab8694u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab86a0;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xab86a0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab86a0u, 0); eax = r.eax; edx = r.edx; }   // 
L_ab86a0:;
    edi = e.r32(0xce2220u);
    ecx = ebp + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab86acu); CallRet r = e.call(edi, ecx, A, 1, RET_EAX, edx); e.popchk(0xab86acu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab86b9;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xab86b9u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab86b9u, 0); eax = r.eax; edx = r.edx; }   // 
L_ab86b9:;
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab86bfu); CallRet r = e.call(edi, ecx, A, 1, RET_EAX, edx); e.popchk(0xab86bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab86cb;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xab86cbu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab86cbu, 0); eax = r.eax; edx = r.edx; }   // 
L_ab86cb:;
    ecx = e.r32(esi + 0x4cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ab87b9;
    { e.retslot(esp - 4, 0xab86dbu); CallRet r = e.call(0xb74650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab86dbu, 0); edx = r.edx; eax = r.eax; }   // BSP_GeneratedModel_HasGeometry
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ab8787;
    ecx = e.r32(esi + 0x4cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab86edu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab86edu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ebx = eax;
    ecx = ebx;
    { e.retslot(esp - 4, 0xab86f6u); CallRet r = e.call(0xb72b40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab86f6u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_GetCount58
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab8787;
    { e.retslot(esp - 4, 0xab8703u); CallRet r = e.call(0x533fa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab8703u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Create
    edi = eax;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab870du); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab870du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    { u32 V = 0xd5c25cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab871bu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xab871bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x18u;
    e.sw32(esp + 0x28u, 0x5u);
    { e.retslot(esp - 4, 0xab872cu); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab872cu, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ebx = eax;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, 0xffffffffu);
    if (zf) goto L_ab8755;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xab874eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab874eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xab8755u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xab8755u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ab8755:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab875du); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab875du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    ebp = e.r32(0xce2220u);
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab8769u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xab8769u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab8775;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xab8775u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab8775u, 0); eax = r.eax; edx = r.edx; }   // 
L_ab8775:;
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab877bu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xab877bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab8787;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xab8787u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab8787u, 0); eax = r.eax; edx = r.edx; }   // 
L_ab8787:;
    { u8 A = e.r8(esi + 0x15cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ab8795;
    eax = e.r32(esi + 0x4cu);
    goto L_ab8797;
L_ab8795:;
    eax = 0u;
L_ab8797:;
    ecx = e.r32(esi + 0x188u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab87a3u); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab87a3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
    { u8 A = e.r8(esi + 0x15cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab87b9;
    ecx = e.r32(esi + 0x188u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab87b9u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab87b9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
L_ab87b9:;
    ecx = e.sr32(esp + 0x20u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8eac80 BSP_PowerUpManager_BindPendingFlights: 83 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8eac80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 A = e.r32(esi + 0x144u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_8ead98;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, ecx);
    goto L_8eaca4;
L_8eaca0:;
    ecx = e.sr32(esp + 0x10u);
L_8eaca4:;
    eax = e.r32(esi + 0x140u);
    eax = (u32)e.r16(ecx + eax + 0x8u);
    eax = (u32)(u16)eax;
    { u32 A = eax, B = (u32)(e.r32(0xf89a10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_8eacc8;
    eax = (u32)(eax - e.r32(0xf89a0cu));
    edx = e.r32(0xf89a54u);
    goto L_8eacd4;
L_8eacc8:;
    eax = (u32)(eax - e.r32(0xf89a60u));
    edx = e.r32(0xf89aa8u);
L_8eacd4:;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    edi = e.r32(eax + edx + 0xcu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ead80;
    eax = e.r32(esi + 0x140u);
    ebx = e.r32(eax + ecx);
    eax = (u32)(eax + ecx);
    ecx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x14u, ecx);
    edx = esi;
    ecx = edi;
    { e.retslot(esp - 4, 0x8eacfeu); CallRet r = e.call(0x694a60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8eacfeu, 0); eax = r.eax; edx = r.edx; }   // BSP_Observer_RegisterPair
    edx = esp + 0x14u;
    eax = ebx + ebx * 2;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + eax * 4 + 0x14cu;
    e.w32(edi + 0x30cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ead18u); CallRet r = e.call(0x617030u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8ead18u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // STL_Map_Subscript_00617030
    e.w32(eax + 0x4u, edi);
    edx = e.r32(esi + 0x144u);
    edx = (u32)(edx - 0x1u);
    { u32 A = ebp, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ecx = ebp;
    if ((sf==of)) goto L_8ead5d;
    edx = e.sr32(esp + 0x10u);
    edi = edi;
L_8ead30:;
    eax = e.r32(esi + 0x140u);
    edi = e.r32(eax + edx + 0xcu);
    eax = (u32)(eax + edx);
    e.w32(eax, edi);
    edi = e.r32(eax + 0x10u);
    e.w32(eax + 0x4u, edi);
    edi = e.r32(eax + 0x14u);
    e.w32(eax + 0x8u, edi);
    eax = e.r32(esi + 0x144u);
    ecx = (u32)(ecx + 0x1u);
    eax = (u32)(eax - 0x1u);
    edx = (u32)(edx + 0xcu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8ead30; }
L_8ead5d:;
    e.w32(esi + 0x144u, (u32)(e.r32(esi + 0x144u) + 0xffffffffu));
    eax = e.r32(0xe198c4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8ead8a;
    ecx = e.r32(eax + 0xc0u);
    { u8 A = e.r8(ecx + 0x5u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ead8a;
    { e.retslot(esp - 4, 0x8ead7eu); CallRet r = e.call(0x61b0f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ead7eu, 0); eax = r.eax; edx = r.edx; }   // BSP_HudPowerupManagerScreen_RebuildLists
    goto L_8ead8a;
L_8ead80:;
    ebp = (u32)(ebp + 0x1u);
    ecx = (u32)(ecx + 0xcu);
    e.sw32(esp + 0x10u, ecx);
L_8ead8a:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x144u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_8eaca0; }
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_8ead98:;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa8ae50 BSP_ShadowFrameJob_Execute: 13 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a8ae50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    ecx = esi;
    { e.retslot(esp - 4, 0xa8ae5cu); CallRet r = e.call(0xb1bf30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8ae5cu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowCommand_GetContext
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0xa8ae64u); CallRet r = e.call(0xb1bf20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8ae64u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowCommand_GetScene
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8ae6bu); CallRet r = e.call(0xb72190u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8ae6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Scene_TraverseVisibleNodes
    ecx = esi;
    { e.retslot(esp - 4, 0xa8ae72u); CallRet r = e.call(0xb1e990u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8ae72u, 0); eax = r.eax; edx = r.edx; }   // BSP_InstanceGroups_UploadAndQueue
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xab10a0 BSP_GuiIcon_GetFirstVertexStream: 21 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ab10a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.r32(ecx + 0x4cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_ab10cb;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab10afu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab10afu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    esi = eax;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ab10cb;
    ecx = esi;
    { e.retslot(esp - 4, 0xab10bcu); CallRet r = e.call(0xb72b20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab10bcu, 0); edx = r.edx; eax = r.eax; }   // BSP_Geometry_GetVertexStreamCount
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ab10cb;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab10c9u); CallRet r = e.call(0xb73260u, ecx, A, 1, RET_EAX, edx); e.popchk(0xab10c9u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Geometry_GetVertexStream
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_ab10cb:;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xadb480 BSP_TerrainHeightField_SampleBilinear: 79 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_adb480(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x20u))));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x28u))));
    e.sw32(esp + 0x10u, edi);
    s0 = xsub<PC>(s0, (double)(i32)e.sr32(esp + 0x10u));
    esi = ecx;
    edx = e.r32(esi);
    ebp = ebx + 0x1u;
    eax = edi + 0x1u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x20u);
    e.swf(esp + 0x1cu, st32(s0));
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xadb4b8u); CallRet r = e.call(eax, ecx, A, 2, RET_ST0, edx); e.popchk(0xadb4b8u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // 
    e.swf(esp + 0x18u, st32(s0));
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xadb4c7u); CallRet r = e.call(eax, ecx, A, 2, RET_ST0, edx); e.popchk(0xadb4c7u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // 
    e.swf(esp + 0x1cu, st32(s0));
    edx = e.r32(esi);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x20u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xadb4d9u); CallRet r = e.call(eax, ecx, A, 2, RET_ST0, edx); e.popchk(0xadb4d9u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // 
    e.swf(esp + 0x28u, st32(s0));
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xadb4e8u); CallRet r = e.call(eax, ecx, A, 2, RET_ST0, edx); e.popchk(0xadb4e8u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // 
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    edi = e.sr32(esp); esp += 4;
    s1 = ld(e.srf(esp + 0xcu));
    esi = e.sr32(esp); esp += 4;
    s2 = s1;
    ebp = e.sr32(esp); esp += 4;
    s0 = xsub<PC>(s0, s2);
    ebx = e.sr32(esp); esp += 4;
    s2 = ld(e.srf(esp + 0x4u));
    s3 = s2;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x4u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x1cu));
    s2 = xsub<PC>(s2, (double)(i32)e.sr32(esp + 0x10u));
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0x875b90 BSP_StepJobWave2_Run: 6 lenh exe, ret 0x4
template <int PC, class E> CallRet l_875b90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.rf(0xd0de84u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x8u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x875ba3u); CallRet r = e.call(0x8759b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x875ba3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TickElement_RunSubNodes
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa8e090 BSP_ShadowJob_Get: 54 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a8e090(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb63f8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xe18ad4u);
    esp = (u32)(esp - 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8e14f;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8e0bbu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e0bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, 0xce37fcu);
    e.sw32(esp + 0x8u, esi);
    if (zf) goto L_a8e0d9;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e0d5u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e0d5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_a8e0d9:;
    e.sw32(esp + 0x14u, 0x0u);
    { u32 A = e.r32(0xe18ad4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8e13a;
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e0f1u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e0f1u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e113;
    e.w32(eax + 0x4u, 0xd5b568u);
    e.w32(eax, 0xd5b570u);
    e.w32(eax + 0x4u, 0xd5b56cu);
    e.w32(0xe18ad4u, eax);
    goto L_a8e11d;
L_a8e113:;
    e.w32(0xe18ad4u, 0x0u);
L_a8e11d:;
    eax = e.r32(0xe18ad4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e12b;
    eax = (u32)(eax + 0x4u);
    goto L_a8e12d;
L_a8e12b:;
    eax = 0u;
L_a8e12d:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8e133u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e133u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e13au); CallRet r = e.call(0xbd0c30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e13au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Register
L_a8e13a:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e149;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e149u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e149u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a8e149:;
    eax = e.r32(0xe18ad4u);
    esi = e.sr32(esp); esp += 4;
L_a8e14f:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x860be0 BSP_DebugDraw_WireSphereMarker: 237 lenh exe, ret 0xc
template <int PC, class E> CallRet l_860be0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x2cu);
    s0 = ld(e.srf(esp + 0x30u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, s0);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.swf(esp + 0x10u, st32(s0));
    esi = edx;
    s0 = ld(e.srf(esp + 0x10u));
    ecx = e.r32(esi);
    e.swf(esp + 0x24u, st32(s0));
    edx = e.r32(esi + 0x4u);
    s1 = ld(e.rf(edi));
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x1cu, st32(s1));
    eax = esp;
    s1 = ld(e.srf(esp + 0x1cu));
    e.w32(eax, ecx);
    s2 = s1;
    ecx = e.r32(esi + 0x8u);
    s3 = 0.0;
    e.w32(eax + 0x4u, edx);
    s2 = xadd<PC>(s2, s3);
    edx = e.r32(esi + 0xcu);
    { double T = s3; s3 = s2; s2 = T; }
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    e.swf(esp + 0x24u, st32(s3));
    edx = e.r32(esi + 0x4u);
    s3 = ld(e.rf(edi + 0x4u));
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x2cu, st32(s3));
    eax = esp;
    s3 = ld(e.srf(esp + 0x2cu));
    e.w32(eax, ecx);
    s4 = s3;
    ecx = e.r32(esi + 0x8u);
    s4 = xadd<PC>(s4, ld(e.srf(esp + 0x44u)));
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.swf(esp + 0x38u, st32(s4));
    e.w32(eax + 0xcu, edx);
    s4 = ld(e.rf(edi + 0x8u));
    edx = esp + 0x34u;
    e.swf(esp + 0x2cu, st32(s4));
    ecx = esp + 0x40u;
    s4 = ld(e.srf(esp + 0x2cu));
    s5 = s4;
    s5 = xadd<PC>(s5, s2);
    e.swf(esp + 0x3cu, st32(s5));
    { double T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x50u, st32(s4));
    { double T = s3; s3 = s1; s1 = T; }
    s3 = xsub<PC>(s3, s2);
    e.swf(esp + 0x40u, st32(s3));
    s3 = ld(e.srf(esp + 0x50u));
    s1 = xsub<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x44u, st32(s2));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x48u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x860c9du); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x860c9du, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x2cu, st32(s0));
    s1 = ld(e.rf(edi));
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s4 = 0.0;
    s3 = xadd<PC>(s3, s4);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.rf(edi + 0x8u));
    ecx = e.r32(esi);
    e.swf(esp + 0xcu, st32(s4));
    s4 = ld(e.srf(esp + 0xcu));
    edx = e.r32(esi + 0x4u);
    s5 = s4;
    esp = (u32)(esp - 0x10u);
    s5 = xadd<PC>(s5, s3);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.swf(esp + 0x38u, st32(s5));
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    { double T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s4));
    e.w32(eax + 0x8u, ecx);
    s4 = ld(e.srf(esp + 0x3cu));
    ecx = e.r32(esi);
    s1 = xsub<PC>(s1, s4);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    { double T = s3; s3 = s1; s1 = T; }
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x34u, st32(s3));
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    s2 = xsub<PC>(s2, s1);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.swf(esp + 0x38u, st32(s2));
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    s0 = xsub<PC>(s0, s1);
    edx = esp + 0x40u;
    ecx = esp + 0x34u;
    e.swf(esp + 0x3cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x860d44u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x860d44u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0x10u));
    ecx = e.r32(esi);
    e.swf(esp + 0x34u, st32(s0));
    edx = e.r32(esi + 0x4u);
    s1 = ld(e.rf(edi));
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x1cu, st32(s1));
    eax = esp;
    s1 = ld(e.srf(esp + 0x1cu));
    e.w32(eax, ecx);
    s2 = s1;
    ecx = e.r32(esi + 0x8u);
    s3 = 0.0;
    e.w32(eax + 0x4u, edx);
    s2 = xadd<PC>(s2, s3);
    edx = e.r32(esi + 0xcu);
    { double T = s3; s3 = s2; s2 = T; }
    e.w32(eax + 0x8u, ecx);
    esp = (u32)(esp - 0x10u);
    e.w32(eax + 0xcu, edx);
    e.swf(esp + 0x40u, st32(s3));
    eax = esp;
    s3 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x30u, st32(s3));
    s3 = ld(e.srf(esp + 0x30u));
    s4 = s3;
    s4 = xadd<PC>(s4, s2);
    e.swf(esp + 0x44u, st32(s4));
    s4 = ld(e.rf(edi + 0x8u));
    e.swf(esp + 0x30u, st32(s4));
    s4 = ld(e.srf(esp + 0x30u));
    s5 = s4;
    s5 = xadd<PC>(s5, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x48u, st32(s5));
    { double T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x54u, st32(s4));
    { double T = s3; s3 = s1; s1 = T; }
    s3 = xsub<PC>(s3, s2);
    e.swf(esp + 0x34u, st32(s3));
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x38u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x3cu, st32(s0));
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x40u;
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x860de9u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x860de9u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(0xce3d9cu));
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x44u));
    ebx = e.sr32(esp + 0x40u);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u8 A = (u8)eax; u8 R = (u8)(0u - A); cf = A != 0; eax = (eax & 0xFFFFFF00u) | (u8)(R); }
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = esp + 0x20u;
    ecx = edi;
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    eax = (u32)(eax & 0x3cu);
    eax = (u32)(eax + 0x4u);
    esi = eax;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x860e41u); CallRet r = e.call(0x860ad0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x860e41u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_DebugDraw_ArcAroundAxis
    s0 = ld(e.rf(0xce3d9cu));
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    edx = esp + 0x34u;
    s0 = 0.0;
    ecx = edi;
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x34u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x50u));
    e.sw32(esp + 0x38u, x1.u[0]);
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x3cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x860e85u); CallRet r = e.call(0x860ad0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x860e85u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_DebugDraw_ArcAroundAxis
    s0 = ld(e.rf(0xce3d9cu));
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x34u, x0.u[0]);
    s0 = 0.0;
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    edx = esp + 0x34u;
    ecx = edi;
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x3cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x860ec9u); CallRet r = e.call(0x860ad0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x860ec9u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_DebugDraw_ArcAroundAxis
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xa1fc30 BSP_AiPlanner_Capture_DebugDrawStripped: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a1fc30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb2018u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xe188a8u);
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ecx = e.r32(eax + 0x19ccu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ecx + 0x16cu);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1fd19;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
L_a1fc70:;
    esi = e.r32(edi + 0x8u);
    edx = e.r32(ebp + 0x1cu);
    eax = e.r32(esi + 0x54u);
    ecx = e.r32(edx + 0x24u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a1fd0d;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa1fc9du); CallRet r = e.call(0xa1e250u, ecx, A, 2, RET_ST0, edx); e.popchk(0xa1fc9du, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_AiPlanner_CaptureTargetScore
    { u8 A = e.r8(0xf8a9d0u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1fcd7;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8a9d0u, (u32)(e.r32(0xf8a9d0u) | 0x1u));
    e.w32(0xf8a9c0u, x0.u[0]);
    e.w32(0xf8a9c4u, x0.u[0]);
    e.w32(0xf8a9c8u, x0.u[0]);
    e.w32(0xf8a9ccu, x0.u[0]);
L_a1fcd7:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1fce6;
    ecx = esi;
    { e.retslot(esp - 4, 0xa1fce6u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1fce6u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a1fce6:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_a1fd0d;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa1fd06u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1fd06u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa1fd0du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa1fd0du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a1fd0d:;
    edi = e.r32(edi + 0x4u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_a1fc70; }
    esi = e.sr32(esp); esp += 4;
L_a1fd19:;
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x93ff10 BSP_SoundOverlay_Draw: 924 lenh exe, ret 0x4
template <int PC, class E> CallRet l_93ff10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca7d52u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x388u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, ecx);
    ebx = 0u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x93ff43u); CallRet r = e.call(0x93f840u, ecx, A, 1, RET_EAX, edx); e.popchk(0x93ff43u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // array12_resize_0093f840
    edi = e.r32(0xf8bbd8u);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x4cu, ebx);
    e.sw32(esp + 0x50u, ebx);
    e.sw32(esp + 0x54u, ebx);
    esi = e.r32(edi + 0x8cu);
    eax = e.r32(edi + 0x90u);
    ecx = esi;
    eax = ecx + eax * 4;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x39cu, ebx);
    e.sw32(esp + 0x48u, eax);
    if (zf) goto L_93ffca;
    ecx = ebx;
    goto L_93ff80;
L_93ff80:;
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edx = e.r32(esi);
    e.sw32(esp + 0x2cu, edx);
    if (!zf) goto L_93ffa9;
    eax = ecx + ecx;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_93ff97;
    eax = 0x1u;
L_93ff97:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x93ffa1u); CallRet r = e.call(0x93f610u, ecx, A, 1, RET_EAX, edx); e.popchk(0x93ffa1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // array4_reserve_0093f610
    ebx = e.sr32(esp + 0x50u);
    ecx = e.sr32(esp + 0x54u);
L_93ffa9:;
    eax = e.sr32(esp + 0x4cu);
    eax = eax + ebx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_93ffba;
    edx = e.sr32(esp + 0x2cu);
    e.w32(eax, edx);
L_93ffba:;
    ebx = (u32)(ebx + 0x1u);
    esi = (u32)(esi + 0x4u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x48u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x50u, ebx);
    if (!zf) { e.tick(); goto L_93ff80; }
L_93ffca:;
    esi = e.sr32(esp + 0x4cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x93f4b0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x93ffdeu); CallRet r = e.call(0xbfbf10u, ecx, A, 5, RET_EAX, edx); e.popchk(0x93ffdeu, 0); eax = r.eax; edx = r.edx; }   // _qsort_s
    ecx = e.r32(0xf8bbccu);
    esp = (u32)(esp + 0x14u);
    { e.retslot(esp - 4, 0x93ffecu); CallRet r = e.call(0xa777a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x93ffecu, 0); eax = r.eax; edx = r.edx; }   // BSP_StreamedDialogManager_DrawDebug
    x0 = X{{e.r32(edi + 0xf4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, x0.u[0]);
    x0 = X{{e.r32(edi + 0xf8u), 0u, 0u, 0u}};
    eax = esi;
    e.sw32(esp + 0x70u, x0.u[0]);
    x0 = X{{e.r32(edi + 0xfcu), 0u, 0u, 0u}};
    ecx = eax + ebx * 4;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x74u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, 0x0u);
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.sw32(esp + 0x48u, ecx);
    if (zf) goto L_940170;
L_940038:;
    ecx = e.r32(esi);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x1cu);
    { e.retslot(esp - 4, 0x940041u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x940041u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x30u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x30u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_940163;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4cu);
    { e.retslot(esp - 4, 0x940063u); CallRet r = e.call(0xa81860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940063u, 0); edx = r.edx; eax = r.eax; }   // BSP_SoundSample_GetOptions
    { u32 A = e.r32(eax), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_940163;
    ecx = e.r32(esi);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0xd8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x94007du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x94007du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    ecx = esp + 0xe0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x940091u); CallRet r = e.call(0x43a870u, ecx, A, 2, RET_EAX, edx); e.popchk(0x940091u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Camera_ProjectWorldToScreenXY
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_940163;
    eax = e.r32(esi);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    eax = esp;
    ecx = esp + 0xd8u;
    e.sw32(esp + 0x28u, esp);
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x50u);
    e.w32(eax + 0x4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9400ccu); CallRet r = e.call(0x93fa70u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9400ccu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // sound_overlay_place_label_0093fa70
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(s0, e.r64f(0xd19878u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, e.r64f(0xd19870u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x14u, st32(s0));
    { u32 A = e.sr32(esp + 0x44u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    if (zf) goto L_940141;
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_940161;
L_940141:;
    s1 = e.r64f(0xce4d70u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_940163;
    edx = e.r32(esi);
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    goto L_940163;
L_940161:;
L_940163:;
    esi = (u32)(esi + 0x4u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x48u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_940038; }
L_940170:;
    esi = e.sr32(esp + 0x4cu);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x48u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, esi);
    if (zf) goto L_94069f;
L_940182:;
    ecx = e.r32(esi);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x14u);
    edi = 0u;
    { e.retslot(esp - 4, 0x94018du); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x94018du, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x1cu);
    { e.retslot(esp - 4, 0x940196u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x940196u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x30u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x30u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_940682;
    { u8 A = e.sr8(ebp + 0x8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940682;
    eax = e.r32(esi);
    eax = e.r32(eax + 0x4cu);
    esi = eax + 0x50u;
    ecx = esp + 0x24u;
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, edi);
    if (zf) goto L_9401f4;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9401dau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9401dau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9401f4;
    edx = e.sr32(esp + 0x24u);
    eax = e.r32(esi + 0x4u);
    ecx = e.sr32(esp + 0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9401f1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9401f1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9401f4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw8(esp + 0x3a4u, 0x1u);
    e.sw32(esp + 0x6cu, edi);
    e.sw32(esp + 0x70u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x940211u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x940211u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x68u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x64u);
    if (zf) goto L_94022f;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94022cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x94022cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_94022f:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x940242u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x940242u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_94025b;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x940254u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940254u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94025bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x94025bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_94025b:;
    { u32 A = edi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9402e4;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x100u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94027eu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x94027eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    edx = esp + 0x24u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x39cu, 0x2u);
    if (zf) goto L_9402b7;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x94029cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x94029cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9402b7;
    eax = e.sr32(esp + 0x24u);
    ecx = e.r32(esi + 0x4u);
    edx = e.sr32(esp + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9402b4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9402b4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9402b7:;
    ecx = e.sr32(esp + 0xfcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x39cu, 0x1u);
    if (zf) goto L_9402e4;
    eax = e.sr32(esp + 0xf8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9402ddu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9402ddu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9402e4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9402e4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9402e4:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    e.sw32(esp + 0x80u, edi);
    e.sw32(esp + 0x84u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x940304u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x940304u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x7cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x78u);
    if (zf) goto L_940322;
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94031fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x94031fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_940322:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x7cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x940335u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x940335u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = eax;
    if (zf) goto L_94034e;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x940347u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940347u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94034eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x94034eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_94034e:;
    { u32 A = edi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9403d3;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x94036bu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x94036bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    eax = esp + 0x24u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x39cu, 0x3u);
    if (zf) goto L_9403a6;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x94038bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x94038bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9403a6;
    ecx = e.sr32(esp + 0x24u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x28u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9403a3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9403a3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_9403a6:;
    ecx = e.sr32(esp + 0xd0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x39cu, 0x1u);
    if (zf) goto L_9403d3;
    eax = e.sr32(esp + 0xccu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9403ccu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9403ccu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9403d3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9403d3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_9403d3:;
    ebx = e.sr32(esp + 0x14u);
    eax = e.r32(ebx);
    ecx = e.r32(eax + 0x4cu);
    { e.retslot(esp - 4, 0x9403e1u); CallRet r = e.call(0xa81860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9403e1u, 0); edx = r.edx; eax = r.eax; }   // BSP_SoundSample_GetOptions
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9403eeu); CallRet r = e.call(0x93fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9403eeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSampleOptions_CopyConstruct
    x0 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    ecx = e.r32(ebx);
    e.sw32(esp + 0x58u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x70u), 0u, 0u, 0u}};
    e.sw32(esp + 0x5cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    e.sw32(esp + 0x60u, x0.u[0]);
    ecx = e.r32(ecx + 0x4cu);
    e.sw8(esp + 0x39cu, 0x4u);
    { e.retslot(esp - 4, 0x940424u); CallRet r = e.call(0xa81860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940424u, 0); edx = r.edx; eax = r.eax; }   // BSP_SoundSample_GetOptions
    { u32 A = e.r32(eax), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_94045a;
    ecx = e.r32(ebx);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0xe8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x94043au); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x94043au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x58u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x5cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x60u, x0.u[0]);
L_94045a:;
    { u8 A = e.sr8(esp + 0xa0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edi = 0xd1986cu;
    if (!zf) goto L_94046e;
    edi = 0xd11110u;
L_94046e:;
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0xd4u, st32(s0));
    s0 = ld(e.srf(esp + 0x74u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x60u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0xd4u));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x1cu, st32(s0));
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x1cu));
    esi = e.sr32(esp + 0x28u);
    e.swf(esp + 0x1cu, st32(s0));
    if (!zf) goto L_9404f5;
    esi = 0xf89b30u;
L_9404f5:;
    s0 = ld(e.srf(esp + 0x30u));
    s1 = e.r64f(0xd7a220u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    eax = (u32)ftol_sse(s1);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x84u)));
    ecx = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x90u))));
    edx = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x8cu))));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x20u))));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)ftol_sse(s0);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1acu;
    { u32 V = 0xd19850u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32)}; e.retslot(esp - 4, 0x940545u); CallRet r = e.call(0xbf7a6au, ecx, A, 9, RET_EAX, edx); e.popchk(0x940545u, 0); eax = r.eax; edx = r.edx; }   // _sprintf
    ecx = e.r32(ebx);
    ecx = e.r32(ecx + 0x4cu);
    esp = (u32)(esp + 0x24u);
    { e.retslot(esp - 4, 0x940552u); CallRet r = e.call(0xa81860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940552u, 0); edx = r.edx; eax = r.eax; }   // BSP_SoundSample_GetOptions
    { u32 A = e.r32(eax), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_94062d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x94056cu); CallRet r = e.call(0x43a870u, ecx, A, 2, RET_EAX, edx); e.popchk(0x94056cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Camera_ProjectWorldToScreenXY
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_94062d;
    edx = e.r32(ebx);
    ecx = e.sr32(esp + 0x40u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x940589u); CallRet r = e.call(0x93f790u, ecx, A, 2, RET_EAX, edx); e.popchk(0x940589u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // array12_find_pair_0093f790
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x44u);
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3cu, x0.u[0]);
    { u32 A = e.r32(ebx), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_940603;
    { u8 A = e.r8(0xf89b2cu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9405d2;
    e.w32(0xf89b2cu, (u32)(e.r32(0xf89b2cu) | 0x1u));
    e.w8(0xf89b2au, 0xffu);
    e.w8(0xf89b29u, 0x0u);
    e.w8(0xf89b28u, 0x0u);
    e.w8(0xf89b2bu, 0xffu);
L_9405d2:;
    eax = e.r32(0xf89b28u);
    s0 = ld(e.srf(esp + 0x3cu));
    ecx = e.r32(0xe188a8u);
    edx = esp + 0x190u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9405feu); CallRet r = e.call(0x4c70c0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x9405feu, 0); eax = r.eax; edx = r.edx; }   // BSP_Diagnostic_FormatLargeBuffer
    esp = (u32)(esp + 0x14u);
    goto L_940632;
L_940603:;
    s0 = ld(e.srf(esp + 0x3cu));
    eax = e.r32(0xe188a8u);
    edx = esp + 0x190u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x940628u); CallRet r = e.call(0x4c7070u, ecx, A, 4, RET_EAX, edx); e.popchk(0x940628u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticPrintf
    esp = (u32)(esp + 0x10u);
    goto L_940632;
L_94062d:;
    { e.retslot(esp - 4, 0x940632u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940632u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
L_940632:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    e.sw8(esp + 0x3a0u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940648u); CallRet r = e.call(0x93f950u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940648u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSampleParameters_Resize
    ecx = e.sr32(esp + 0xbcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940655u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940655u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x39cu, 0x0u);
    if (zf) goto L_940682;
    eax = e.sr32(esp + 0x24u);
    edx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x94067bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x94067bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x940682u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x940682u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_940682:;
    esi = e.sr32(esp + 0x14u);
    esi = (u32)(esi + 0x4u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x48u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, esi);
    if (!zf) { e.tick(); goto L_940182; }
    edi = e.sr32(esp + 0x34u);
    ebx = e.sr32(esp + 0x50u);
L_94069f:;
    esi = 0u;
    eax = esp + 0xc8u;
    e.sw32(esp + 0xc8u, esi);
    ecx = e.r32(edi + 0x44u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9406b9u); CallRet r = e.call(0xa4c296u, ecx, A, 2, RET_EAX, edx); e.popchk(0x9406b9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(edi + 0x44u);
    edx = esp + 0x144u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x9406d4u); CallRet r = e.call(0xa4c290u, ecx, A, 5, RET_EAX, edx); e.popchk(0x9406d4u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // 
    { e.retslot(esp - 4, 0x9406d9u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9406d9u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    { e.retslot(esp - 4, 0x9406deu); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9406deu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    { e.retslot(esp - 4, 0x9406e3u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9406e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    { e.retslot(esp - 4, 0x9406e8u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9406e8u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    { e.retslot(esp - 4, 0x9406edu); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9406edu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    edx = e.r32(0xf8bbd8u);
    e.w32(edx + 0x160u, esi);
    { e.retslot(esp - 4, 0x9406feu); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9406feu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    eax = e.r32(0xf8bbd8u);
    e.w32(eax + 0x164u, esi);
    { e.retslot(esp - 4, 0x94070eu); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x94070eu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    ecx = e.r32(0xf8bbd8u);
    e.w32(ecx + 0x168u, esi);
    { e.retslot(esp - 4, 0x94071fu); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x94071fu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940ab7;
    { u8 A = e.sr8(ebp + 0x8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940ab7;
    ecx = e.r32(eax + 0x4cu);
    { e.retslot(esp - 4, 0x94073du); CallRet r = e.call(0xa81860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x94073du, 0); edx = r.edx; eax = r.eax; }   // BSP_SoundSample_GetOptions
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x84u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x94074au); CallRet r = e.call(0x93fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x94074au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSampleOptions_CopyConstruct
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3a0u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x94075fu); CallRet r = e.call(0x4d92b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x94075fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FrontEnd_ActionEdgeOrRepeat
    ecx = e.r32(0xe188a8u);
    { u32 V = 0x21u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1eu, (u8)eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940770u); CallRet r = e.call(0x4d92b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940770u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FrontEnd_ActionEdgeOrRepeat
    e.sw8(esp + 0x23u, (u8)eax);
    { e.retslot(esp - 4, 0x940779u); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940779u, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    eax = e.r32(eax + 0x4u);
    eax = (u32)(eax + 0x9c0u);
    { u8 A = e.r8(eax + 0x28u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_94079a;
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw8(esp + 0x1bu, 0x1u);
    if (!(cf||zf)) goto L_94079f;
L_94079a:;
    e.sw8(esp + 0x1bu, 0x0u);
L_94079f:;
    { e.retslot(esp - 4, 0x9407a4u); CallRet r = e.call(0x4bec00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9407a4u, 0); eax = r.eax; edx = r.edx; }   // BSP_InputManager_GetSingleton
    eax = e.r32(eax + 0x4u);
    eax = (u32)(eax + 0x9f0u);
    { u8 A = e.r8(eax + 0x28u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9407c4;
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_9407c4;
    edx = (edx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_9407c6;
L_9407c4:;
    edx = (edx & 0xFFFFFF00u) | (u8)(0u);
L_9407c6:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x1au));
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x23u));
    eax = (eax & 0xFFFFFF00u) | (u8)((u8)((u8)eax | (u8)ecx));
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, (u8)edx);
    e.sw8(esp + 0x1au, (u8)eax);
    if (zf) goto L_94089a;
    { u8 A = e.sr8(esp + 0x1bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_940808;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_94087d;
    s0 = ld(e.srf(esp + 0x84u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a270u));
    e.swf(esp + 0x84u, st32(s0));
    goto L_94089a;
L_940808:;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_94089a;
    s0 = ld(e.srf(esp + 0x8cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0x1u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940822u); CallRet r = e.call(0x93f280u, ecx, A, 1, RET_ST0, edx); e.popchk(0x940822u, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_SoundOverlay_AxisStep
    e.swf(esp + 0x8cu, st32(s0));
    s0 = ld(e.srf(esp + 0x8cu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_940846;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    goto L_940896;
L_940846:;
    s1 = ld(e.srf(esp + 0x90u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_940869;
    x0 = X{{e.sr32(esp + 0x90u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    goto L_940896;
L_940869:;
    x0 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    goto L_940896;
L_94087d:;
    s0 = ld(e.srf(esp + 0x90u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0x1u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x94088fu); CallRet r = e.call(0x93f280u, ecx, A, 1, RET_ST0, edx); e.popchk(0x94088fu, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_SoundOverlay_AxisStep
    e.swf(esp + 0x90u, st32(s0));
L_940896:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x13u));
L_94089a:;
    { u8 A = e.sr8(esp + 0x23u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940991;
    { u8 A = e.sr8(esp + 0x1bu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9408cd;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_940945;
    s0 = ld(e.srf(esp + 0x84u));
    s0 = xsub<PC>(s0, e.r64f(0xd7a270u));
    e.swf(esp + 0x84u, st32(s0));
    goto L_940991;
L_9408cd:;
    { u8 A = (u8)edx, B = (u8)((u8)edx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_940991;
    s0 = ld(e.srf(esp + 0x8cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9408e7u); CallRet r = e.call(0x93f280u, ecx, A, 1, RET_ST0, edx); e.popchk(0x9408e7u, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_SoundOverlay_AxisStep
    e.swf(esp + 0x8cu, st32(s0));
    s0 = ld(e.srf(esp + 0x8cu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_94090e;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    goto L_940991;
L_94090e:;
    s1 = ld(e.srf(esp + 0x90u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_940931;
    x0 = X{{e.sr32(esp + 0x90u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    goto L_940991;
L_940931:;
    x0 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    goto L_940991;
L_940945:;
    s0 = ld(e.srf(esp + 0x90u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940957u); CallRet r = e.call(0x93f280u, ecx, A, 1, RET_ST0, edx); e.popchk(0x940957u, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_SoundOverlay_AxisStep
    e.swf(esp + 0x90u, st32(s0));
    s0 = ld(e.srf(esp + 0x90u));
    s1 = ld(e.srf(esp + 0x8cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_94097d;
    x0 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    goto L_940988;
L_94097d:;
    x0 = X{{e.sr32(esp + 0x90u), 0u, 0u, 0u}};
    { double A = s0, B = s0; bool U = A != A || B != B; (void)U; }
L_940988:;
    e.sw32(esp + 0x90u, x0.u[0]);
L_940991:;
    s0 = ld(e.srf(esp + 0x84u));
    s1 = e.r64f(0xd7a270u);
    s0 = xdiv<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xadd<PC>(s1, e.r64f(0xd7a280u));
    eax = (u32)ftol_sse(s1);
    e.sw32(esp + 0x34u, eax);
    s1 = (double)(i32)e.sr32(esp + 0x34u);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_940a38;
    x0 = X{{e.r32(0xce7638u), 0u, 0u, 0u}};
L_9409cf:;
    e.sw32(esp + 0x84u, x0.u[0]);
L_9409d8:;
    esi = e.r32(0xf8bbf4u);
    eax = e.r32(esi + 0x70u);
    esi = (u32)(esi + 0x6cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_940a56;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); zf = R == 0; edx = R; }
    if (zf) goto L_940a56;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_940a00;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_940a05;
L_940a00:;
    { e.retslot(esp - 4, 0x940a05u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940a05u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_940a05:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_940a56;
    { u8 A = e.r8(eax + 0x32u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940a56;
    { u8 A = e.r8(eax + 0x132u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_940a56;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940a56;
    { u8 A = e.sr8(esp + 0xa0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0xa0u, (u8)eax);
    goto L_940a5d;
L_940a38:;
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_9409cf; }
    e.sw32(esp + 0x84u, x1.u[0]);
    e.tick(); goto L_9409d8;
L_940a56:;
    { u8 A = e.sr8(esp + 0x1au), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940a8f;
L_940a5d:;
    esp = (u32)(esp - 0x48u);
    edx = esp + 0xc8u;
    ecx = esp;
    e.sw32(esp + 0x7cu, esp);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940a73u); CallRet r = e.call(0x93fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940a73u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSampleOptions_CopyConstruct
    ecx = e.sr32(esp + 0x8cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28), e.sr32(esp + 32), e.sr32(esp + 36), e.sr32(esp + 40), e.sr32(esp + 44), e.sr32(esp + 48), e.sr32(esp + 52), e.sr32(esp + 56), e.sr32(esp + 60), e.sr32(esp + 64), e.sr32(esp + 68)}; e.retslot(esp - 4, 0x940a7fu); CallRet r = e.call(0x93fe90u, ecx, A, 18, RET_EAX, edx); e.popchk(0x940a7fu, 18); eax = r.eax; edx = r.edx; esp += 72; }   // BSP_SoundOverlay_ApplySampleSettings
    ecx = e.r32(0xf8bbd8u);
    { u32 V = 0xffffu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940a8fu); CallRet r = e.call(0xa7a3f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940a8fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundManager_DirtyClassEntries
L_940a8f:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    e.sw8(esp + 0x3a0u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940aa5u); CallRet r = e.call(0x93f950u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940aa5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSampleParameters_Resize
    eax = e.sr32(esp + 0xbcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940ab2u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940ab2u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    esi = 0u;
L_940ab7:;
    eax = e.r32(0xe188a8u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940ca7;
    { u32 A = e.r32(eax + 0x19fcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940ca7;
    esi = e.r32(eax + 0x19fcu);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_940ae9;
    ecx = esi;
    { e.retslot(esp - 4, 0x940ae4u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x940ae4u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
    eax = e.r32(0xe188a8u);
L_940ae9:;
    esi = (u32)(esi + 0xf0u);
    ecx = 0x10u;
    edi = esp + 0x150u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = 0x10u;
    esi = esp + 0x150u;
    edi = esp + 0x100u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    { u32 A = e.r32(eax + 0x1ed4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_940c18;
    eax = e.r32(eax + 0x1ed4u);
    edx = e.r32(eax);
    edx = e.r32(edx + 0x120u);
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940b39u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x940b39u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x100u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x104u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x108u, x0.u[0]);
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x10cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x110u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x114u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x118u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x11cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x120u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0x124u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x128u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x12cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x130u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x134u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x138u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x13cu, x0.u[0]);
L_940c18:;
    eax = esp + 0x100u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x154u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940c2cu); CallRet r = e.call(0x93efc0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940c2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Matrix44_NotEqual
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_940ca7;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce3854u));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xecu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe4u;
    e.swf(esp, st32(s0));
    ecx = esp + 0x13cu;
    e.sw32(esp + 0xf4u, x0.u[0]);
    e.sw32(esp + 0xf8u, x0.u[0]);
    e.sw32(esp + 0xfcu, x0.u[0]);
    e.sw32(esp + 0x100u, x0.u[0]);
    e.sw32(esp + 0xe4u, x0.u[0]);
    e.sw32(esp + 0xe8u, x0.u[0]);
    e.sw32(esp + 0xecu, x0.u[0]);
    e.sw32(esp + 0xf0u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x940ca7u); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x940ca7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
L_940ca7:;
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x39cu, 0xffffffffu);
    if ((sf==of)) goto L_940cf7;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_940cf7;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940cc6u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x940cc6u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    esi = eax;
    if ((zf||sf!=of)) goto L_940ce8;
    edx = e.sr32(esp + 0x4cu);
    edx = (u32)(edx - esi);
    ecx = ebx;
L_940cd7:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_940ce0;
    edi = e.r32(edx + eax);
    e.w32(eax, edi);
L_940ce0:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_940cd7; }
L_940ce8:;
    edx = e.sr32(esp + 0x4cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940cf2u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940cf2u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    goto L_940cfb;
L_940cf7:;
    esi = e.sr32(esp + 0x4cu);
L_940cfb:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_940d1a;
    ecx = ebx;
    eax = esi + ebx * 4;
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
L_940d06:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_940d10;
    e.w32(eax, 0x0u);
L_940d10:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_940d06; }
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
L_940d1a:;
    if ((zf||sf!=of)) goto L_940d27;
L_940d20:;
    ebx = (u32)(ebx - 0x1u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_940d20; }
L_940d27:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x940d2du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x940d2du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ecx = e.sr32(esp + 0x398u);
    esp = (u32)(esp + 0x4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x85fff0 BSP_DebugDraw_ArrowRgbaFloatsOneColour: 26 lenh exe, ret 0x10
template <int PC, class E> CallRet l_85fff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x18u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, esi);
    e.w32(eax + 0x4u, edi);
    e.w32(eax + 0x8u, ebx);
    e.w32(eax + 0xcu, ebp);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, esi);
    e.w32(eax + 0x4u, edi);
    e.w32(eax + 0x8u, ebx);
    e.w32(eax + 0xcu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x860029u); CallRet r = e.call(0x85fb70u, ecx, A, 8, RET_EAX, edx); e.popchk(0x860029u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_ArrowRgbaFloats
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xa8fff0 BSP_ShadowDepthTarget_Destroy: 79 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a8fff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb65c8u; esp -= 4; e.sw32(esp, V); }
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
    e.w32(esi, 0xd5b5e8u);
    edi = e.r32(esi + 0x14u);
    ebp = e.r32(0xce2220u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_a9003e;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9002fu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9002fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a9003b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa9003bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9003bu, 0); eax = r.eax; edx = r.edx; }   // 
L_a9003b:;
    e.w32(esi + 0x14u, ebx);
L_a9003e:;
    edi = e.r32(esi + 0x10u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a9005a;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9004bu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9004bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a90057;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa90057u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa90057u, 0); eax = r.eax; edx = r.edx; }   // 
L_a90057:;
    e.w32(esi + 0x10u, ebx);
L_a9005a:;
    edi = e.r32(esi + 0x1cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a90076;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa90067u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa90067u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a90073;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa90073u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa90073u, 0); eax = r.eax; edx = r.edx; }   // 
L_a90073:;
    e.w32(esi + 0x1cu, ebx);
L_a90076:;
    edi = e.r32(esi + 0x18u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a90092;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa90083u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa90083u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a9008f;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa9008fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9008fu, 0); eax = r.eax; edx = r.edx; }   // 
L_a9008f:;
    e.w32(esi + 0x18u, ebx);
L_a90092:;
    ecx = esi;
    e.sw32(esp + 0x1cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xa900a1u); CallRet r = e.call(0xa8a9d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa900a1u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShadowTargetExtents_Destroy
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x881a70 BSP_Landscape_ResetTerrainState: 749 lenh exe, ret 0x0
template <int PC, class E> CallRet l_881a70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.w32(edi + 0x40cu, x0.u[0]);
    x0 = X{{e.r32(0xce3ae8u), 0u, 0u, 0u}};
    e.w32(edi + 0x3e8u, eax);
    e.w8(edi + 0x3ecu, (u8)eax);
    e.w8(edi + 0x3edu, (u8)eax);
    e.w8(edi + 0x3e0u, (u8)eax);
    e.sw32(esp + 0x10u, eax);
    eax = esp + 0x10u;
    e.w32(edi + 0x410u, x0.u[0]);
    x0 = X{{e.r32(0xd0e658u), 0u, 0u, 0u}};
    esi = edi + 0x3f4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x3f0u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ad2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ad2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x20u;
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ae7u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ae7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    ebp = 0x420u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881afcu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881afcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b0cu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b0cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b1cu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b1cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b30u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b30u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ebp = 0x2u;
L_881b35:;
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_882163;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b52u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b52u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b62u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b62u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b76u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b76u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b8au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b8au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881b9au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881b9au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881baeu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881baeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881bc2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881bc2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881bd2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881bd2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881be6u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881be6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881bfau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881bfau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c0au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c0au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c1eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c1eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c32u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c32u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c42u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c42u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c56u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c56u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c6au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c6au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    e.sw32(esp + 0x10u, ebx);
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c7au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c7au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881c8eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881c8eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ca2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ca2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881cb2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881cb2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881cc6u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881cc6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881cdau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881cdau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ceau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ceau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881cfeu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881cfeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d12u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d12u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d22u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d22u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d36u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d36u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d4au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d4au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d5au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d5au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d6eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d6eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d82u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d82u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881d92u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881d92u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    e.sw32(esp + 0x10u, 0x420u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881da6u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881da6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881dbau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881dbau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881dcau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881dcau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ddeu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ddeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881df2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881df2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e02u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e02u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e16u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e16u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e2au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e2au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e3au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e3au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e4eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e4eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e62u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e62u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e72u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e72u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e86u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e86u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881e9au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881e9au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881eaau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881eaau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ebeu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ebeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    e.sw32(esp + 0x10u, 0x0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ed2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ed2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ee2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ee2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ef6u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ef6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f0au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f0au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f1au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f1au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f2eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f2eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f42u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f42u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f52u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f52u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f66u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f66u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f7au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f7au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f8au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f8au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881f9eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881f9eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881fb2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881fb2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881fc2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881fc2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881fd6u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881fd6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881feau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881feau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ebx);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881ffau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881ffau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88200eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88200eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882022u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882022u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882032u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882032u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882046u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882046u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88205au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88205au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88206au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88206au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88207eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88207eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882092u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882092u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8820a2u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8820a2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8820b6u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8820b6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8820cau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8820cau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8820dau); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8820dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8820eeu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8820eeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882102u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882102u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882112u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882112u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882126u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882126u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x420u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88213au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88213au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88214au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88214au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x14u, 0x440u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88215eu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88215eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    goto L_882403;
L_882163:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88216bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88216bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882175u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882175u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88217fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88217fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882189u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882189u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882193u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882193u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88219bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88219bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821a5u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821a5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821afu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821b9u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821b9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821c3u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821c3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8821cbu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8821cbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821d5u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821d5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821dfu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821dfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821e9u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821e9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8821f3u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8821f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8821fbu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8821fbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882205u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882205u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88220fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88220fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882219u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882219u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882223u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882223u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88222bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88222bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882235u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882235u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88223fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88223fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882249u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882249u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882253u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882253u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88225bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88225bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882265u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882265u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88226fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88226fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882279u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882279u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882283u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882283u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88228bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88228bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882295u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882295u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88229fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88229fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822a9u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822a9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822b3u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822b3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8822bbu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8822bbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822c5u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822c5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822cfu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822cfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822d9u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822d9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822e3u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822e3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8822ebu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8822ebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822f5u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822f5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8822ffu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8822ffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882309u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882309u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882313u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882313u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88231bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88231bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882325u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882325u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88232fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88232fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882339u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882339u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882343u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882343u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88234bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88234bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882355u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882355u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88235fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88235fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882369u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882369u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882373u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882373u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88237bu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88237bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882385u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882385u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88238fu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88238fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882399u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882399u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823a3u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823a3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8823abu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8823abu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823b5u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823b5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823bfu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823bfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823c9u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823c9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823d3u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823d3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8823dbu); CallRet r = e.call(0x880d10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8823dbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LandscapePatch_EmitInteriorIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823e5u); CallRet r = e.call(0x880ff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823e5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow0EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823efu); CallRet r = e.call(0x881180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823efu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8823f9u); CallRet r = e.call(0x881350u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8823f9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitRow32EdgeIndices
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882403u); CallRet r = e.call(0x880e50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882403u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LandscapePatch_EmitCol0EdgeIndices
L_882403:;
    ebp = (u32)(ebp + ebp);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_881b35; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x85ecd0 BSP_WaterMine_StepMotion: 291 lenh exe, ret 0x4
template <int PC, class E> CallRet l_85ecd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc94af8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x54u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(esi + 0x314u);
    s0 = ld(e.rf(eax + 0xdcu));
    s0 = xdiv<PC>(e.r64f(0xce65e0u), s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(esi + 0x318u));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x31cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x320u)));
    e.swf(esp + 0x14u, st32(s0));
    if (!zf) goto L_85ed4a;
    { e.retslot(esp - 4, 0x85ed3au); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85ed3au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85ed4a;
    ecx = esi;
    { e.retslot(esp - 4, 0x85ed4au); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85ed4au, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_85ed4a:;
    s0 = ld(e.rf(esi + 0x104u));
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19f0u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ebx = esi + 0xfcu;
    s0 = ld(e.rf(ebx));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x85ed72u); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x85ed72u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    eax = e.r32(esi + 0x314u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.rf(esi + 0xa8u));
    s1 = xsub<PC>(s1, ld(e.rf(eax + 0xe4u)));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = e.r64f(0xd7a348u);
    s2 = xmul<PC>(s2, s3);
    { double T = s3; s3 = s1; s1 = T; }
    s2 = xsub<PC>(s3, s2);
    s1 = xmul<PC>(s1, s2);
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x6cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x318u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.wf(esi + 0x318u, st32(s0));
    s0 = ld(e.rf(esi + 0x31cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.wf(esi + 0x31cu, st32(s0));
    s0 = ld(e.rf(esi + 0x320u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.wf(esi + 0x320u, st32(s0));
    ecx = e.r32(0xe188a8u);
    { u32 A = e.r32(ecx + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_85f056;
    { u8 A = e.r8(esi + 0x46cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85eea6;
    eax = e.r32(esi + 0x314u);
    s0 = ld(e.rf(esi + 0xa8u));
    s1 = ld(e.rf(eax + 0xe4u));
    s1 = xadd<PC>(s1, e.r64f(0xd7a210u));
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.srf(esp + 0x6cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85ee99;
    s0 = ld(e.rf(esi + 0x31cu));
    s1 = ld(e.rf(esi + 0x318u));
    s2 = ld(e.rf(esi + 0x320u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s1 = ld(e.rf(0xce6450u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85ee99;
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x85ee7du); CallRet r = e.call(0x7648b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85ee7du, 0); eax = r.eax; edx = r.edx; }   // BSP_SessionMessage_WATERMINE_ARM_Construct
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x70u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x85ee91u); CallRet r = e.call(0x77c2a0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x85ee91u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Session_RouteMessage
    e.sw32(esp + 0x64u, 0xffffffffu);
L_85ee99:;
    { u8 A = e.r8(esi + 0x46cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_85f056;
L_85eea6:;
    edx = e.r32(esi + 0x314u);
    s0 = ld(e.rf(edx + 0xe8u));
    eax = e.r32(esi + 0x30u);
    e.swf(esp + 0x6cu, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x70u));
    ebp = e.r32(eax + 0x64u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    s0 = xmul<PC>(s0, s0);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x20u, st32(s0));
    if (zf) goto L_85f076;
L_85eed0:;
    edi = e.r32(ebp + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85eee3;
    ecx = edi;
    { e.retslot(esp - 4, 0x85eee3u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85eee3u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_85eee3:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85eef3;
    ecx = esi;
    { e.retslot(esp - 4, 0x85eef3u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85eef3u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_85eef3:;
    s0 = ld(e.rf(ebx));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(ebx + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x100u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = ld(e.srf(esp + 0x38u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(0xcfe050u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_85f06b;
    { u8 A = e.r8(edi + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85ef75;
    ecx = edi;
    { e.retslot(esp - 4, 0x85ef5du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85ef5du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = edi + 0xccu;
    ecx = edi + 0x110u;
    e.w8(edi + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x85ef75u); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85ef75u, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_85ef75:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85ef85;
    ecx = esi;
    { e.retslot(esp - 4, 0x85ef85u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85ef85u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_85ef85:;
    ecx = edi + 0x110u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x85ef98u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x85ef98u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    edi = e.r32(edi + 0x538u);
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s0 = ld(e.rf(edi + 0xa4u));
    s1 = e.r64f(0xd7a280u);
    e.sw32(esp + 0x18u, x0.u[0]);
    eax = e.sr32(esp + 0x18u);
    s0 = xmul<PC>(s0, s1);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    { double T = s1; s1 = s0; s0 = T; }
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x14u, x0.u[0]);
    ecx = e.sr32(esp + 0x14u);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, eax);
    s1 = xsub<PC>(ld(e.srf(esp + 0x24u)), s1);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x28u, ecx);
    e.sw32(esp + 0x10u, x0.u[0]);
    edx = e.sr32(esp + 0x10u);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    edx = (u32)(edx & 0x7fffffffu);
    s2 = ld(e.rf(edi + 0xa8u));
    e.sw32(esp + 0x2cu, edx);
    s2 = xmul<PC>(s2, s0);
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(edi + 0xa0u));
    s0 = xmul<PC>(s0, s1);
    s0 = xsub<PC>(ld(e.srf(esp + 0x2cu)), s0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x74u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_85f069;
    s1 = ld(e.srf(esp + 0x28u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_85f069;
    s1 = ld(e.srf(esp + 0x2cu));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_85f06b;
L_85f04b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f054u); CallRet r = e.call(0x926d90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85f054u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_Kill
L_85f054:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
L_85f056:;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x54u);
    ;
    esp = (u32)(esp + 0x60u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_85f069:;
L_85f06b:;
    ebp = e.r32(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_85eed0; }
L_85f076:;
    eax = e.r32(esi + 0x30u);
    ebp = e.r32(eax + 0x22cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_85f054; }
L_85f083:;
    edi = e.r32(ebp + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85f096;
    ecx = edi;
    { e.retslot(esp - 4, 0x85f096u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85f096u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_85f096:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85f0a6;
    ecx = esi;
    { e.retslot(esp - 4, 0x85f0a6u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85f0a6u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_85f0a6:;
    s0 = ld(e.rf(ebx));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(ebx + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x100u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = ld(e.srf(esp + 0x38u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.srf(esp + 0x74u));
    s1 = ld(e.srf(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) { e.tick(); goto L_85f04b; }
    ebp = e.r32(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_85f083; }
    ecx = e.sr32(esp + 0x64u);
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x60u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x883bb0 BSP_Landscape_InitAttachTerrain: 353 lenh exe, ret 0x0
template <int PC, class E> CallRet l_883bb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc970a0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0x58u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x3ccu, ebp);
    e.w32(esi + 0x3d4u, ebp);
    e.w32(esi + 0x3d8u, ebp);
    e.w32(esi + 0x3dcu, x0.u[0]);
    e.w32(esi + 0x418u, ebp);
    e.w32(esi + 0x41cu, ebp);
    e.w32(esi + 0x420u, ebp);
    e.w32(esi + 0x58u, ebp);
    { e.retslot(esp - 4, 0x883c07u); CallRet r = e.call(0x928a00u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883c07u, 0); eax = r.eax; edx = r.edx; }   // BSP_MissionEntity_CreateLuaSelfTable
    ecx = esi;
    { e.retslot(esp - 4, 0x883c0eu); CallRet r = e.call(0x881a70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883c0eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Landscape_ResetTerrainState
    eax = e.r32(esi + 0x3c4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = esi + 0x3c4u;
    edi = 0x7fffffffu;
    if ((cf||zf)) goto L_883c49;
    ecx = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    { u32 V = eax; if (cf) edi = V; }
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = ecx + edi;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883c38u); CallRet r = e.call(0xbf87e0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883c38u, 0); eax = r.eax; edx = r.edx; }   // _memmove
    eax = e.r32(ebx);
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x883c49u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x883c49u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
L_883c49:;
    eax = e.r32(esi + 0xc0u);
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_883dd0;
    edi = e.r32(eax + 0x8u);
    { u32 V = 0xd0e6d4u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883c6au); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883c6au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    ebp = eax;
    ecx = ebp;
    { e.retslot(esp - 4, 0x883c73u); CallRet r = e.call(0x8f0df0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883c73u, 0); eax = r.eax; edx = r.edx; }   // BSP_SceneProperty_GetStringValue
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883c7bu); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883c7bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    { u32 V = 0xd0e6c8u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883c87u); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883c87u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_883dce;
    ecx = eax;
    edi = esi + 0x424u;
    { e.retslot(esp - 4, 0x883c9cu); CallRet r = e.call(0x8f0df0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883c9cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SceneProperty_GetStringValue
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883ca4u); CallRet r = e.call(0x41e350u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883ca4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignCString
    { u32 V = 0xd0e67cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883cb2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x883cb2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = ebp;
    e.sw32(esp + 0x70u, 0x0u);
    { e.retslot(esp - 4, 0x883cc1u); CallRet r = e.call(0x8f0df0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883cc1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SceneProperty_GetStringValue
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883ccbu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x883ccbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd0e66cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw8(esp + 0x74u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883cdeu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x883cdeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x78u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x883cf4u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x883cf4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x78u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x883d0au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x883d0au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x74u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883d17u); CallRet r = e.call(0x425f40u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883d17u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_AssignHeader
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, 0x3u);
    if (zf) goto L_883d3b;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883d34u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883d34u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883d3bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883d3bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883d3b:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, 0x2u);
    if (zf) goto L_883d5f;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883d58u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883d58u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883d5fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883d5fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883d5f:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, 0x1u);
    if (zf) goto L_883d83;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883d7cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883d7cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883d83u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883d83u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883d83:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, 0x0u);
    if (zf) goto L_883da7;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883da0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883da0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883da7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883da7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883da7:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, 0xffffffffu);
    if (zf) goto L_883dce;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883dc7u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883dc7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883dceu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883dceu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883dce:;
    ebp = 0u;
L_883dd0:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883dd8u); CallRet r = e.call(0x882ac0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883dd8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Landscape_LoadTerrain
    eax = e.r32(esi + 0xc0u);
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_883f88;
    edi = e.r32(eax + 0x8u);
    eax = e.r32(esi + 0x42cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883e1d;
    ecx = e.r32(0xe188a8u);
    { u32 A = e.r32(ecx + 0x19f0u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883e17;
    ecx = e.r32(ecx + 0x19f0u);
    ecx = e.r32(ecx + 0xa8u);
    edx = e.r32(ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883e17u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x883e17u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_883e17:;
    e.w32(esi + 0x42cu, ebp);
L_883e1d:;
    { u32 V = 0xd0e6b8u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883e29u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883e29u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_883f88;
    { u32 V = 0xd0e6b8u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883e3du); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883e3du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    edi = e.r32(eax + 0xcu);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883f88;
    { u32 V = 0xce5fecu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883e54u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883e54u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    ecx = eax;
    { e.retslot(esp - 4, 0x883e5bu); CallRet r = e.call(0x8f0df0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883e5bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SceneProperty_GetStringValue
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883e65u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x883e65u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 A = e.sr32(esp + 0x20u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, 0x5u);
    if (zf) goto L_883f61;
    { u32 V = 0xcf168cu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883e83u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883e83u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebp = eax;
    if (!zf) goto L_883e95;
    ecx = esi;
    { e.retslot(esp - 4, 0x883e95u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883e95u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_883e95:;
    { u32 V = 0xcf168cu; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883ea1u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883ea1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = eax;
    if (!zf) goto L_883eb3;
    ecx = esi;
    { e.retslot(esp - 4, 0x883eb3u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883eb3u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_883eb3:;
    s0 = ld(e.rf(ebx + 0xcu));
    { u32 V = 0xcff278u; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0xfcu)));
    ecx = edi;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ebp + 0x14u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x104u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x30u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883ee9u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883ee9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_883ef6;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_883efb;
L_883ef6:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_883efb:;
    { u32 V = 0xcff278u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x14u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883f0du); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883f0du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_883f1a;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_883f1f;
L_883f1a:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_883f1f:;
    ecx = e.r32(0xe188a8u);
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    edx = e.r32(ecx + 0x19f0u);
    ecx = e.r32(edx + 0xa8u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x18u);
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883f59u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0x883f59u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    e.w32(esi + 0x42cu, eax);
    ebp = 0u;
L_883f61:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, 0xffffffffu);
    if (zf) goto L_883f88;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883f81u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883f81u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883f88u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883f88u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883f88:;
    ecx = e.r32(esi + 0x2dcu);
    edi = esi + 0x1e4u;
    eax = esi + 0x344u;
    e.w32(edi + ecx * 4 + 0xd0u, eax);
    e.w32(edi + 0xf8u, (u32)(e.r32(edi + 0xf8u) + 0x1u));
    ecx = e.r32(esi + 0x3d0u);
    e.w32(esi + 0x230u, esi);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xcu);
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883fc0u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x883fc0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.srf(esp + 0x60u));
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = xadd<PC>(s0, e.r64f(0xce6840u));
    e.swf(esp + 0x60u, st32(s0));
    if (!zf) goto L_883fde;
    ecx = esi;
    { e.retslot(esp - 4, 0x883fdeu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883fdeu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_883fde:;
    ebp = esi + 0xccu;
    eax = ebp;
    ebx = esi + 0x384u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883ff4u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883ff4u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_884004;
    ecx = esi;
    { e.retslot(esp - 4, 0x884004u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x884004u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_884004:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x5cu));
    eax = ebp;
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x34u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x38u)));
    e.swf(esp + 0x40u, st32(s0));
    if (!zf) goto L_884037;
    ecx = esi;
    { e.retslot(esp - 4, 0x884037u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x884037u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_884037:;
    s0 = ld(e.srf(esp + 0x50u));
    eax = ebp;
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x30u)));
    ecx = esp + 0x44u;
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x34u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x38u)));
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp + 0x54u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88406bu); CallRet r = e.call(0x98a920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x88406bu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_SpatialNode_SetLocalBounds
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x884076u); CallRet r = e.call(0x42e630u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x884076u, 0); eax = r.eax; edx = r.edx; }   // BSP_SpatialIndex_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x88407du); CallRet r = e.call(0x98ba10u, ecx, A, 4, RET_EAX, edx); e.popchk(0x88407du, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_SpatialIndex_AttachNode
    ecx = e.r32(0xe1aea0u);
    { e.retslot(esp - 4, 0x884088u); CallRet r = e.call(0x740fe0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x884088u, 0); eax = r.eax; edx = r.edx; }   // BSP_DecalList_RegisterOwner
    ecx = e.sr32(esp + 0x68u);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x168u, eax);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa8ecb0 BSP_DirectionalShadow_FitAndSubmitView_Unreferenced: 410 lenh exe, ret 0xc
template <int PC, class E> CallRet l_a8ecb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{}, x5{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb653bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x260u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = e.r32(edi + 0x30u);
    { e.retslot(esp - 4, 0xa8ecd9u); CallRet r = e.call(0xb6fc30u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa8ecd9u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Camera_GetFovAspectProduct
    e.swf(esp + 0x10u, st32(s0));
    eax = e.r32(edi + 0x30u);
    s0 = ld(e.rf(eax + 0x1c4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8ed05u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8ed05u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x10u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8ed24u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8ed24u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x14u, st32(s0));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x10u));
    x3 = X{{e.sr32(esp + 0x280u), 0u, 0u, 0u}};
    s1 = s0;
    x1 = x0;
    s2 = ld(e.srf(esp + 0x280u));
    x2 = x0;
    s3 = s2;
    e.sw32(esp + 0x98u, x3.u[0]);
    s1 = xmul<PC>(s1, s3);
    e.sw32(esp + 0xa4u, x3.u[0]);
    { double T = s2; s2 = s1; s1 = T; }
    e.sw32(esp + 0xb0u, x3.u[0]);
    e.sw32(esp + 0xbcu, x3.u[0]);
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x284u));
    x4 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s3 = s2;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x4.u[0]));
    s0 = xmul<PC>(s0, s3);
    e.sw32(esp + 0x90u, x1.u[0]);
    { double T = s2; s2 = s0; s0 = T; }
    e.sw32(esp + 0xb4u, x1.u[0]);
    e.sw32(esp + 0x9cu, x4.u[0]);
    e.swf(esp + 0x1cu, st32(s2));
    e.sw32(esp + 0xa8u, x4.u[0]);
    s2 = ld(e.srf(esp + 0x14u));
    x3 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    s3 = s2;
    x1 = x0;
    s3 = xmul<PC>(s3, s1);
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x3.u[0]));
    e.sw32(esp + 0xc0u, x1.u[0]);
    e.sw32(esp + 0xccu, x3.u[0]);
    e.swf(esp + 0x14u, st32(s3));
    e.sw32(esp + 0xd8u, x3.u[0]);
    x5 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s2 = xmul<PC>(s2, s0);
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x5.u[0]));
    e.sw32(esp + 0x94u, x2.u[0]);
    e.sw32(esp + 0xa0u, x2.u[0]);
    x2 = X{{e.sr32(esp + 0x284u), 0u, 0u, 0u}};
    e.swf(esp + 0x18u, st32(s2));
    x4 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x4.u[0]));
    e.sw32(esp + 0xacu, x5.u[0]);
    e.sw32(esp + 0xb8u, x5.u[0]);
    e.sw32(esp + 0xc4u, x0.u[0]);
    e.sw32(esp + 0xc8u, x2.u[0]);
    e.sw32(esp + 0xd0u, x0.u[0]);
    e.sw32(esp + 0xd4u, x2.u[0]);
    e.sw32(esp + 0xdcu, x4.u[0]);
    e.sw32(esp + 0xe0u, x2.u[0]);
    e.sw32(esp + 0xe4u, x1.u[0]);
    s2 = s1;
    x0 = X{{0u, 0u, 0u, 0u}};
    s2 = xsub<PC>(s0, s2);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0x50u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xdiv<PC>(s0, s2);
    ecx = e.r32(edi + 0x30u);
    edx = esp + 0x1b4u;
    e.sw32(esp + 0xf0u, x2.u[0]);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xf0u, x4.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x1.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x84u, x1.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x8cu, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    x2 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    s0 = -s0;
    e.sw32(esp + 0x80u, x2.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x90u, st32(s0));
    { e.retslot(esp - 4, 0xa8ef2du); CallRet r = e.call(0xb6fcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8ef2du, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8ef34u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8ef34u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ebp = e.r32(edi + 0x30u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x2u);
    { u8 A = e.r8(ebp + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8ef45;
    ecx = ebp;
    { e.retslot(esp - 4, 0xa8ef45u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8ef45u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_a8ef45:;
    esi = e.r32(edi + 0x30u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8ef54;
    ecx = esi;
    { e.retslot(esp - 4, 0xa8ef54u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8ef54u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_a8ef54:;
    x0 = X{{e.r32(esi + 0x110u), 0u, 0u, 0u}};
    x1 = X{{e.r32(ebp + 0x118u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0x20u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x1.u[0]);
    { e.retslot(esp - 4, 0xa8ef8eu); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa8ef8eu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    e.swf(esp + 0x18u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_a8efa8;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    goto L_a8efb3;
L_a8efa8:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
L_a8efb3:;
    s0 = ld(e.srf(esp + 0x1cu));
    esi = e.r32(edi + 0x30u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = e.r64f(0xd7a258u);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    if (!zf) goto L_a8efe8;
    ecx = esi;
    { e.retslot(esp - 4, 0xa8efe8u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8efe8u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_a8efe8:;
    s0 = ld(e.rf(esi + 0x120u));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x2cu, st32(s0));
    x0 = X{{e.r32(esi + 0x124u), 0u, 0u, 0u}};
    s0 = 0.0;
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x128u), 0u, 0u, 0u}};
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    eax = esp + 0x2cu;
    e.sw32(esp + 0x1cu, esp);
    e.swf(esp + 0x24u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x2cu));
    edx = esp + 0x3cu;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    ecx = esp + 0x140u;
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa8f087u); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa8f087u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    esi = esp + 0x90u;
    ebx = 0x8u;
    goto L_a8f0a0;
L_a8f0a0:;
    edx = esp + 0x1b0u;
    ecx = esi;
    { e.retslot(esp - 4, 0xa8f0aeu); CallRet r = e.call(0xa8ac90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f0aeu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowMath_ProjectPoint
    esi = (u32)(esi + 0xcu);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebx = R; (void)R; }
    if (!zf) { e.tick(); goto L_a8f0a0; }
    s0 = ld(e.rf(0xce3d08u));
    esp = (u32)(esp - 0x18u);
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp + 0x188u;
    s0 = ld(e.rf(0xce65d8u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s1 = 0.0;
    e.swf(esp + 0x8u, st32(s1));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xa8f0f2u); CallRet r = e.call(0xb62a10u, ecx, A, 6, RET_EAX, edx); e.popchk(0xa8f0f2u, 6); edx = r.edx; eax = r.eax; esp += 24; }   // BSP_Matrix_OrthoOffCenterLH
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax + 0x8u, x1.u[0]);
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x24u, esp);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    ecx = esp + 0x100u;
    e.sw32(esp + 0x30u, x0.u[0]);
    e.sw32(esp + 0x34u, x1.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa8f155u); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa8f155u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    edx = esp + 0x170u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x234u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1fcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x148u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f18eu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f18eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f195u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f195u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f19cu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f19cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    s0 = ld(e.rf(eax));
    ebp = e.sr32(esp + 0x288u);
    edx = ebp;
    { u32 A = edx; u32 R = A << 6; edx = R; }
    esi = edx + edi;
    e.wf(esi + 0x44u, st32(s0));
    ecx = esi + 0x44u;
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(ecx + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(ecx + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(ecx + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(ecx + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(ecx + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(ecx + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(ecx + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(ecx + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(ecx + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    edx = esp + 0x90u;
    e.wf(ecx + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(ecx + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(ecx + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    eax = esi + 0x244u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.wf(ecx + 0x3cu, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f221u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f221u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x144u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x148u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x14cu, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(esi + 0x150u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(esi + 0x154u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(esi + 0x158u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(esi + 0x15cu, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(esi + 0x160u, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(esi + 0x164u, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(esi + 0x168u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(esi + 0x16cu, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(esi + 0x170u, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(esi + 0x174u, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(esi + 0x178u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(esi + 0x17cu, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    eax = esp + 0x130u;
    e.wf(esi + 0x180u, st32(s0));
    ecx = e.r32(edi + ebp * 4 + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f2c1u); CallRet r = e.call(0xb71490u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f2c1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewMatrix
    ecx = esp + 0x170u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x94u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xf8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1fcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f2eau); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f2eau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f2f1u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f2f1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = e.r32(edi + ebp * 4 + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f2fbu); CallRet r = e.call(0xb6fd60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f2fbu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetProjectionMatrix
    esp = (u32)(esp - 0x8u);
    esi = esp;
    e.sw32(esp + 0x20u, esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.w8(edi + ebp + 0x3a0u, (u8)ebx);
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(esi, ebx);
    e.w32(esi + 0x4u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8f31bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8f31bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8f336;
    esi = e.r32(esi);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5b5d0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xa8f333u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); e.popchk(0xa8f333u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a8f336:;
    e.sw32(esp + 0x280u, ebx);
    { e.retslot(esp - 4, 0xa8f342u); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f342u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    edx = e.r32(edi + ebp * 4 + 0x4f0u);
    ecx = e.r32(edi + ebp * 4 + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(edi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x28cu, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xa8f365u); CallRet r = e.call(0xb1f4d0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xa8f365u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RenderCommandQueue_SubmitScene
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, ebx);
    e.sw32(esp + 0x40u, 0x62u);
    e.sw32(esp + 0x44u, 0x1eu);
    { e.retslot(esp - 4, 0xa8f383u); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8f383u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8f38au); CallRet r = e.call(0xb1cb50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8f38au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderCommandQueue_SetLastCommandMetadata
    ecx = e.sr32(esp + 0x270u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x26cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xa15d00 BSP_AiPartyBrain_DebugDrawPlanners: 49 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a15d00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ecx = e.r32(0xe188a8u);
    { e.retslot(esp - 4, 0xa15d0eu); CallRet r = e.call(0x4bca50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa15d0eu, 0); edx = r.edx; eax = r.eax; }   // BSP_Game_GetEffectiveGameMode
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15d1e;
    ecx = e.r32(esi + 0x10u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a15d1e:;
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15d2e;
    ecx = e.r32(esi + 0x14u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a15d2e:;
    { u32 A = eax, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15d3e;
    ecx = e.r32(esi + 0x18u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a15d3e:;
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a15d4e;
    ecx = e.r32(esi + 0x1cu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
L_a15d4e:;
    ecx = e.r32(esi);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    { e.retslot(esp - 4, 0xa15d57u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa15d57u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    { e.retslot(esp - 4, 0xa15d61u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa15d61u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x8u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    { e.retslot(esp - 4, 0xa15d6bu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa15d6bu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0xcu);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x28u);
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(edx, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0x9a9e10 BSP_BotTaskDogfight_DebugDraw: 328 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9a9e10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x3cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x9a9e1du); CallRet r = e.call(0x99b6e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a9e1du, 0); edx = r.edx; }   // 
    { u8 A = e.r8(esi + 0x35du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9aa3a2;
    { u8 A = e.r8(0xf8a3a4u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    if (!zf) goto L_9a9e65;
    e.w32(0xf8a3a4u, (u32)(e.r32(0xf8a3a4u) | 0x1u));
    e.w32(0xf8a394u, x0.u[0]);
    e.w32(0xf8a398u, x1.u[0]);
    e.w32(0xf8a39cu, x1.u[0]);
    e.w32(0xf8a3a0u, x0.u[0]);
L_9a9e65:;
    { u8 A = e.r8(0xf8a3b8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a9e95;
    e.w32(0xf8a3b8u, (u32)(e.r32(0xf8a3b8u) | 0x1u));
    e.w32(0xf8a3a8u, x1.u[0]);
    e.w32(0xf8a3acu, x1.u[0]);
    e.w32(0xf8a3b0u, x0.u[0]);
    e.w32(0xf8a3b4u, x0.u[0]);
L_9a9e95:;
    x0 = X{{e.r32(esi + 0x370u), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce38b8u));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x374u), 0u, 0u, 0u}};
    { u32 V = 0xf8a394u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.swf(esp, st32(s0));
    x0 = X{{e.r32(esi + 0x378u), 0u, 0u, 0u}};
    edx = 0xf8a3a8u;
    ecx = esp + 0x48u;
    e.sw32(esp + 0x50u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9a9edeu); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9a9edeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
    x0 = X{{e.r32(esi + 0x370u), 0u, 0u, 0u}};
    edi = e.r32(esi + 0x3fcu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x374u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x378u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    if (!zf) goto L_9a9f1e;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a9f1eu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a9f1eu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a9f1e:;
    s0 = ld(e.rf(edi + 0xfcu));
    ecx = esp + 0x3cu;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    { e.retslot(esp - 4, 0x9a9f51u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9a9f51u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    edi = e.r32(esi + 0x3fcu);
    e.swf(esp + 0xcu, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a9f6b;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a9f6bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a9f6bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a9f6b:;
    s0 = ld(e.rf(edi + 0xf0u));
    eax = edi + 0xccu;
    s1 = ld(e.srf(esp + 0xcu));
    edi = e.r32(esi + 0x3fcu);
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(eax + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x20u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x20u, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9a9fbb;
    ecx = edi;
    { e.retslot(esp - 4, 0x9a9fbbu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9a9fbbu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9a9fbb:;
    s0 = ld(e.srf(esp + 0x18u));
    eax = e.r32(0xf8a390u);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xfcu)));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x20u, st32(s0));
    if (!zf) goto L_9aa062;
    eax = (u32)(eax | 0x1u);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(0xf8a390u, eax);
    e.w32(0xf8a380u, x0.u[0]);
    e.w32(0xf8a384u, x0.u[0]);
    e.w32(0xf8a388u, x0.u[0]);
    e.w32(0xf8a38cu, x0.u[0]);
    if (!zf) goto L_9aa062;
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a390u, eax);
    e.w32(0xf8a380u, x0.u[0]);
    e.w32(0xf8a384u, x0.u[0]);
    e.w32(0xf8a388u, x0.u[0]);
    e.w32(0xf8a38cu, x0.u[0]);
L_9aa062:;
    s0 = ld(e.rf(0xce38b8u));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xf8a380u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = 0xf8a380u;
    e.swf(esp, st32(s0));
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9aa081u); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9aa081u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
    edi = e.r32(esi + 0x3fcu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9aa097;
    ecx = edi;
    { e.retslot(esp - 4, 0x9aa097u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9aa097u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9aa097:;
    s0 = ld(e.rf(edi + 0x9e8u));
    eax = edi + 0xccu;
    e.swf(esp + 0x14u, st32(s0));
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    s0 = ld(e.rf(eax + 0x10u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(eax + 0x14u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x18u)));
    eax = e.r32(0xf8a3ccu);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp + 0x2cu, st32(s0));
    if (!zf) goto L_9aa192;
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a3bcu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8a3ccu, eax);
    e.w32(0xf8a3c0u, x0.u[0]);
    e.w32(0xf8a3c4u, x1.u[0]);
    e.w32(0xf8a3c8u, x0.u[0]);
    goto L_9aa19a;
L_9aa192:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_9aa19a:;
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9aa1c9;
    x2 = X{{0u, 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a3ccu, eax);
    e.w32(0xf8a3bcu, x2.u[0]);
    e.w32(0xf8a3c0u, x0.u[0]);
    e.w32(0xf8a3c4u, x1.u[0]);
    e.w32(0xf8a3c8u, x0.u[0]);
L_9aa1c9:;
    ecx = e.r32(0xf8a3bcu);
    edx = e.r32(0xf8a3c0u);
    edi = e.r32(0xf8a3c4u);
    ebx = e.r32(0xf8a3c8u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, edi);
    e.w32(eax + 0xcu, ebx);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, edi);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.w32(eax + 0xcu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x9aa20eu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x9aa20eu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    esi = e.r32(esi + 0x3fcu);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9aa224;
    ecx = esi;
    { e.retslot(esp - 4, 0x9aa224u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9aa224u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9aa224:;
    s0 = ld(e.rf(esi + 0x9e4u));
    eax = esi + 0xccu;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x8u)));
    eax = e.r32(0xf8a3e0u);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x2cu, st32(s0));
    if (!zf) goto L_9aa31e;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8a3d0u, x0.u[0]);
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a3d4u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8a3e0u, eax);
    e.w32(0xf8a3d8u, x0.u[0]);
    e.w32(0xf8a3dcu, x0.u[0]);
    goto L_9aa326;
L_9aa31e:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_9aa326:;
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9aa35d;
    x1 = X{{0u, 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a3d0u, x1.u[0]);
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(0xf8a3e0u, eax);
    e.w32(0xf8a3d4u, x1.u[0]);
    e.w32(0xf8a3d8u, x0.u[0]);
    e.w32(0xf8a3dcu, x0.u[0]);
L_9aa35d:;
    ecx = e.r32(0xf8a3d0u);
    edx = e.r32(0xf8a3d4u);
    esi = e.r32(0xf8a3d8u);
    edi = e.r32(0xf8a3dcu);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, esi);
    e.w32(eax + 0xcu, edi);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, esi);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.w32(eax + 0xcu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x9aa3a2u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x9aa3a2u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
L_9aa3a2:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x880000 BSP_Landscape_TickTerrain: 37 lenh exe, ret 0x4
template <int PC, class E> CallRet l_880000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.srf(esp + 0x4u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x3dcu)));
    ecx = e.r32(esi + 0x3d4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(esi + 0x3dcu, st32(s0));
    if (zf) goto L_880030;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88002eu); CallRet r = e.call(0xbb0a90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88002eu, 1); edx = r.edx; esp += 4; }   // BSP_CoastMesh_SetTime
    goto L_880032;
L_880030:;
L_880032:;
    ecx = e.r32(esi + 0x3d8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_88004b;
    s0 = ld(e.rf(esi + 0x3dcu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88004bu); CallRet r = e.call(0xbaec50u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88004bu, 1); edx = r.edx; esp += 4; }   // BSP_Coastline_SetTime
L_88004b:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19fcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3d0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x880062u); CallRet r = e.call(0xada0c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x880062u, 1); edx = r.edx; esp += 4; }   // BSP_Landscape_TickTerrainNoOp
    ecx = e.r32(esi + 0x3ccu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_880077;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x38u);
    esi = (u32)(esi + 0x74u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x880077u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x880077u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_880077:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x882ac0 BSP_Landscape_LoadTerrain: 1003 lenh exe, ret 0x4
template <int PC, class E> CallRet l_882ac0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc97062u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1e8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, esi);
    { e.retslot(esp - 4, 0x882aeau); CallRet r = e.call(0x8826f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882aeau, 0); eax = r.eax; edx = r.edx; }   // BSP_Landscape_ReleaseTerrain
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.w8(esi + 0x3e1u, (u8)ebx);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882b07u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882b07u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebp = e.sr32(esp + 0x24u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_882b25;
    eax = e.sr32(esp + 0x20u);
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7894u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882b22u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882b22u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_882b25:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x210u);
    e.sw32(esp + 0x208u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882b42u); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882b42u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    esi = eax;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882b59u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882b59u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_882b77;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882b74u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882b74u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_882b77:;
    ecx = e.sr32(esp + 0x208u);
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882b8du); CallRet r = e.call(0x467cf0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882b8du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindHeader
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_882b93;
    esi = eax;
L_882b93:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_882bae;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882ba7u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882ba7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882baeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882baeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882bae:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x200u, 0xffffffffu);
    if (zf) goto L_882bd4;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882bcdu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882bcdu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882bd4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882bd4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882bd4:;
    edi = e.sr32(esp + 0x208u);
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x148u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882bf3u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882bf3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x208u, 0x1u);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882c13u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882c13u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x14u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_882c31;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd0e6a8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882c2eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882c2eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_882c31:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = 0xd0e69cu;
    ecx = esp + 0x14cu;
    e.sw8(esp + 0x204u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882c4bu); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882c4bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x208u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882c67u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882c67u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x14cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x5u);
    if (zf) goto L_882c94;
    ecx = e.sr32(esp + 0x148u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882c8du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882c8du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882c94u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882c94u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882c94:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x6u);
    if (zf) goto L_882cb3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882cacu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882cacu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882cb3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882cb3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882cb3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x4cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882cc8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882cc8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_882ce6;
    ecx = e.sr32(esp + 0x40u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd0e694u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882ce3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882ce3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_882ce6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x208u, 0x7u);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882d03u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882d03u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x14u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x10u);
    if (zf) goto L_882d21;
    edx = ebp + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd0e684u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882d1eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882d1eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_882d21:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = 0xd0e69cu;
    ecx = esp + 0x154u;
    e.sw8(esp + 0x204u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882d3bu); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882d3bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xf4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x208u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882d57u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882d57u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x154u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0xbu);
    if (zf) goto L_882d84;
    ecx = e.sr32(esp + 0x150u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882d7du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882d7du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882d84u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882d84u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882d84:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0xcu);
    if (zf) goto L_882da3;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882d9cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882d9cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882da3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882da3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882da3:;
    { u32 V = 0xd4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882dadu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x882dadu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0xdu);
    if (zf) goto L_882e16;
    ebp = e.sr32(esp + 0x208u);
    esp = (u32)(esp - 0x8u);
    esi = esp;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, esp);
    e.w32(esi, ebx);
    e.w32(esi + 0x4u, ebx);
    if (zf) goto L_882e00;
    eax = e.r32(ebp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882de8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882de8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebp), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_882e00;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x882dfdu); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); e.popchk(0x882dfdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_882e00:;
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x19ecu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882e14u); CallRet r = e.call(0xadd290u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882e14u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_TerrainHeightField_Construct
    goto L_882e18;
L_882e16:;
    eax = 0u;
L_882e18:;
    ebp = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw8(esp + 0x208u, 0xcu);
    e.w32(ebp + 0x3d0u, eax);
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882e3fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882e3fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x14u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x10u);
    if (zf) goto L_882e5d;
    ecx = edi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd0e67cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882e5au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882e5au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_882e5d:;
    edx = e.sr32(esp + 0x208u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = 0xd0e66cu;
    ecx = esp + 0x164u;
    e.sw8(esp + 0x204u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882e7eu); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882e7eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xdcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x208u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882e9au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882e9au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x164u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x11u);
    if (zf) goto L_882ec7;
    ecx = e.sr32(esp + 0x160u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882ec0u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882ec0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882ec7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882ec7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882ec7:;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x12u);
    if (zf) goto L_882ee6;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = edi + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882edfu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882edfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882ee6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882ee6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882ee6:;
    ecx = e.r32(0x109ceecu);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x8u);
    edx = esp + 0xd8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882efbu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x882efbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_883a1b;
    { u32 V = 0xd0e67cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882f11u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x882f11u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    esi = e.sr32(esp + 0x208u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = 0xd0e66cu;
    ecx = esp + 0x15cu;
    e.sw8(esp + 0x204u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882f32u); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0x882f32u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xecu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x208u, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x882f4eu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x882f4eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    eax = e.sr32(esp + 0x15cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x16u);
    if (zf) goto L_882f7b;
    ecx = e.sr32(esp + 0x158u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882f74u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882f74u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882f7bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882f7bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882f7b:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x17u);
    if (zf) goto L_882fa2;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882f9bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882f9bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882fa2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882fa2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882fa2:;
    eax = e.sr32(esp + 0xecu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_882fb2;
    eax = 0xf878e8u;
L_882fb2:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x882fbcu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x882fbcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x10u;
    e.sw8(esp + 0x200u, 0x18u);
    { e.retslot(esp - 4, 0x882fcdu); CallRet r = e.call(0x7188a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882fcdu, 0); eax = r.eax; edx = r.edx; }   // BSP_Resource_LoadWithGameFactory
    e.w32(ebp + 0x41cu, eax);
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x17u);
    if (zf) goto L_882ffa;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x882ff3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x882ff3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x882ffau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x882ffau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_882ffa:;
    ecx = e.r32(ebp + 0x41cu);
    s0 = 1.0;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x88300eu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x88300eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(ebp + 0x420u, eax);
    ecx = ebp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    s0 = ld(e.rf(ecx + 0x7128u));
    esp = (u32)(esp - 0x8u);
    s0 = xsub<PC>(s0, ld(e.rf(ecx + 0x711cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(ecx + 0x7124u));
    s0 = xsub<PC>(s0, ld(e.rf(ecx + 0x7130u)));
    ecx = e.r32(ebp + 0x3d0u);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x88305du); CallRet r = e.call(0xade820u, ecx, A, 5, RET_EAX, edx); e.popchk(0x88305du, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_TerrainHeightField_AttachModel
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x19f0u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8830c3;
    ecx = e.r32(ebp + 0x3d0u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0x883077u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883077u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(eax);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    eax = e.r32(edx + 0x10u);
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x883083u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x883083u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.w32(ebp + 0x3ccu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883091u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883091u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ecx + 0x19f0u);
    eax = e.r32(ebp + 0x3ccu);
    ecx = e.r32(edx + 0xa8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8830afu); CallRet r = e.call(0xba1370u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8830afu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanWaveField_AddTerrainCoverage
    ecx = e.r32(ebp + 0x3d0u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0x8830bcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8830bcu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0x8830c3u); CallRet r = e.call(0x882420u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8830c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_Landscape_ApplyOceanWaveDamp
L_8830c3:;
    { u32 V = 0x1acu; esp -= 4; e.sw32(esp, V); }
    e.w8(ebp + 0x3e1u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8830d4u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x8830d4u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x19u);
    if (zf) goto L_8830f8;
    ecx = e.r32(ebp + 0x420u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8830f6u); CallRet r = e.call(0x7135c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8830f6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_UnitPartInstance_Construct
    goto L_8830fa;
L_8830f8:;
    eax = 0u;
L_8830fa:;
    esi = e.r32(ebp + 0x420u);
    esi = (u32)(esi + 0x4cu);
    e.w32(ebp + 0x418u, eax);
    edi = e.r32(esi + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw8(esp + 0x200u, 0x17u);
    if ((cf||zf)) goto L_88311e;
    { e.retslot(esp - 4, 0x88311eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x88311eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_88311e:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x14u, edi);
L_883131:;
    esi = e.r32(ebp + 0x420u);
    edi = e.r32(esi + 0x54u);
    esi = (u32)(esi + 0x4cu);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_883152;
    { e.retslot(esp - 4, 0x883147u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883147u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_883152:;
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_88315e;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_88316e;
L_88315e:;
    { e.retslot(esp - 4, 0x883163u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883163u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_88316e:;
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883507;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_88318e;
    { e.retslot(esp - 4, 0x883183u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883183u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_88318e:;
    edx = e.sr32(esp + 0x14u);
    eax = e.sr32(esp + 0x10u);
    { u32 A = edx, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8831ab;
    { e.retslot(esp - 4, 0x8831a0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8831a0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_8831ab:;
    ecx = e.sr32(esp + 0x14u);
    esi = e.r32(ecx);
    e.sw32(esp + 0x108u, 0x4u);
    e.sw32(esp + 0xf8u, x0.u[0]);
    e.sw32(esp + 0xfcu, x0.u[0]);
    e.sw32(esp + 0x100u, ebx);
    e.sw32(esp + 0x104u, ebx);
    e.sw32(esp + 0x10cu, ebx);
    e.sw32(esp + 0x130u, x1.u[0]);
    e.sw32(esp + 0x120u, x1.u[0]);
    e.sw32(esp + 0x110u, x1.u[0]);
    e.sw32(esp + 0x12cu, x0.u[0]);
    e.sw32(esp + 0x128u, x0.u[0]);
    e.sw32(esp + 0x124u, x0.u[0]);
    e.sw32(esp + 0x11cu, x0.u[0]);
    e.sw32(esp + 0x118u, x0.u[0]);
    e.sw32(esp + 0x114u, x0.u[0]);
    e.sw32(esp + 0x13cu, x0.u[0]);
    e.sw32(esp + 0x138u, x0.u[0]);
    e.sw32(esp + 0x134u, x0.u[0]);
    { u32 A = e.r32(esi + 0x8u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8834e0;
    edx = esi + 0xcu;
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x90u, x0.u[0]);
    e.sw32(esp + 0x8cu, x0.u[0]);
    e.sw32(esp + 0xa0u, x0.u[0]);
    e.sw32(esp + 0x9cu, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    e.sw32(esp + 0xa8u, x0.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    x0 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    e.sw32(esp + 0x100u, 0x1u);
    e.sw32(esp + 0x10cu, edx);
    e.sw32(esp + 0xc0u, ebx);
    e.sw32(esp + 0xc4u, ebx);
    e.sw32(esp + 0xc8u, ebx);
    e.sw8(esp + 0x48u, (u8)ebx);
    e.sw32(esp + 0x4cu, x1.u[0]);
    e.sw32(esp + 0x50u, x1.u[0]);
    e.sw32(esp + 0x54u, x1.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    e.sw32(esp + 0x7cu, x1.u[0]);
    e.sw32(esp + 0x6cu, x1.u[0]);
    e.sw32(esp + 0x5cu, x1.u[0]);
    e.sw32(esp + 0xa4u, ebx);
    e.sw32(esp + 0xb0u, x0.u[0]);
    e.sw32(esp + 0xb4u, x0.u[0]);
    e.sw32(esp + 0xbcu, ebx);
    e.sw32(esp + 0xb8u, ebx);
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x1au);
    if (!zf) goto L_88337d;
    ecx = ebp;
    { e.retslot(esp - 4, 0x88337du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x88337du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_88337d:;
    eax = ebp + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88338du); CallRet r = e.call(0xc336c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88338du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // 
    s0 = ld(e.rf(esi + 0x14u));
    e.swf(esp + 0xccu, st32(s0));
    eax = e.sr32(esp + 0xc8u);
    { u32 A = e.sr32(esp + 0xc4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(esi + 0x18u));
    e.swf(esp + 0xd0u, st32(s0));
    s0 = ld(e.rf(esi + 0x1cu));
    e.swf(esp + 0xd4u, st32(s0));
    s0 = ld(e.srf(esp + 0xccu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0xd0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x84u)));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.srf(esp + 0xd4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x88u)));
    e.swf(esp + 0x88u, st32(s0));
    if (!zf) goto L_88345b;
    eax = eax + eax + 0x2u;
    e.sw32(esp + 0xc8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88340fu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x88340fu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.sr32(esp + 0xc4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_883440;
    ecx = esi;
L_883421:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883431;
    edx = e.sr32(esp + 0xc0u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_883431:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0xc4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_883421; }
L_883440:;
    eax = e.sr32(esp + 0xc0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883454;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883451u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883451u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_883454:;
    e.sw32(esp + 0xc0u, esi);
L_88345b:;
    eax = e.sr32(esp + 0xc0u);
    ecx = e.sr32(esp + 0xc4u);
    eax = eax + ecx * 4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883479;
    edx = esp + 0xf8u;
    e.w32(eax, edx);
L_883479:;
    eax = 0x1u;
    e.sw32(esp + 0xc4u, (u32)(e.sr32(esp + 0xc4u) + eax));
    e.sw32(esp + 0xa4u, (u32)(e.sr32(esp + 0xa4u) | eax));
    eax = e.r32(0xe188a8u);
    edx = esp + 0x48u;
    e.sw32(esp + 0xbcu, ebp);
    ecx = e.r32(eax + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8834a5u); CallRet r = e.call(0xc5d580u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8834a5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // Dyn_World_CreateBody
    e.sw32(esp + 0x18u, eax);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp + 0x364u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8834b9u); CallRet r = e.call(0x4216b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8834b9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0xc0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x17u);
    if (zf) goto L_8834d5;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8834d2u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8834d2u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_8834d5:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
L_8834e0:;
    ecx = e.sr32(esp + 0x10u);
    edx = e.sr32(esp + 0x14u);
    { u32 A = edx, B = (u32)(e.r32(ecx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_8834fd;
    { e.retslot(esp - 4, 0x8834f2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8834f2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_8834fd:;
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x8u));
    e.tick(); goto L_883131;
L_883507:;
    eax = e.sr32(esp + 0x1cu);
    ebp = e.r32(eax + 0x3d0u);
    ecx = ebp;
    { e.retslot(esp - 4, 0x883518u); CallRet r = e.call(0xadac30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883518u, 0); edx = r.edx; eax = r.eax; }   // 
    esi = eax;
    ecx = ebp;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0x883525u); CallRet r = e.call(0xadac40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883525u, 0); edx = r.edx; eax = r.eax; }   // 
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x20u, eax);
    e.sw32(esp + 0x2cu, ebx);
    if ((zf||sf!=of)) goto L_8839e8;
    e.sw32(esp + 0x30u, ebx);
    edi = 0x21u;
    edi = edi;
L_883540:;
    ecx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    if ((zf||sf!=of)) goto L_8839cd;
    e.sw32(esp + 0x3cu, ebx);
L_883552:;
    edx = e.r32(ebp + 0x38u);
    eax = e.r32(ebp + 0x40u);
    edx = edx * ecx;
    edx = (u32)(edx + e.sr32(esp + 0x2cu));
    esi = e.r32(eax + edx * 4);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8839a5;
    ecx = esi;
    { e.retslot(esp - 4, 0x883571u); CallRet r = e.call(0xadea70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883571u, 0); edx = r.edx; eax = r.eax; }   // 
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x94u, x1.u[0]);
    e.sw32(esp + 0x98u, x1.u[0]);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x58u, 0x5u);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, ebx);
    e.sw32(esp + 0x54u, ebx);
    e.sw32(esp + 0x8cu, ebx);
    e.sw32(esp + 0x90u, ebx);
    e.sw32(esp + 0xa4u, ebx);
    e.sw32(esp + 0xa8u, ebx);
    e.sw32(esp + 0x7cu, x1.u[0]);
    e.sw32(esp + 0x6cu, x1.u[0]);
    e.sw32(esp + 0x5cu, x1.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    eax = e.r32(eax + 0xcu);
    ecx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_883660;
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_88367c;
    ecx = esi;
    { e.retslot(esp - 4, 0x883634u); CallRet r = e.call(0xadea70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883634u, 0); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(eax + 0x40u);
    e.sw32(esp + 0xa8u, 0x1u);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x9cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0xa0u, x0.u[0]);
    goto L_883671;
L_883660:;
    ecx = esi;
    { e.retslot(esp - 4, 0x883667u); CallRet r = e.call(0xadea70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883667u, 0); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(eax + 0x34u);
    e.sw32(esp + 0xa8u, ebx);
L_883671:;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
L_88367c:;
    x2 = X{{e.r32(0xd0e658u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x198u, x0.u[0]);
    e.sw32(esp + 0x194u, x0.u[0]);
    e.sw32(esp + 0x190u, x0.u[0]);
    e.sw32(esp + 0x188u, x0.u[0]);
    e.sw32(esp + 0x184u, x0.u[0]);
    e.sw32(esp + 0x180u, x0.u[0]);
    e.sw32(esp + 0x1a8u, x0.u[0]);
    e.sw32(esp + 0x1a4u, x0.u[0]);
    e.sw32(esp + 0x1a0u, x0.u[0]);
    e.sw32(esp + 0x1b4u, x0.u[0]);
    e.sw32(esp + 0x1b0u, x0.u[0]);
    e.sw32(esp + 0x1acu, x0.u[0]);
    e.sw32(esp + 0x1c0u, x0.u[0]);
    e.sw32(esp + 0x1bcu, x0.u[0]);
    e.sw32(esp + 0x1b8u, x0.u[0]);
    e.sw32(esp + 0x1c8u, x0.u[0]);
    e.sw32(esp + 0x1ccu, x0.u[0]);
    x0 = X{{e.r32(0xce3804u), 0u, 0u, 0u}};
    e.sw32(esp + 0xa4u, ecx);
    e.sw32(esp + 0x94u, x2.u[0]);
    e.sw32(esp + 0x98u, x2.u[0]);
    e.sw32(esp + 0x8cu, edi);
    e.sw32(esp + 0x90u, edi);
    e.sw32(esp + 0x50u, 0x8u);
    e.sw32(esp + 0x1e0u, ebx);
    e.sw32(esp + 0x1e4u, ebx);
    e.sw8(esp + 0x168u, (u8)ebx);
    e.sw32(esp + 0x16cu, x1.u[0]);
    e.sw32(esp + 0x170u, x1.u[0]);
    e.sw32(esp + 0x174u, x1.u[0]);
    e.sw32(esp + 0x178u, x1.u[0]);
    e.sw32(esp + 0x19cu, x1.u[0]);
    e.sw32(esp + 0x18cu, x1.u[0]);
    e.sw32(esp + 0x17cu, x1.u[0]);
    e.sw32(esp + 0x1c4u, ebx);
    e.sw32(esp + 0x1d0u, x0.u[0]);
    e.sw32(esp + 0x1d4u, x0.u[0]);
    e.sw32(esp + 0x1dcu, ebx);
    e.sw32(esp + 0x1d8u, ebx);
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x204u, 0x1bu);
    e.sw32(esp + 0x1ecu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8837efu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x8837efu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.sr32(esp + 0x1e4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_883820;
    ecx = esi;
L_883801:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883811;
    edx = e.sr32(esp + 0x1e0u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_883811:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x1e4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_883801; }
L_883820:;
    eax = e.sr32(esp + 0x1e0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883834;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883831u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883831u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_883834:;
    eax = e.sr32(esp + 0x1e4u);
    eax = esi + eax * 4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1e0u, esi);
    if (zf) goto L_88384f;
    ecx = esp + 0x48u;
    e.w32(eax, ecx);
L_88384f:;
    s0 = (double)(i32)e.sr32(esp + 0x30u);
    esi = e.sr32(esp + 0x1cu);
    ecx = 0x10u;
    esi = (u32)(esi + 0x74u);
    e.swf(esp + 0x1ecu, st32(s0));
    edi = esp + 0xf8u;
    s0 = (double)(i32)e.sr32(esp + 0x3cu);
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    e.swf(esp + 0x1f4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x80u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(ebp + 0x84u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1ecu)));
    eax = 0x1u;
    e.swf(esp + 0x34u, st32(s0));
    e.sw32(esp + 0x1e4u, (u32)(e.sr32(esp + 0x1e4u) + eax));
    s0 = 0.0;
    e.sw32(esp + 0x1c4u, (u32)(e.sr32(esp + 0x1c4u) | eax));
    s0 = xadd<PC>(s0, s0);
    edx = esp + 0xf8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x180u;
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1f8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x12cu)));
    e.swf(esp + 0x12cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x130u)));
    e.swf(esp + 0x130u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x134u)));
    e.swf(esp + 0x134u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883911u); CallRet r = e.call(0xc336c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883911u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // 
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x18u);
    edx = esp + 0x168u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883926u); CallRet r = e.call(0xc5d580u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883926u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // Dyn_World_CreateBody
    esi = e.sr32(esp + 0x1cu);
    ecx = e.r32(esi + 0x378u);
    esi = (u32)(esi + 0x374u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, eax);
    if (!zf) goto L_883942;
    edi = 0u;
    goto L_88394a;
L_883942:;
    edi = e.r32(esi + 0x8u);
    edi = (u32)(edi - ecx);
    { u32 A = edi; u32 R = (u32)((i32)A >> 2); edi = R; }
L_88394a:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_883967;
    edx = e.r32(esi + 0xcu);
    edx = (u32)(edx - ecx);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_883967;
    ecx = e.r32(esi + 0x8u);
    e.w32(ecx, eax);
    ecx = (u32)(ecx + 0x4u);
    e.w32(esi + 0x8u, ecx);
    goto L_883989;
L_883967:;
    edi = e.r32(esi + 0x8u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_883973;
    { e.retslot(esp - 4, 0x883973u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883973u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_883973:;
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x883989u); CallRet r = e.call(0x420830u, ecx, A, 4, RET_EAX, edx); e.popchk(0x883989u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_883989:;
    eax = e.sr32(esp + 0x1e0u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x17u);
    if (zf) goto L_8839a5;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8839a2u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8839a2u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_8839a5:;
    ecx = e.sr32(esp + 0x18u);
    eax = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x3cu, (u32)(e.sr32(esp + 0x3cu) + 0x12cu));
    ecx = (u32)(ecx + 0x1u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    edi = 0x21u;
    if ((sf!=of)) { e.tick(); goto L_883552; }
    esi = e.sr32(esp + 0x10u);
L_8839cd:;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x30u, (u32)(e.sr32(esp + 0x30u) + 0x12cu));
    ecx = (u32)(ecx + 0x1u);
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x2cu, ecx);
    if ((sf!=of)) { e.tick(); goto L_883540; }
L_8839e8:;
    ecx = e.sr32(esp + 0xecu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x12u);
    if (zf) goto L_883a82;
    eax = e.sr32(esp + 0xe8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883a12u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883a12u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883a19u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883a19u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    goto L_883a82;
L_883a1b:;
    s0 = ld(e.rf(0xcedd44u));
    eax = e.r32(0xe188a8u);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0xcu, st32(s0));
    edx = esp + 0x100u;
    s0 = 0.0;
    ecx = esp + 0xf0u;
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x7128u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x711cu)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x7124u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x7130u)));
    eax = esp + 0x50u;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebp + 0x3d0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x883a82u); CallRet r = e.call(0xadda60u, ecx, A, 7, RET_EAX, edx); e.popchk(0x883a82u, 7); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_TerrainHeightField_LoadTdt
L_883a82:;
    edx = e.sr32(esp + 0x208u);
    esi = e.sr32(esp + 0x1cu);
    ecx = e.r32(esi + 0x3d0u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x883a99u); CallRet r = e.call(0xadac90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x883a99u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TerrainRenderObject_LoadFoliageDefault
    ecx = e.r32(esi + 0x3d0u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x40u);
    { e.retslot(esp - 4, 0x883aa6u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883aa6u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { e.retslot(esp - 4, 0x883aadu); CallRet r = e.call(0x881600u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883aadu, 0); eax = r.eax; edx = r.edx; }   // BSP_Landscape_BindTerrainMaterialParams
    eax = e.sr32(esp + 0xdcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0xcu);
    if (zf) goto L_883ada;
    ecx = e.sr32(esp + 0xd8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883ad3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883ad3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883adau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883adau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883ada:;
    ecx = e.sr32(esp + 0xf4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x7u);
    if (zf) goto L_883b07;
    eax = e.sr32(esp + 0xf0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883b00u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883b00u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883b07u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883b07u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883b07:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x6u);
    if (zf) goto L_883b2e;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883b27u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883b27u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883b2eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883b2eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883b2e:;
    ecx = e.sr32(esp + 0xe4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x200u, 0x1u);
    if (zf) goto L_883b5b;
    eax = e.sr32(esp + 0xe0u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883b54u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883b54u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883b5bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883b5bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883b5b:;
    ecx = e.sr32(esp + 0x144u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x200u, 0xffffffffu);
    if (zf) goto L_883b8b;
    eax = e.sr32(esp + 0x140u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x883b84u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x883b84u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x883b8bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x883b8bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_883b8b:;
    ecx = e.sr32(esp + 0x1f8u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1f4u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa8aeb0 BSP_DirectionalShadow_FitSingleView_Provisional: 489 lenh exe, ret 0xc
template <int PC, class E> CallRet l_a8aeb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x158u);
    x0 = X{{e.r32(0xce3d08u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w32(esi + 0x390u, x0.u[0]);
    x0 = X{{e.r32(0xce386cu), 0u, 0u, 0u}};
    e.w32(esi + 0x394u, x0.u[0]);
    x0 = X{{e.r32(0xce3ae8u), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x398u, x0.u[0]);
    x0 = X{{e.r32(0xcfd710u), 0u, 0u, 0u}};
    eax = esp + 0x30u;
    e.w32(esi + 0x39cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    edi = esi + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x34u, x1.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x1.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x1.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8af76u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8af76u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0x30u;
    ebx = esi + 0x144u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x34u, x1.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x1.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x1.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8aff3u); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8aff3u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    eax = e.r32(esi + 0xcu);
    ebp = e.r32(eax);
    e.sw32(esp + 0x10u, eax);
    { e.retslot(esp - 4, 0xa8b001u); CallRet r = e.call(0xb7aae0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8b001u, 0); edx = r.edx; eax = r.eax; }   // BSP_Render_GetOverrideContextWord
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(ebp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8b00bu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8b00bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8b0e6;
    edx = e.r32(esi + 0xcu);
    edx = (u32)(edx + 0x1e0u);
    ecx = esp + 0x14u;
    { e.retslot(esp - 4, 0xa8b025u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8b025u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x38u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x3cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x40u, st32(s0));
    x0 = X{{e.r32(esi + 0x3cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = ld(e.rf(0xd5b564u));
    e.swf(esp, st32(s0));
    if (cf) goto L_a8b07c;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8b053u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8b053u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8b074;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    goto L_a8b0aa;
L_a8b074:;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    goto L_a8b0aa;
L_a8b07c:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8b081u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0xa8b081u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    s0 = -s0;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8b0a4;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    goto L_a8b0aa;
L_a8b0a4:;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
L_a8b0aa:;
    x1 = X{{e.r32(esi + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x40u), 0u, 0u, 0u}};
    edx = esp + 0x14u;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    { e.retslot(esp - 4, 0xa8b0d3u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8b0d3u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x3cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x40u, st32(s0));
    goto L_a8b100;
L_a8b0e6:;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x0.u[0]);
    e.w32(esi + 0x3cu, x1.u[0]);
    e.w32(esi + 0x40u, x0.u[0]);
L_a8b100:;
    ebp = e.r32(esi + 0x30u);
    { u8 A = e.r8(ebp + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8b110;
    ecx = ebp;
    { e.retslot(esp - 4, 0xa8b110u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8b110u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_a8b110:;
    s0 = ld(e.rf(ebp + 0x120u));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x70u, st32(s0));
    x0 = X{{e.r32(ebp + 0x124u), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x38u));
    e.sw32(esp + 0x74u, x0.u[0]);
    s1 = e.r64f(0xce4bd8u);
    x0 = X{{e.r32(ebp + 0x128u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, s1);
    e.sw32(esp + 0x78u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x20u, st32(s1));
    eax = esp;
    s1 = ld(e.rf(esi + 0x3cu));
    edx = esp + 0xe8u;
    s1 = xmul<PC>(s1, s0);
    ecx = esp + 0xf4u;
    e.swf(esp + 0x24u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x40u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x7cu)));
    e.swf(esp + 0xe8u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.swf(esp + 0xecu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x84u)));
    e.swf(esp + 0xf0u, st32(s0));
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x0.u[0]);
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xa8b1c0u); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0xa8b1c0u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    ecx = esp + 0xe8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x20u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8b1d0u); CallRet r = e.call(0xb71490u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8b1d0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewMatrix
    eax = e.sr32(esp + 0x170u);
    x1 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    x2 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0x174u);
    x3 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    x4 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x80u, x1.u[0]);
    e.sw32(esp + 0x8cu, x1.u[0]);
    e.sw32(esp + 0x98u, x1.u[0]);
    e.sw32(esp + 0xa4u, x1.u[0]);
    x1 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x84u, x2.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x90u, x3.u[0]);
    e.sw32(esp + 0x94u, x4.u[0]);
    e.sw32(esp + 0x9cu, x3.u[0]);
    e.sw32(esp + 0xa0u, x4.u[0]);
    e.sw32(esp + 0xa8u, x2.u[0]);
    e.sw32(esp + 0xacu, x0.u[0]);
    e.sw32(esp + 0xb0u, x1.u[0]);
    e.sw32(esp + 0xb4u, x2.u[0]);
    e.sw32(esp + 0xb8u, x0.u[0]);
    e.sw32(esp + 0xbcu, x1.u[0]);
    e.sw32(esp + 0xc0u, x3.u[0]);
    e.sw32(esp + 0xc4u, x4.u[0]);
    e.sw32(esp + 0xc8u, x1.u[0]);
    e.sw32(esp + 0xccu, x3.u[0]);
    e.sw32(esp + 0xd0u, x4.u[0]);
    e.sw32(esp + 0xd4u, x1.u[0]);
    e.sw32(esp + 0xd8u, x2.u[0]);
    ebp = esp + 0x7cu;
    e.sw32(esp + 0x10u, 0x8u);
    goto L_a8b2e0;
L_a8b2e0:;
    edx = esp + 0xe8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8b2f4u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8b2f4u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.rf(eax));
    e.wf(ebp, st32(s0));
    ebp = (u32)(ebp + 0xcu);
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x10u, R); (void)R; }
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ebp - 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ebp - 0x4u, st32(s0));
    if (!zf) { e.tick(); goto L_a8b2e0; }
    x0 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0x80u), 0u, 0u, 0u}};
    x2 = X{{e.sr32(esp + 0x84u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x18u, x1.u[0]);
    e.sw32(esp + 0x1cu, x2.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x2cu, x2.u[0]);
    ecx = esp + 0x8cu;
    edx = 0x7u;
    goto L_a8b360;
L_a8b360:;
    s0 = ld(e.rf(ecx - 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    x2 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8b37f;
    e.sw32(esp + 0x14u, x2.u[0]);
L_a8b37f:;
    s1 = ld(e.rf(ecx));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x18u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8b39d;
    e.sw32(esp + 0x18u, x1.u[0]);
L_a8b39d:;
    s2 = ld(e.rf(ecx + 0x4u));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s3 = ld(e.srf(esp + 0x1cu));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8b3bc;
    e.sw32(esp + 0x1cu, x0.u[0]);
L_a8b3bc:;
    s3 = ld(e.srf(esp + 0x24u));
    { double T = s3; s3 = s0; s0 = T; }
    { double A = s3, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    if ((cf||zf)) goto L_a8b3ce;
    e.sw32(esp + 0x24u, x2.u[0]);
L_a8b3ce:;
    s2 = ld(e.srf(esp + 0x28u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8b3e0;
    e.sw32(esp + 0x28u, x1.u[0]);
L_a8b3e0:;
    s1 = ld(e.srf(esp + 0x2cu));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a8b3f2;
    e.sw32(esp + 0x2cu, x0.u[0]);
L_a8b3f2:;
    ecx = (u32)(ecx + 0xcu);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (!zf) { e.tick(); goto L_a8b360; }
    s0 = ld(e.srf(esp + 0x2cu));
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x18u);
    e.swf(esp + 0x14u, st32(s0));
    e.sw32(esp + 0x48u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x34u));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    ecx = esp + 0x140u;
    s0 = ld(e.srf(esp + 0x40u));
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.swf(esp + 0xcu, st32(s0));
    e.sw32(esp + 0x50u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x30u));
    e.sw32(esp + 0x54u, x0.u[0]);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x58u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x3cu));
    e.sw32(esp + 0x5cu, x1.u[0]);
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x60u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x2cu));
    e.sw32(esp + 0x64u, x0.u[0]);
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x1.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xa8b4b5u); CallRet r = e.call(0xb62a10u, ecx, A, 6, RET_EAX, edx); e.popchk(0xa8b4b5u, 6); edx = r.edx; eax = r.eax; esp += 24; }   // BSP_Matrix_OrthoOffCenterLH
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x80u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x130u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8b4ceu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8b4ceu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = e.r32(esi + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8b4d7u); CallRet r = e.call(0xb6fd60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8b4d7u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetProjectionMatrix
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = s0;
    x0 = X{{0u, 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x1cu));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s3 = s2;
    eax = esp + 0x30u;
    s1 = xsub<PC>(s1, s3);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s3 = 1.0;
    ecx = esp + 0x80u;
    s1 = xdiv<PC>(s3, s1);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf0u;
    e.sw32(esp + 0x38u, x1.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x1.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x74u, x1.u[0]);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x60u, st32(s2));
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x70u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8b571u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8b571u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = e.r32(esi + 0x20u);
    { e.retslot(esp - 4, 0xa8b579u); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8b579u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    s0 = ld(e.rf(eax));
    e.wf(edi, st32(s0));
    edx = esi + 0x244u;
    s0 = ld(e.rf(eax + 0x4u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.wf(edi + 0x4u, st32(s0));
    ecx = edi;
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edi + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(edi + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(edi + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(edi + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(edi + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(edi + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(edi + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(edi + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(edi + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(edi + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(edi + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(edi + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(edi + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.wf(edi + 0x3cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8b5eau); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8b5eau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    s0 = ld(e.rf(eax));
    e.wf(ebx, st32(s0));
    x0 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    s0 = ld(e.rf(eax + 0x4u));
    x1 = X{{e.sr32(esp + 0x88u), 0u, 0u, 0u}};
    e.wf(ebx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ebx + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(ebx + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(ebx + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(ebx + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(ebx + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(ebx + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(ebx + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(ebx + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(ebx + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(ebx + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(ebx + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(ebx + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x38u));
    e.wf(ebx + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    e.wf(ebx + 0x3cu, st32(s0));
    e.w32(esi + 0x3acu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x80u), 0u, 0u, 0u}};
    e.w32(esi + 0x3b8u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    e.w32(esi + 0x3b0u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x84u), 0u, 0u, 0u}};
    e.w32(esi + 0x3bcu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x90u), 0u, 0u, 0u}};
    e.w32(esi + 0x3b4u, x0.u[0]);
    e.w32(esi + 0x3c0u, x1.u[0]);
    x2 = X{{e.sr32(esp + 0x98u), 0u, 0u, 0u}};
    x3 = X{{e.sr32(esp + 0xa8u), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0x94u), 0u, 0u, 0u}};
    x4 = X{{e.sr32(esp + 0xb8u), 0u, 0u, 0u}};
    e.w32(esi + 0x3c8u, x2.u[0]);
    x2 = X{{e.sr32(esp + 0x9cu), 0u, 0u, 0u}};
    e.w32(esi + 0x3d8u, x3.u[0]);
    x3 = X{{e.sr32(esp + 0xacu), 0u, 0u, 0u}};
    e.w32(esi + 0x3ccu, x2.u[0]);
    x2 = X{{e.sr32(esp + 0xa0u), 0u, 0u, 0u}};
    e.w32(esi + 0x3dcu, x3.u[0]);
    x3 = X{{e.sr32(esp + 0xb0u), 0u, 0u, 0u}};
    e.w32(esi + 0x3d0u, x2.u[0]);
    x2 = X{{e.sr32(esp + 0xa4u), 0u, 0u, 0u}};
    e.w32(esi + 0x3e0u, x3.u[0]);
    x3 = X{{e.sr32(esp + 0xb4u), 0u, 0u, 0u}};
    e.w32(esi + 0x3c4u, x1.u[0]);
    e.w32(esi + 0x3d4u, x2.u[0]);
    e.w32(esi + 0x3e4u, x3.u[0]);
    e.w32(esi + 0x3e8u, x4.u[0]);
    e.w32(esi + 0x4acu, x0.u[0]);
    e.w32(esi + 0x4b0u, x1.u[0]);
    e.w32(esi + 0x4b4u, x2.u[0]);
    e.w32(esi + 0x4b8u, x3.u[0]);
    s0 = ld(e.rf(esi + 0x4acu));
    ecx = e.r32(esi + 0x20u);
    e.wf(esi + 0x14cu, st32(s0));
    s0 = ld(e.rf(esi + 0x4b0u));
    eax = esi + 0x4acu;
    e.wf(esi + 0x15cu, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x4b4u));
    e.wf(esi + 0x16cu, st32(s0));
    s0 = ld(e.rf(esi + 0x4b8u));
    e.wf(esi + 0x17cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8b7b4u); CallRet r = e.call(0xb6fec0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8b7b4u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetContextDepthScalePointer
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x158u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xa9cf30 BSP_GuiListbox_ResetHighlight: 67 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a9cf30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0x8u);
    { u8 A = e.sr8(esp + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    e.w32(ebx + 0x124u, x0.u[0]);
    if (zf) goto L_a9d000;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa9cf53u); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9cf53u, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    ecx = e.r32(ebx + 0x118u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9cf61u); CallRet r = e.call(0xaa0f50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9cf61u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GuiManager_SelectHighlightWidget
    edx = e.r32(ebx + 0x100u);
    edi = e.r32(edx);
    esi = ebx + 0xfcu;
    e.sw32(esp + 0x18u, eax);
L_a9cf73:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(esi + 0x4u);
    e.sw32(esp + 0x10u, eax);
    if (zf) goto L_a9cf82;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a9cf87;
L_a9cf82:;
    { e.retslot(esp - 4, 0xa9cf87u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9cf87u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a9cf87:;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a9cfe8;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a9cf96;
    { e.retslot(esp - 4, 0xa9cf96u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9cf96u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a9cf96:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a9cfa0;
    { e.retslot(esp - 4, 0xa9cfa0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9cfa0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a9cfa0:;
    s0 = 0.0;
    edx = e.sr32(esp + 0x18u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(edi + 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9cfb2u); CallRet r = e.call(0xac0820u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9cfb2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_FitRelativeToSource
    ecx = e.sr32(esp + 0x18u);
    { e.retslot(esp - 4, 0xa9cfbbu); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9cfbbu, 0); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    s0 = ld(e.rf(ebx + 0x124u));
    s1 = ld(e.rf(eax));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_a9cfda;
    ecx = e.sr32(esp + 0x18u);
    { e.retslot(esp - 4, 0xa9cfd2u); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9cfd2u, 0); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    s0 = ld(e.rf(eax));
    e.wf(ebx + 0x124u, st32(s0));
L_a9cfda:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a9cfe4;
    { e.retslot(esp - 4, 0xa9cfe4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9cfe4u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a9cfe4:;
    edi = e.r32(edi);
    e.tick(); goto L_a9cf73;
L_a9cfe8:;
    ecx = e.sr32(esp + 0x1cu);
    s0 = ld(e.rf(ebx + 0x124u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa9cffeu); CallRet r = e.call(0xa9ceb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa9cffeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiListbox_SetField124
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
L_a9d000:;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xa04c70 BSP_AiMappedCache_EntryPresent_Provisional_00a04c70: 22 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a04c70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + eax * 4 + 0x10u);
    { u32 A = esi, B = (u32)(e.r32(ecx + 0x8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx + 0x4u;
    if ((sf!=of)) goto L_a04c8d;
    ecx = esi + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa04c8du); CallRet r = e.call(0x437bd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa04c8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_VehicleClassRegistry_ResizeCache
L_a04c8d:;
    edx = e.r32(edi);
    eax = e.r32(edx + esi * 4);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    eax = (u32)(eax & 0xf8a0bdu);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    edi = e.sr32(esp); esp += 4;
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa12fd0 BSP_AiCommand_Retreat_DebugDrawStripped: 36 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a12fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x4u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a13006;
    ecx = e.r32(eax + 0x5640u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ecx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a12ff4;
    { e.retslot(esp - 4, 0xa12ff4u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa12ff4u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a12ff4:;
    ecx = e.r32(edi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if (!zf) goto L_a13006;
    { e.retslot(esp - 4, 0xa13006u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa13006u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a13006:;
    edx = esp + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa13012u); CallRet r = e.call(0xa11530u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa13012u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AiCommand_RetreatPickDirection
    eax = e.r32(esi + 0x4u);
    { u32 A = e.r32(eax + 0x5644u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a13040;
    ecx = e.r32(eax + 0x5640u);
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a1302f;
    { e.retslot(esp - 4, 0xa1302fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa1302fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a1302f:;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a13040;
    { e.retslot(esp - 4, 0xa13040u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa13040u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a13040:;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xad7fe0 BSP_FoliageSystem_SetBushTextureName: 328 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ad7fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb9600u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    edi = e.sr32(esp + 0x40u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0x0u);
    if (zf) goto L_ad838e;
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad801cu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xad801cu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad838e;
    esi = ebx + 0x7cu;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad8039u); CallRet r = e.call(0x435c40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad8039u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_EqualsInsensitive
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad838e;
    eax = esp + 0x3cu;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x40u);
    e.w8(ebx + 0x4u, 0x1u);
    if (zf) goto L_ad8070;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad805cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad805cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8070;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad806du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad806du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad8070:;
    { u32 V = 0xd5d244u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad807eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xad807eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ebp = (u32)(ebp + 0xfffffffcu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x44u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8097u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8097u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x40u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad80adu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad80adu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    edi = ebx + 0x84u;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x3u);
    if (zf) goto L_ad80e2;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad80cau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad80cau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad80e2;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad80dfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad80dfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad80e2:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x2u);
    if (zf) goto L_ad8106;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad80ffu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad80ffu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8106u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8106u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8106:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x1u);
    if (zf) goto L_ad812a;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8123u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8123u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad812au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad812au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad812a:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x0u);
    if (zf) goto L_ad814e;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8147u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8147u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad814eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad814eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad814e:;
    { u32 V = 0xd5d23cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad815cu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xad815cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x44u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8172u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8172u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xcfef10u;
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x3cu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad8186u); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad8186u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x40u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad819cu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad819cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    edi = ebx + 0x8cu;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x7u);
    if (zf) goto L_ad81d1;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad81b9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad81b9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad81d1;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad81ceu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad81ceu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad81d1:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x6u);
    if (zf) goto L_ad81f5;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad81eeu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad81eeu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad81f5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad81f5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad81f5:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x5u);
    if (zf) goto L_ad8219;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8212u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8212u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8219u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8219u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8219:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x4u);
    if (zf) goto L_ad823d;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8236u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8236u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad823du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad823du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad823d:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x0u);
    if (zf) goto L_ad8261;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad825au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad825au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8261u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8261u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8261:;
    { u32 V = 0xd5d230u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad826fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xad826fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw8(esp + 0x44u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8285u); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8285u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xcfef10u;
    ecx = esp + 0x24u;
    e.sw8(esp + 0x3cu, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad8299u); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad8299u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x40u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad82afu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad82afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    edi = ebx + 0x94u;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0xbu);
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_ad82e5;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad82cdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad82cdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad82e5;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad82e2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad82e2u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad82e5:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0xau);
    if (zf) goto L_ad8309;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8302u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8302u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8309u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8309u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8309:;
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x9u);
    if (zf) goto L_ad832d;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8326u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8326u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad832du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad832du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad832d:;
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x8u);
    if (zf) goto L_ad8351;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad834au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad834au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8351u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8351u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8351:;
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x34u, 0x0u);
    if (zf) goto L_ad8375;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad836eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad836eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8375u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8375u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8375:;
    edx = e.sr32(esp + 0x3cu);
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, 0xffffffffu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    goto L_ad83a5;
L_ad838e:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x34u, 0xffffffffu);
    if (zf) goto L_ad83b1;
    ecx = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_ad83a5:;
    { e.retslot(esp - 4, 0xad83aau); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad83aau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad83b1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad83b1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad83b1:;
    ecx = e.sr32(esp + 0x2cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xad9fd0 BSP_Terrain_GetShaderName: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_ad9fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    { u32 V = 0xd5d2b8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x8u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad9feau); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xad9feau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x880ff0 BSP_LandscapePatch_EmitRow0EdgeIndices: 124 lenh exe, ret 0x8
template <int PC, class E> CallRet l_880ff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = 0x20u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x18u);
    edx = (u32)((i32)eax >> 31);
    if (!idiv32(eax, edx, esi)) return e.trap(0x880fffu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0xcu, 0x0u);
    ebx = eax;
    if ((zf||sf!=of)) goto L_881175;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ebx;
    { u32 A = ebp; u32 R = A << 5; ebp = R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + ebx);
    esi = ecx + 0x3f4u;
    edi = ebx + ebx;
    e.sw32(esp + 0x10u, ebx);
L_881030:;
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax + ebp);
    ecx = (u32)(u16)eax;
    edx = esp + 0x18u;
    e.sw32(esp + 0x18u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881049u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881049u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = ebx;
    eax = eax * e.sr32(esp + 0x14u);
    ecx = (u32)(u16)eax;
    edx = esp + 0x18u;
    e.sw32(esp + 0x18u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881063u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881063u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    { u8 A = e.sr8(esp + 0x24u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8810ae;
    eax = (u32)e.sr16(esp + 0x10u);
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88107fu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88107fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = e.sr32(esp + 0x10u);
    eax = edx + ebp;
    eax = (u32)(u16)eax;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881099u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881099u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = (u32)e.sr16(esp + 0x10u);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8810aeu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8810aeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
L_8810ae:;
    ecx = (u32)(u16)edi;
    edx = esp + 0x18u;
    e.sw32(esp + 0x18u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8810c1u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8810c1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = e.sr32(esp + 0x20u);
    eax = (u32)(eax + 0xfffffffeu);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_881155;
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax + ebp);
    ecx = (u32)(u16)eax;
    edx = esp + 0x18u;
    e.sw32(esp + 0x18u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8810ebu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8810ebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = (u32)(u16)edi;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8810feu); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8810feu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = edi + ebp;
    edx = (u32)(u16)eax;
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881114u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881114u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = edi + ebp;
    ecx = (u32)(u16)eax;
    edx = esp + 0x18u;
    e.sw32(esp + 0x18u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88112au); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88112au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    eax = (u32)(u16)edi;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x88113du); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x88113du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
    edx = edi + ebp;
    edx = (u32)(edx + ebx);
    eax = (u32)(u16)edx;
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x881155u); CallRet r = e.call(0x880a60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x881155u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PatchIndexList_Push
L_881155:;
    ecx = e.sr32(esp + 0x14u);
    eax = ebx + ebx;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + eax));
    ecx = (u32)(ecx + 0x2u);
    edi = (u32)(edi + eax);
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ecx);
    if ((sf!=of)) { e.tick(); goto L_881030; }
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
L_881175:;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x9abf60 BSP_BotApproachKamikaze_RedrawAimError: 71 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9abf60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi + 0x14u);
    x0 = X{{e.r32(eax + 0x90u), 0u, 0u, 0u}};
    esi = edi + 0x68u;
    e.w32(esi + 0x50u, x0.u[0]);
    e.w32(esi + 0x4cu, x0.u[0]);
    e.w32(esi + 0x48u, x0.u[0]);
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.w8(esi + 0x41u, 0x1u);
    eax = e.r32(edi + 0x14u);
    s0 = ld(e.rf(eax + 0x94u));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax + 0x94u)));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    e.sw32(esp, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9abfb7u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9abfb7u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x8u, st32(s0));
    eax = e.r32(edi + 0x14u);
    s0 = ld(e.rf(eax + 0x98u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax + 0x98u)));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    e.sw32(esp, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9abfeau); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9abfeau, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0xcu, st32(s0));
    eax = e.r32(edi + 0x14u);
    s0 = ld(e.rf(eax + 0x9cu));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax + 0x9cu)));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    e.sw32(esp, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x9ac01du); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x9ac01du, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(edi + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.wf(esi + 0x54u, st32(s0));
    e.w32(esi + 0x58u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x8u));
    ecx = esp + 0x10u;
    e.wf(esi + 0x5cu, st32(s0));
    e.w8(esi + 0x41u, 0x1u);
    edi = e.r32(edi + 0x14u);
    x1 = X{{e.r32(edi + 0x84u), 0u, 0u, 0u}};
    s0 = ld(e.rf(edi + 0x80u));
    x2 = X{{e.r32(edi + 0x88u), 0u, 0u, 0u}};
    x3 = X{{e.r32(edi + 0x8cu), 0u, 0u, 0u}};
    e.wf(esi + 0x64u, st32(s0));
    e.w32(esi + 0x68u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(esi + 0x6cu, x2.u[0]);
    e.w32(esi + 0x70u, x3.u[0]);
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ac097u); CallRet r = e.call(0x9fa380u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ac097u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_BotApproachTargetRef_SetAimError
    edi = e.sr32(esp); esp += 4;
    ecx = esi;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    { e.ret_esp(esp + 4u); return e.call(0x9fa260u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_BotApproachTargetRef_PickBodyFrameAimOffset
}

// 0x9ddcc0 BSP_ShipAiDebug_Draw: 181 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9ddcc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x1cu);
    { u8 A = e.r8(0xf8a700u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    ebp = 0x1u;
    if (!zf) goto L_9ddd1e;
    e.w32(0xf8a700u, (u32)(e.r32(0xf8a700u) | ebp));
    e.w32(0xf8a6f0u, x0.u[0]);
    e.w32(0xf8a6f4u, x0.u[0]);
    e.w32(0xf8a6f8u, x1.u[0]);
    e.w32(0xf8a6fcu, x0.u[0]);
L_9ddd1e:;
    x0 = X{{e.r32(esi + 0x18cu), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce3850u));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, x0.u[0]);
    e.swf(esp, st32(s0));
    x0 = X{{e.r32(esi + 0x190u), 0u, 0u, 0u}};
    edx = 0xf8a6f0u;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x18u, x1.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9ddd5eu); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9ddd5eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
    { u8 A = e.r8(0xf8a700u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    if (!zf) goto L_9dddb0;
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8a700u, (u32)(e.r32(0xf8a700u) | ebp));
    e.w32(0xf8a6f0u, x0.u[0]);
    e.w32(0xf8a6f4u, x0.u[0]);
    e.w32(0xf8a6f8u, x1.u[0]);
    e.w32(0xf8a6fcu, x0.u[0]);
L_9dddb0:;
    x0 = X{{e.r32(esi + 0x194u), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce3850u));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, x0.u[0]);
    e.swf(esp, st32(s0));
    x0 = X{{e.r32(esi + 0x198u), 0u, 0u, 0u}};
    edx = 0xf8a6f0u;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x1cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9dddf3u); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9dddf3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
    eax = e.r32(esi + 0x3fcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9de046;
    ecx = e.r32(0xe0e300u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_9dde1a;
    edx = (u32)e.r8(eax + 0x174u);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9de046;
L_9dde1a:;
    { u8 A = e.r8(esi + 0x2fcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9dde2b;
    ecx = e.r32(esi + 0x2f8u);
    goto L_9dde31;
L_9dde2b:;
    ecx = e.r32(esi + 0x2f4u);
L_9dde31:;
    { e.retslot(esp - 4, 0x9dde36u); CallRet r = e.call(0x9dd9c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9dde36u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShipAiDebug_DrawPlan
    { u8 A = e.r8(0xf8a6ecu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x1 = X{{0u, 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    if (!zf) goto L_9dde70;
    e.w32(0xf8a6ecu, (u32)(e.r32(0xf8a6ecu) | ebp));
    e.w32(0xf8a6dcu, x1.u[0]);
    e.w32(0xf8a6e0u, x0.u[0]);
    e.w32(0xf8a6e4u, x0.u[0]);
    e.w32(0xf8a6e8u, x0.u[0]);
L_9dde70:;
    s0 = ld(e.rf(esi + 0x3c8u));
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x18cu), 0u, 0u, 0u}};
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(0xce3850u), 0u, 0u, 0u}};
    { u32 V = 0xf8a6dcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, x0.u[0]);
    e.swf(esp, st32(s0));
    x0 = X{{e.r32(esi + 0x190u), 0u, 0u, 0u}};
    edx = esp + 0x14u;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x14u, x1.u[0]);
    e.sw32(esp + 0x1cu, x1.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9ddecau); CallRet r = e.call(0x860bb0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9ddecau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_CircleAroundAxis
    { u8 A = e.r8(0xf8a6ecu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x1 = X{{0u, 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    if (!zf) goto L_9ddf04;
    e.w32(0xf8a6ecu, (u32)(e.r32(0xf8a6ecu) | ebp));
    e.w32(0xf8a6dcu, x1.u[0]);
    e.w32(0xf8a6e0u, x0.u[0]);
    e.w32(0xf8a6e4u, x0.u[0]);
    e.w32(0xf8a6e8u, x0.u[0]);
L_9ddf04:;
    s0 = ld(e.rf(esi + 0x3c8u));
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x194u), 0u, 0u, 0u}};
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{e.r32(0xce3850u), 0u, 0u, 0u}};
    { u32 V = 0xf8a6dcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, x0.u[0]);
    e.swf(esp, st32(s0));
    x0 = X{{e.r32(esi + 0x198u), 0u, 0u, 0u}};
    edx = esp + 0x20u;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x20u, x1.u[0]);
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9ddf5eu); CallRet r = e.call(0x860bb0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9ddf5eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_CircleAroundAxis
    { u8 A = e.r8(0xf8a6b0u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ddf98;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8a6b0u, (u32)(e.r32(0xf8a6b0u) | ebp));
    e.w32(0xf8a6a0u, x0.u[0]);
    e.w32(0xf8a6a4u, x1.u[0]);
    e.w32(0xf8a6a8u, x1.u[0]);
    e.w32(0xf8a6acu, x0.u[0]);
L_9ddf98:;
    { u32 V = 0xf8a6a0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xa3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ddfa8u); CallRet r = e.call(0x4166e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ddfa8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AvoidZoneDebug_DrawSelectedSegments
    { u8 A = e.r8(0xf8a700u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ddfe2;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8a700u, (u32)(e.r32(0xf8a700u) | ebp));
    e.w32(0xf8a6f0u, x0.u[0]);
    e.w32(0xf8a6f4u, x0.u[0]);
    e.w32(0xf8a6f8u, x1.u[0]);
    e.w32(0xf8a6fcu, x0.u[0]);
L_9ddfe2:;
    { u32 V = 0xf8a6f0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xa5cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x9ddff2u); CallRet r = e.call(0x4166e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x9ddff2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AvoidZoneDebug_DrawSelectedSegments
    { u8 A = e.r8(esi + 0xa90u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9de01e;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9de001u); CallRet r = e.call(0x9d5e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9de001u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShipAiDebug_ColourRecordA
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x9de007u); CallRet r = e.call(0x9d5fd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9de007u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShipAiDebug_ColourRecordB
    s0 = ld(e.rf(0xce3850u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0xa94u;
    e.swf(esp, st32(s0));
    edx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9de01eu); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9de01eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
L_9de01e:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 A = e.r32(esi + 0x604u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_9de045;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = esi + 0x608u;
L_9de030:;
    ecx = e.r32(ebx);
    { e.retslot(esp - 4, 0x9de037u); CallRet r = e.call(0x9d7260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9de037u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShipAiDebug_DrawBoxLines
    edi = (u32)(edi + ebp);
    ebx = (u32)(ebx + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x604u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_9de030; }
    ebx = e.sr32(esp); esp += 4;
L_9de045:;
    edi = e.sr32(esp); esp += 4;
L_9de046:;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xad4c30 BSP_Font_LoadGlyphDataAndTextures: 469 lenh exe, ret 0x14
template <int PC, class E> CallRet l_ad4c30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb93f8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x44u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x68u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    eax = esp + 0x10u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = ecx;
    e.sw32(esp + 0x10u, edi);
    e.sw32(esp + 0x14u, edi);
    if (zf) goto L_ad4c8c;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4c72u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4c72u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4c8c;
    ecx = e.sr32(esp + 0x10u);
    edx = e.r32(esi + 0x4u);
    eax = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4c89u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4c89u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad4c8c:;
    ebx = e.sr32(esp + 0x64u);
    esi = e.r32(0xf8d394u);
    e.sw32(esp + 0x5cu, edi);
    edi = e.sr32(esp + 0x74u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4cabu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4cabu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x64u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4cc1u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4cc1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x64u);
    ecx = esi;
    e.sw8(esp + 0x64u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4cd2u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4cd2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.sw32(esp + 0x64u, eax);
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x1u);
    if (zf) goto L_ad4cfa;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad4cf3u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad4cf3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4cfau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4cfau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad4cfa:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x0u);
    if (zf) goto L_ad4d1e;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad4d17u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad4d17u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4d1eu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4d1eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad4d1e:;
    esi = ebp + 0x38u;
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4d49;
    eax = e.r32(ebx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4d31u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4d31u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(ebx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4d49;
    eax = e.r32(esi);
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4d46u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4d46u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad4d49:;
    esi = ebp + 0x40u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4d74;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4d5cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4d5cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4d74;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4d71u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4d71u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad4d74:;
    edi = e.sr32(esp + 0x68u);
    esi = ebp + 0x20u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4da3;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4d8bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4d8bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4da3;
    eax = e.r32(esi);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4da0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4da0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad4da3:;
    edi = e.sr32(esp + 0x6cu);
    esi = ebp + 0x30u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4dd2;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4dbau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4dbau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4dd2;
    eax = e.r32(esi);
    ecx = e.r32(edi + 0x4u);
    edx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4dcfu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4dcfu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad4dd2:;
    esi = e.sr32(esp + 0x70u);
    edi = ebp + 0x28u;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4e01;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4de9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4de9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4e01;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4dfeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4dfeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad4e01:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad4e49;
    edi = e.r32(0xf8d394u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4e1au); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4e1au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(edi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x64u);
    ecx = edi;
    e.sw8(esp + 0x64u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4e2bu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4e2bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.sw32(esp + 0x6cu, eax);
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x0u);
    if (zf) goto L_ad4e98;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    goto L_ad4e8c;
L_ad4e49:;
    { u32 V = 0xce77a4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4e57u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xad4e57u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x64u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x64u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4e70u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4e70u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x6cu, eax);
    e.sw8(esp + 0x5cu, 0x0u);
    if (zf) goto L_ad4e98;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_ad4e8c:;
    { e.retslot(esp - 4, 0xad4e91u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad4e91u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4e98u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4e98u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad4e98:;
    eax = e.sr32(esp + 0x74u);
    esi = e.r32(0x109ceecu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4eafu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4eafu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.sr32(esp + 0x68u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x5u);
    ecx = eax;
    e.sw8(esp + 0x64u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4ec6u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4ec6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x4u);
    ecx = esi;
    e.sw8(esp + 0x64u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad4ed7u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xad4ed7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = eax;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, (u8)ebx);
    if (zf) goto L_ad4efc;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad4ef5u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad4ef5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4efcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4efcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad4efc:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x0u);
    if (zf) goto L_ad4f20;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad4f19u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad4f19u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad4f20u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad4f20u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad4f20:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x38u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4f2bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xad4f2bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(esi);
    edi = eax;
    eax = e.r32(edx + 0x40u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4f38u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xad4f38u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    ecx = (u32)(i32)(int16_t)(u16)eax;
    x0.u[0] = bitsf((float)(i32)(ecx));
    x0.u[0] = bitsf(fbits(x0.u[0]) * fbits(e.r32(ebp + 0x18u)));
    edx = (u32)ftol_sse(ld(fbits(x0.u[0])));
    e.w16(ebp + 0x14u, (u16)edx);
    if ((cf||zf)) goto L_ad5079;
    e.sw32(esp + 0x74u, edi);
L_ad4f58:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x40u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4f63u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xad4f63u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    e.sw16(esp + 0x1cu, (u16)eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4f6fu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xad4f6fu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x44u);
    esp = (u32)(esp + 0x4u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4f83u); CallRet r = e.call(edx, ecx, A, 1, RET_ST0, edx); e.popchk(0xad4f83u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // 
    e.wf(edi, st32(s0));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x44u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4f90u); CallRet r = e.call(edx, ecx, A, 1, RET_ST0, edx); e.popchk(0xad4f90u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // 
    e.wf(edi + 0x4u, st32(s0));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x44u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4f9eu); CallRet r = e.call(edx, ecx, A, 1, RET_ST0, edx); e.popchk(0xad4f9eu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // 
    e.wf(edi + 0x8u, st32(s0));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x44u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4facu); CallRet r = e.call(edx, ecx, A, 1, RET_ST0, edx); e.popchk(0xad4facu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // 
    e.wf(edi + 0xcu, st32(s0));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x3cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4fbau); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xad4fbau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w16(edi + 0x10u, (u16)eax);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x3cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4fc9u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xad4fc9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w16(edi + 0x12u, (u16)eax);
    eax = (u32)(u16)eax;
    x0.u[0] = bitsf((float)(i32)(eax));
    x0.u[0] = bitsf(fbits(x0.u[0]) * fbits(e.r32(ebp + 0x18u)));
    ecx = (u32)ftol_sse(ld(fbits(x0.u[0])));
    e.w16(edi + 0x12u, (u16)ecx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x40u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad4fecu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xad4fecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = (u32)(u16)eax;
    e.w16(edi + 0x14u, (u16)eax);
    eax = e.sr32(esp + 0x64u);
    x0.u[0] = bitsf((float)(i32)(ecx));
    x0.u[0] = bitsf(fbits(x0.u[0]) * fbits(e.r32(ebp + 0x18u)));
    ecx = e.sr32(esp + 0x6cu);
    e.w32(edi + 0x18u, eax);
    e.w32(edi + 0x1cu, ecx);
    eax = esp + 0x18u;
    edx = (u32)ftol_sse(ld(fbits(x0.u[0])));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.w16(edi + 0x14u, (u16)edx);
    edx = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x44u, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad502au); CallRet r = e.call(0xad4540u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad502au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_Tree_LboundU16_00ad4540
    ebx = eax;
    eax = e.r32(ebx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad5036;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad503b;
L_ad5036:;
    { e.retslot(esp - 4, 0xad503bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad503bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad503b:;
    edx = e.sr32(esp + 0x3cu);
    { u32 A = e.r32(ebx + 0x4u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad5065;
    eax = (eax & 0xFFFF0000u) | (u16)(e.sr16(esp + 0x18u));
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw16(esp + 0x38u, (u16)eax);
    e.sw32(esp + 0x3cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad5063u); CallRet r = e.call(0xad4aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad5063u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_Tree_InsertUnique_00ad4aa0
    goto L_ad506e;
L_ad5065:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad506bu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xad506bu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_ad506e:;
    { u32 A = e.sr32(esp + 0x74u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x74u, R); (void)R; }
    if (!zf) { e.tick(); goto L_ad4f58; }
L_ad5079:;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad5083u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xad5083u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad508f;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xad508fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad508fu, 0); eax = r.eax; edx = r.edx; }   // 
L_ad508f:;
    eax = 0u;
    e.w32(ebp + 0x4cu, eax);
    e.w32(ebp + 0x50u, eax);
    ecx = e.sr32(esp + 0x6cu);
    e.w32(ebp + 0x54u, eax);
    e.w32(ebp + 0x58u, eax);
    ebx = e.sr32(esp + 0x64u);
    e.w32(ebp + 0x5cu, eax);
    e.w32(ebp + 0x60u, eax);
    e.w32(ebp + 0x64u, eax);
    e.w32(ebp + 0x68u, eax);
    eax = (u32)(i32)(int16_t)e.r16(ebp + 0x14u);
    edx = (u32)((i32)eax >> 31);
    edx = (u32)(edx & 0x3u);
    eax = (u32)(eax + edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    edx = esp + 0x74u;
    e.w16(ebp + 0x5eu, (u16)eax);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    e.w32(ebp + 0x68u, ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.w32(ebp + 0x64u, ebx);
    e.sw32(esp + 0x7cu, 0x91u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad50e1u); CallRet r = e.call(0xad4540u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad50e1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // STL_Tree_LboundU16_00ad4540
    edi = e.sr32(esp + 0x30u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad50ee;
    { e.retslot(esp - 4, 0xad50eeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad50eeu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad50ee:;
    esi = e.sr32(esp + 0x34u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad50fc;
    { e.retslot(esp - 4, 0xad50fcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad50fcu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad50fc:;
    esi = e.r32(esi + 0x10u);
    eax = 0u;
    edi = ebp + 0x6cu;
    ecx = 0x8u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.sr32(esp + 0x6cu);
    e.w32(ebp + 0x8cu, eax);
    e.w32(ebp + 0x90u, eax);
    e.w32(ebp + 0x94u, eax);
    e.w32(ebp + 0x98u, eax);
    e.w32(ebp + 0x9cu, eax);
    e.w32(ebp + 0xa0u, eax);
    edi = e.sr32(esp); esp += 4;
    e.w16(ebp + 0x9eu, (u16)eax);
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.sr32(esp); esp += 4;
    e.w32(ebp + 0xa4u, ebx);
    e.w32(ebp + 0xa8u, ecx);
    ebp = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x50u, 0xffffffffu);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_ad5170;
    edx = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad5169u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad5169u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad5170u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad5170u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad5170:;
    ecx = e.sr32(esp + 0x44u);
    ;
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x874fe0 BSP_StepJobWave3_Run: 13 lenh exe, ret 0x4
template <int PC, class E> CallRet l_874fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.rf(0xd0de84u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x874ff8u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x874ff8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x28u);
    { e.retslot(esp - 4, 0x875000u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x875000u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xad8dd0 BSP_FoliageSystem_FindOrCreateBushGroup: 212 lenh exe, ret 0x14
template <int PC, class E> CallRet l_ad8dd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb96b3u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, ecx);
    e.sw32(esp + 0x24u, 0x1u);
    edi = 0u;
    esi = ecx + 0x54u;
L_ad8e00:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8ec1;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_ad8ec1;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8e2b;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad8e30;
L_ad8e2b:;
    { e.retslot(esp - 4, 0xad8e30u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8e30u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad8e30:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + edi * 4);
    edx = e.sr32(esp + 0x2cu);
    { u32 A = e.r32(ecx), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8e43;
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_ad8e00;
L_ad8e43:;
    ecx = eax;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8e55;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad8e5a;
L_ad8e55:;
    { e.retslot(esp - 4, 0xad8e5au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8e5au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad8e5a:;
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax + edi * 4);
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24u, 0x0u);
    if (zf) goto L_ad8e84;
    ecx = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8e7du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8e7du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8e84u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8e84u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8e84:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0xffffffffu);
    if (zf) goto L_ad8eab;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad8ea4u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8ea4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad8eabu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad8eabu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad8eab:;
    eax = edi;
    ecx = e.sr32(esp + 0x1cu);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_ad8ec1:;
    { u32 V = 0x70u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad8ec8u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xad8ec8u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebp = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, ebp);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24u, 0x2u);
    if (zf) goto L_ad8f8e;
    edx = e.sr32(esp + 0xcu);
    eax = e.r32(edx + 0x3cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    edi = esp;
    ecx = esp + 0x44u;
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, esp);
    e.w32(edi, 0x0u);
    e.w32(edi + 0x4u, 0x0u);
    if (zf) goto L_ad8f2d;
    edx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad8f12u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad8f12u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x44u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8f2d;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x4cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xad8f2au); CallRet r = e.call(0xbf7680u, ecx, A, 6, RET_EAX, edx); e.popchk(0xad8f2au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad8f2d:;
    esp = (u32)(esp - 0x8u);
    edi = esp;
    edx = esp + 0x44u;
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x3u);
    e.sw32(esp + 0x28u, esp);
    e.w32(edi, 0x0u);
    e.w32(edi + 0x4u, 0x0u);
    if (zf) goto L_ad8f79;
    eax = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad8f5eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad8f5eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.sr32(esp + 0x44u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8f79;
    eax = e.r32(edi);
    ecx = e.sr32(esp + 0x48u);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0xad8f76u); CallRet r = e.call(0xbf7680u, ecx, A, 8, RET_EAX, edx); e.popchk(0xad8f76u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad8f79:;
    eax = e.sr32(esp + 0x40u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x3cu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xad8f8au); CallRet r = e.call(0xae1e10u, ecx, A, 6, RET_EAX, edx); e.popchk(0xad8f8au, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_BushGroupType_Construct
    ebp = eax;
    goto L_ad8f90;
L_ad8f8e:;
    ebp = 0u;
L_ad8f90:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24u, 0x1u);
    e.sw32(esp + 0x2cu, ebp);
    if (!zf) goto L_ad8fa4;
    edx = 0u;
    goto L_ad8fac;
L_ad8fa4:;
    edx = e.r32(esi + 0x8u);
    edx = (u32)(edx - eax);
    { u32 A = edx; u32 R = (u32)((i32)A >> 2); edx = R; }
L_ad8fac:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad8fc9;
    ecx = e.r32(esi + 0xcu);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); ecx = R; }
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_ad8fc9;
    eax = e.r32(esi + 0x8u);
    e.w32(eax, ebp);
    eax = (u32)(eax + 0x4u);
    e.w32(esi + 0x8u, eax);
    goto L_ad8fe8;
L_ad8fc9:;
    edi = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ad8fd5;
    { e.retslot(esp - 4, 0xad8fd5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad8fd5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad8fd5:;
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xad8fe8u); CallRet r = e.call(0xad8a00u, ecx, A, 4, RET_EAX, edx); e.popchk(0xad8fe8u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // STL_BushGroupVector_InsertAt
L_ad8fe8:;
    ecx = e.sr32(esp + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x24u, 0x0u);
    if (zf) goto L_ad900c;
    eax = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad9005u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad9005u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad900cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad900cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad900c:;
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, 0xffffffffu);
    if (zf) goto L_ad9033;
    ecx = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad902cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad902cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad9033u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad9033u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad9033:;
    ecx = e.sr32(esp + 0x1cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = ebp;
    ;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xadbf80 BSP_TerrainLandscape_ReleaseTiles: 106 lenh exe, ret 0x0
template <int PC, class E> CallRet l_adbf80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    eax = 0u;
    { u32 A = e.r32(esi + 0x3cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, eax);
    if ((zf||sf!=of)) goto L_adbfeb;
L_adbf94:;
    { u32 A = e.r32(esi + 0x38u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_adbfdf;
L_adbfa0:;
    ecx = e.r32(esi + 0x38u);
    edx = e.r32(esi + 0x40u);
    ecx = ecx * eax;
    ecx = (u32)(ecx + ebp);
    edi = e.r32(edx + ecx * 4);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = edx + ecx * 4;
    if (zf) goto L_adbfd5;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadbfbfu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xadbfbfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adbfcb;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xadbfcbu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadbfcbu, 0); eax = r.eax; edx = r.edx; }   // 
L_adbfcb:;
    eax = e.sr32(esp + 0x10u);
    e.w32(ebx, 0x0u);
L_adbfd5:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x38u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_adbfa0; }
    ebp = 0u;
L_adbfdf:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x3cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if ((sf!=of)) { e.tick(); goto L_adbf94; }
L_adbfeb:;
    ecx = e.r32(esi + 0x5cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadbff4u); CallRet r = e.call(0xad7b90u, ecx, A, 1, RET_EAX, edx); e.popchk(0xadbff4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FoliageSystem_RemoveLandscape
    ecx = e.r32(esi + 0x5cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadbffdu); CallRet r = e.call(0xad56c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xadbffdu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_TerrainRenderObject_SetField3C_Provisional
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.r32(0xce2220u);
    if (zf) goto L_adc01f;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadc010u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xadc010u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adc01c;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xadc01cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadc01cu, 0); eax = r.eax; edx = r.edx; }   // 
L_adc01c:;
    e.w32(esi + 0x30u, ebp);
L_adc01f:;
    edi = e.r32(esi + 0x34u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_adc03b;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadc02cu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xadc02cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adc038;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xadc038u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadc038u, 0); eax = r.eax; edx = r.edx; }   // 
L_adc038:;
    e.w32(esi + 0x34u, ebp);
L_adc03b:;
    edi = e.r32(esi + 0x64u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_adc057;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadc048u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xadc048u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adc054;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xadc054u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadc054u, 0); eax = r.eax; edx = r.edx; }   // 
L_adc054:;
    e.w32(esi + 0x64u, ebp);
L_adc057:;
    edi = e.r32(esi + 0x60u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_adc073;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadc064u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xadc064u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adc070;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xadc070u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadc070u, 0); eax = r.eax; edx = r.edx; }   // 
L_adc070:;
    e.w32(esi + 0x60u, ebp);
L_adc073:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa8dec0 BSP_DirectionalShadowOwner_Destroy: 168 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a8dec0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb63d8u; esp -= 4; e.sw32(esp, V); }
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
    e.w32(esi, 0xd5b574u);
    edi = e.r32(esi + 0x504u);
    ebp = e.r32(0xce2220u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_a8df14;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8df02u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8df02u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8df0e;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8df0eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8df0eu, 0); eax = r.eax; edx = r.edx; }   // 
L_a8df0e:;
    e.w32(esi + 0x504u, ebx);
L_a8df14:;
    edi = e.r32(esi + 0x10u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8df30;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8df21u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8df21u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8df2d;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8df2du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8df2du, 0); eax = r.eax; edx = r.edx; }   // 
L_a8df2d:;
    e.w32(esi + 0x10u, ebx);
L_a8df30:;
    edi = e.r32(esi + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8df4c;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8df3du); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8df3du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8df49;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8df49u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8df49u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8df49:;
    e.w32(esi + 0x14u, ebx);
L_a8df4c:;
    edi = e.r32(esi + 0x18u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8df68;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8df59u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8df59u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8df65;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8df65u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8df65u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8df65:;
    e.w32(esi + 0x18u, ebx);
L_a8df68:;
    edi = e.r32(esi + 0x1cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8df84;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8df75u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8df75u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8df81;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8df81u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8df81u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8df81:;
    e.w32(esi + 0x1cu, ebx);
L_a8df84:;
    ecx = e.r32(esi + 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8df8du); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8df8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = e.r32(esi + 0x20u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8df9c;
    { e.retslot(esp - 4, 0xa8df99u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8df99u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x20u, ebx);
L_a8df9c:;
    ecx = e.r32(esi + 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8dfa5u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8dfa5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = e.r32(esi + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8dfb4;
    { e.retslot(esp - 4, 0xa8dfb1u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8dfb1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x24u, ebx);
L_a8dfb4:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8dfbdu); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8dfbdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = e.r32(esi + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8dfcc;
    { e.retslot(esp - 4, 0xa8dfc9u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8dfc9u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x28u, ebx);
L_a8dfcc:;
    ecx = e.r32(esi + 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8dfd5u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8dfd5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = e.r32(esi + 0x2cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8dfe4;
    { e.retslot(esp - 4, 0xa8dfe1u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8dfe1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x2cu, ebx);
L_a8dfe4:;
    edi = e.r32(esi + 0x384u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e006;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8dff4u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8dff4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8e000;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8e000u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e000u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8e000:;
    e.w32(esi + 0x384u, ebx);
L_a8e006:;
    ebx = esi + 0x4f0u;
    ebp = 0x4u;
L_a8e011:;
    edi = e.r32(ebx);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e033;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e021u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e021u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8e02d;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8e02du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e02du, 0); eax = r.eax; edx = r.edx; }   // 
L_a8e02d:;
    e.w32(ebx, 0x0u);
L_a8e033:;
    ebx = (u32)(ebx + 0x4u);
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    if (!zf) { e.tick(); goto L_a8e011; }
    edi = e.r32(esi + 0x500u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e065;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e04fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e04fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8e05b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8e05bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e05bu, 0); eax = r.eax; edx = r.edx; }   // 
L_a8e05b:;
    e.w32(esi + 0x500u, 0x0u);
L_a8e065:;
    ecx = esi;
    e.sw32(esp + 0x1cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xa8e074u); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e074u, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x8750a0 BSP_StepJobWave1_Run: 26 lenh exe, ret 0x4
template <int PC, class E> CallRet l_8750a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.rf(0xd0de84u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8750b8u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x8750b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    { e.retslot(esp - 4, 0x8750c1u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8750c1u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x28u);
    { e.retslot(esp - 4, 0x8750c9u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8750c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    esi = e.r32(esi + 0x28u);
    { u8 A = e.r8(esi + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8750f4;
    ecx = esi;
    { e.retslot(esp - 4, 0x8750dcu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8750dcu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = esi + 0xccu;
    ecx = esi + 0x110u;
    e.w8(esi + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x8750f4u); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8750f4u, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_8750f4:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x93e510 BSP_MapOverlay_DrawWorldLine: 64 lenh exe, ret 0x10
template <int PC, class E> CallRet l_93e510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    s0 = ld(e.rf(ecx + 0x1cu));
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x10u, st32(s0));
    ecx = (u32)(ecx + 0x8u);
    s0 = ld(e.rf(ecx + 0x1cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx - 0x4u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ecx + 0x18u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(ecx - 0x8u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x38u));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    s4 = ld(e.srf(esp + 0x18u));
    s5 = s4;
    s2 = xmul<PC>(s2, s5);
    { double T = s4; s4 = s1; s1 = T; }
    s2 = xsub<PC>(s4, s2);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x38u, st32(s3));
    s3 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0x34u));
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0x20u));
    s6 = s5;
    s3 = xmul<PC>(s3, s6);
    s6 = ld(e.srf(esp + 0x24u));
    s7 = s6;
    s3 = xadd<PC>(s3, s7);
    { double T = s6; s6 = s3; s3 = T; }
    e.swf(esp + 0x38u, st32(s6));
    s6 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x8u, st32(s6));
    s6 = ld(e.srf(esp + 0x30u));
    s2 = xsub<PC>(s6, s2);
    { double T = s5; s5 = s2; s2 = T; }
    s1 = xmul<PC>(s1, s5);
    { double T = s4; s4 = s0; s0 = T; }
    s1 = xsub<PC>(s4, s1);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x38u, st32(s3));
    s3 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x4u, st32(s3));
    s3 = ld(e.srf(esp + 0x2cu));
    s0 = xsub<PC>(s3, s0);
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x93e5cfu); CallRet r = e.call(0x860030u, ecx, A, 4, RET_EAX, edx); e.popchk(0x93e5cfu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_ScreenLineRgbaFloats
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x9cc8f0 BSP_BotTaskStrafe_DebugDraw: 328 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9cc8f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x3cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x9cc8fdu); CallRet r = e.call(0x99b6e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cc8fdu, 0); edx = r.edx; }   // 
    { u8 A = e.r8(esi + 0x35du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_9cce82;
    { u8 A = e.r8(0xf8a604u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    if (!zf) goto L_9cc945;
    e.w32(0xf8a604u, (u32)(e.r32(0xf8a604u) | 0x1u));
    e.w32(0xf8a5f4u, x0.u[0]);
    e.w32(0xf8a5f8u, x1.u[0]);
    e.w32(0xf8a5fcu, x1.u[0]);
    e.w32(0xf8a600u, x0.u[0]);
L_9cc945:;
    { u8 A = e.r8(0xf8a618u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cc975;
    e.w32(0xf8a618u, (u32)(e.r32(0xf8a618u) | 0x1u));
    e.w32(0xf8a608u, x1.u[0]);
    e.w32(0xf8a60cu, x1.u[0]);
    e.w32(0xf8a610u, x0.u[0]);
    e.w32(0xf8a614u, x0.u[0]);
L_9cc975:;
    x0 = X{{e.r32(esi + 0x370u), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce38b8u));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x374u), 0u, 0u, 0u}};
    { u32 V = 0xf8a5f4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.swf(esp, st32(s0));
    x0 = X{{e.r32(esi + 0x378u), 0u, 0u, 0u}};
    edx = 0xf8a608u;
    ecx = esp + 0x48u;
    e.sw32(esp + 0x50u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9cc9beu); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9cc9beu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
    x0 = X{{e.r32(esi + 0x370u), 0u, 0u, 0u}};
    edi = e.r32(esi + 0x3fcu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x374u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x378u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    if (!zf) goto L_9cc9fe;
    ecx = edi;
    { e.retslot(esp - 4, 0x9cc9feu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cc9feu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9cc9fe:;
    s0 = ld(e.rf(edi + 0xfcu));
    ecx = esp + 0x3cu;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    { e.retslot(esp - 4, 0x9cca31u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x9cca31u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    edi = e.r32(esi + 0x3fcu);
    e.swf(esp + 0xcu, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cca4b;
    ecx = edi;
    { e.retslot(esp - 4, 0x9cca4bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cca4bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9cca4b:;
    s0 = ld(e.rf(edi + 0xf0u));
    eax = edi + 0xccu;
    s1 = ld(e.srf(esp + 0xcu));
    edi = e.r32(esi + 0x3fcu);
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(eax + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x20u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x20u, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cca9b;
    ecx = edi;
    { e.retslot(esp - 4, 0x9cca9bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9cca9bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9cca9b:;
    s0 = ld(e.srf(esp + 0x18u));
    eax = e.r32(0xf8a5f0u);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xfcu)));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x20u, st32(s0));
    if (!zf) goto L_9ccb42;
    eax = (u32)(eax | 0x1u);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(0xf8a5f0u, eax);
    e.w32(0xf8a5e0u, x0.u[0]);
    e.w32(0xf8a5e4u, x0.u[0]);
    e.w32(0xf8a5e8u, x0.u[0]);
    e.w32(0xf8a5ecu, x0.u[0]);
    if (!zf) goto L_9ccb42;
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a5f0u, eax);
    e.w32(0xf8a5e0u, x0.u[0]);
    e.w32(0xf8a5e4u, x0.u[0]);
    e.w32(0xf8a5e8u, x0.u[0]);
    e.w32(0xf8a5ecu, x0.u[0]);
L_9ccb42:;
    s0 = ld(e.rf(0xce38b8u));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xf8a5e0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = 0xf8a5e0u;
    e.swf(esp, st32(s0));
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x9ccb61u); CallRet r = e.call(0x860be0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x9ccb61u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DebugDraw_WireSphereMarker
    edi = e.r32(esi + 0x3fcu);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ccb77;
    ecx = edi;
    { e.retslot(esp - 4, 0x9ccb77u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ccb77u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9ccb77:;
    s0 = ld(e.rf(edi + 0x9e8u));
    eax = edi + 0xccu;
    e.swf(esp + 0x14u, st32(s0));
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    s0 = ld(e.rf(eax + 0x10u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(eax + 0x14u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x18u)));
    eax = e.r32(0xf8a62cu);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp + 0x2cu, st32(s0));
    if (!zf) goto L_9ccc72;
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a61cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8a62cu, eax);
    e.w32(0xf8a620u, x0.u[0]);
    e.w32(0xf8a624u, x1.u[0]);
    e.w32(0xf8a628u, x0.u[0]);
    goto L_9ccc7a;
L_9ccc72:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_9ccc7a:;
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ccca9;
    x2 = X{{0u, 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a62cu, eax);
    e.w32(0xf8a61cu, x2.u[0]);
    e.w32(0xf8a620u, x0.u[0]);
    e.w32(0xf8a624u, x1.u[0]);
    e.w32(0xf8a628u, x0.u[0]);
L_9ccca9:;
    ecx = e.r32(0xf8a61cu);
    edx = e.r32(0xf8a620u);
    edi = e.r32(0xf8a624u);
    ebx = e.r32(0xf8a628u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, edi);
    e.w32(eax + 0xcu, ebx);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, edi);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.w32(eax + 0xcu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x9ccceeu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x9ccceeu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    esi = e.r32(esi + 0x3fcu);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9ccd04;
    ecx = esi;
    { e.retslot(esp - 4, 0x9ccd04u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9ccd04u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9ccd04:;
    s0 = ld(e.rf(esi + 0x9e4u));
    eax = esi + 0xccu;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x8u)));
    eax = e.r32(0xf8a640u);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x2cu, st32(s0));
    if (!zf) goto L_9ccdfe;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8a630u, x0.u[0]);
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a634u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8a640u, eax);
    e.w32(0xf8a638u, x0.u[0]);
    e.w32(0xf8a63cu, x0.u[0]);
    goto L_9cce06;
L_9ccdfe:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_9cce06:;
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_9cce3d;
    x1 = X{{0u, 0u, 0u, 0u}};
    eax = (u32)(eax | 0x1u);
    e.w32(0xf8a630u, x1.u[0]);
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(0xf8a640u, eax);
    e.w32(0xf8a634u, x1.u[0]);
    e.w32(0xf8a638u, x0.u[0]);
    e.w32(0xf8a63cu, x0.u[0]);
L_9cce3d:;
    ecx = e.r32(0xf8a630u);
    edx = e.r32(0xf8a634u);
    esi = e.r32(0xf8a638u);
    edi = e.r32(0xf8a63cu);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, esi);
    e.w32(eax + 0xcu, edi);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, esi);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.w32(eax + 0xcu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x9cce82u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x9cce82u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
L_9cce82:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x85f6d0 BSP_WaterMineShot_EnterWater: 69 lenh exe, ret 0x4
template <int PC, class E> CallRet l_85f6d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = 1.0;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x20u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f6e2u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x85f6e2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = e.r8(esi + 0x44u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85f799;
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f6f8u); CallRet r = e.call(0x6e6450u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85f6f8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ProjectileShot_SetWaterMode
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(eax + 0xe0u);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_85f799;
    { u8 A = e.r8(esi - 0x248u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edi = esi - 0x310u;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_85f72b;
    ecx = edi;
    { e.retslot(esp - 4, 0x85f72bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85f72bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_85f72b:;
    edx = e.r32(0xe188a8u);
    esi = e.r32(esi + 0x4u);
    eax = edi + 0xccu;
    edi = e.r32(edx + 0x19ecu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(esi + 0xe0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, esp);
    if (zf) goto L_85f764;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f764u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x85f764u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_85f764:;
    edx = edi;
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x85f76fu); CallRet r = e.call(0x868420u, ecx, A, 4, RET_EAX, edx); e.popchk(0x85f76fu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PointEffect_CreateFromMatrix
    esi = e.r32(eax);
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_85f791;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f785u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x85f785u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_85f791;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x85f791u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85f791u, 0); eax = r.eax; edx = r.edx; }   // 
L_85f791:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_85f799;
    e.w8(esi + 0x9u, 0x1u);
L_85f799:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x861260 BSP_DebugDraw_TextAtWorldPoint: 26 lenh exe, ret 0x0
template <int PC, class E> CallRet l_861260(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x861273u); CallRet r = e.call(0x43a870u, ecx, A, 2, RET_EAX, edx); e.popchk(0x861273u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Camera_ProjectWorldToScreenXY
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_8612a4;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_861283;
    eax = 0xf875bcu;
L_861283:;
    s0 = ld(e.srf(esp + 0x8u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(0xe188a8u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x8612a1u); CallRet r = e.call(0x4c7070u, ecx, A, 4, RET_EAX, edx); e.popchk(0x8612a1u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticPrintf
    esp = (u32)(esp + 0x10u);
L_8612a4:;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xab3280 BSP_GuiTextureRef_Release_00ab3280: 42 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ab3280(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb7a5bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, esi);
    edi = e.r32(esi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0x0u);
    if (zf) goto L_ab32c8;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xab32b6u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xab32b6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ab32c2;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xab32c2u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab32c2u, 0); eax = r.eax; edx = r.edx; }   // 
L_ab32c2:;
    e.w32(esi, 0x0u);
L_ab32c8:;
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_ab32ed;
    esi = e.r32(esi + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xab32e6u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xab32e6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xab32edu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xab32edu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ab32ed:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa9c540 BSP_GuiListbox_PositionHighlight: 146 lenh exe, ret 0xc
template <int PC, class E> CallRet l_a9c540(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x30u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xa9c54du); CallRet r = e.call(0x4c12b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9c54du, 0); eax = r.eax; edx = r.edx; }   // BSP_GuiManager_GetOrCreate
    ecx = e.r32(esi + 0x118u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c55bu); CallRet r = e.call(0xaa0f50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c55bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GuiManager_SelectHighlightWidget
    edi = eax;
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c569u); CallRet r = e.call(0xaa6750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c569u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_GetResolvedPosition
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x10u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c580u); CallRet r = e.call(0xaa6750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c580u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_GetResolvedPosition
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    ecx = esp + 0x18u;
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c5aeu); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c5aeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    ebx = e.sr32(esp + 0x40u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a9c72b;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a9c72b;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(ebx + 0x4cu);
    ecx = e.r32(ebp + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a9c5da;
    { e.retslot(esp - 4, 0xa9c5d2u); CallRet r = e.call(0xa9abd0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xa9c5d2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Node_HierarchyFactor
    s0 = xmul<PC>(s0, ld(e.rf(ebp + 0xacu)));
    goto L_a9c5e0;
L_a9c5da:;
    s0 = ld(e.rf(ebp + 0xacu));
L_a9c5e0:;
    e.swf(esp + 0x4cu, st32(s0));
    ebp = e.sr32(esp); esp += 4;
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x48u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_a9c5f9;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_a9c5fb;
L_a9c5f9:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_a9c5fb:;
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x34u);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c605u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c605u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(esi + 0x124u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    e.swf(esp, st32(s0));
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c618u); CallRet r = e.call(0xac0820u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c618u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_FitRelativeToSource
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c624u); CallRet r = e.call(0xaa6750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c624u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_GetResolvedPosition
    s0 = ld(e.rf(eax));
    { u8 A = e.sr8(esp + 0x44u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.wf(esi + 0xf0u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0xf4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0xf8u, st32(s0));
    s0 = ld(e.rf(esi + 0xf0u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x12cu)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x130u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0xf4u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x134u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0xf8u)));
    e.swf(esp + 0x14u, st32(s0));
    if (zf) goto L_a9c68d;
    x0 = X{{e.r32(0xd7a23cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, x0.u[0]);
    x0 = X{{e.r32(0xd5bbf0u), 0u, 0u, 0u}};
    goto L_a9c6a3;
L_a9c68d:;
    x0 = X{{e.r32(0xd5bbf0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, x0.u[0]);
    x0 = X{{e.r32(0xd5bbecu), 0u, 0u, 0u}};
L_a9c6a3:;
    s0 = ld(e.srf(esp + 0xcu));
    edx = esp + 0x18u;
    s1 = 0.0;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = xadd<PC>(s0, s1);
    ecx = edi;
    { double T = s1; s1 = s0; s0 = T; }
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x20u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c6d7u); CallRet r = e.call(0xaa8240u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c6d7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_SetResolvedPosition
    ecx = edi;
    { e.retslot(esp - 4, 0xa9c6deu); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9c6deu, 0); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = edi;
    e.sw32(esp + 0x44u, x0.u[0]);
    { e.retslot(esp - 4, 0xa9c6efu); CallRet r = e.call(0xaa6740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa9c6efu, 0); edx = r.edx; eax = r.eax; }   // BSP_GuiWidget_GetSize
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    eax = e.r32(edi);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    edx = e.r32(eax + 0x58u);
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x128u)));
    ecx = esp + 0xcu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.swf(esp + 0x4cu, st32(s0));
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x14u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c722u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c722u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_a9c72b:;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa9c736u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xa9c736u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x991a90 std_basic_istream_Ipfx_00991a90: 114 lenh exe, ret 0x4
template <int PC, class E> CallRet l_991a90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcacd98u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    eax = e.r32(ecx + esi + 0x8u);
    ecx = (u32)(ecx + esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x14u, esi);
    if (!zf) goto L_991bf0;
    ecx = e.r32(ecx + 0x2cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_991ad5;
    { e.retslot(esp - 4, 0x991ad5u); CallRet r = e.call(0x991a40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x991ad5u, 0); eax = r.eax; edx = r.edx; }   // std_basic_ostream_flush_00991a40
L_991ad5:;
    { u8 A = e.sr8(ebp + 0x8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_991b7f;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    ecx = e.r32(edx + esi + 0x10u);
    { u8 A = (u8)ecx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_991b7f;
    ecx = ebp + 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    ecx = (u32)(ecx + esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x991afeu); CallRet r = e.call(0x98dd80u, ecx, A, 1, RET_EAX, edx); e.popchk(0x991afeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(ebp - 0x4u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x991b0bu); CallRet r = e.call(0x9911f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x991b0bu, 0); eax = r.eax; edx = r.edx; }   // std_use_facet_009911f0
    esp = (u32)(esp + 0x4u);
    ecx = ebp + 0x8u;
    edi = eax;
    { e.retslot(esp - 4, 0x991b18u); CallRet r = e.call(0x98daf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x991b18u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x4u);
    ecx = e.r32(eax + esi + 0x28u);
    eax = e.r32(ecx + 0x20u);
    { u32 A = e.r32(eax), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(ebp - 0x4u, 0x1u);
    if (zf) goto L_991b3f;
    edx = e.r32(ecx + 0x30u);
    { u32 A = e.r32(edx), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_991b3f;
    eax = e.r32(eax);
    eax = (u32)e.r8(eax);
    goto L_991b46;
L_991b3f:;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x10u);
    { e.retslot(esp - 4, 0x991b46u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x991b46u, 0); eax = r.eax; edx = r.edx; }   // 
L_991b46:;
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_991b6c;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    eax = e.r32(ecx + esi + 0x8u);
    ecx = (u32)(ecx + esi);
    eax = (u32)(eax | 0x1u);
    { u32 A = e.r32(ecx + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_991b62;
    eax = (u32)(eax | 0x4u);
L_991b62:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x991b6au); CallRet r = e.call(0x991000u, ecx, A, 2, RET_EAX, edx); e.popchk(0x991b6au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // std_ios_base_clear_00991000
    goto L_991b78;
L_991b6c:;
    edx = e.r32(edi + 0x10u);
    ecx = (u32)(u8)eax;
    { u8 A = e.r8(edx + ecx * 2), B = (u8)(0x48u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_991ba1;
L_991b78:;
    e.sw32(ebp - 0x4u, 0xffffffffu);
L_991b7f:;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    ecx = (u32)(ecx + esi);
    { u32 A = e.r32(ecx + 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_991bf0;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ecx = e.sr32(ebp - 0xcu);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_991ba1:;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    ecx = e.r32(ecx + esi + 0x28u);
    { e.retslot(esp - 4, 0x991bafu); CallRet r = e.call(0x98f3b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x991bafu, 0); eax = r.eax; edx = r.edx; }   // 
    e.tick(); goto L_991b46;
L_991bf0:;
    eax = e.r32(ecx + 0x8u);
    eax = (u32)(eax | 0x2u);
    { u32 A = e.r32(ecx + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_991bff;
    eax = (u32)(eax | 0x4u);
L_991bff:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x991c07u); CallRet r = e.call(0x991000u, ecx, A, 2, RET_EAX, edx); e.popchk(0x991c07u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // std_ios_base_clear_00991000
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xaceb70 BSP_GuiFrameBox_TextureNativeSize: 36 lenh exe, ret 0x0
template <int PC, class E> CallRet l_aceb70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x48u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = esi;
    { e.retslot(esp - 4, 0xaceb82u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaceb82u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0xcu, eax);
    s0 = (double)(i32)e.sr32(esp + 0xcu);
    if ((sf==of)) goto L_aceb94;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_aceb94:;
    s0 = xdiv<PC>(s0, e.r64f(0xcec380u));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4cu);
    ecx = esi;
    e.swf(esp + 0x8u, st32(s0));
    { e.retslot(esp - 4, 0xaceba7u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaceba7u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0xcu, eax);
    s0 = (double)(i32)e.sr32(esp + 0xcu);
    if ((sf==of)) goto L_acebb9;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_acebb9:;
    s0 = xdiv<PC>(s0, e.r64f(0xcef1b8u));
    eax = edi;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(edi, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(edi + 0x4u, st32(s0));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x85f2b0 BSP_WaterMine_DetachFromWorldLists: 20 lenh exe, ret 0x0
template <int PC, class E> CallRet l_85f2b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x85f2b8u); CallRet r = e.call(0x6e29c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85f2b8u, 0); eax = r.eax; edx = r.edx; }   // BSP_BombFamily_DetachFromWorldLists
    ecx = e.r32(esi + 0x30u);
    eax = e.r32(ecx + 0x28cu);
    ecx = (u32)(ecx + 0x288u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_85f2e4;
    goto L_85f2d0;
L_85f2d0:;
    { u32 A = e.r32(eax + 0x8u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_85f2de;
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_85f2d0; }
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_85f2de:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f2e4u); CallRet r = e.call(0x4837d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85f2e4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitList_EraseNode
L_85f2e4:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x860030 BSP_DebugDraw_ScreenLineRgbaFloats: 67 lenh exe, ret 0x10
template <int PC, class E> CallRet l_860030(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    s0 = ld(e.rf(ecx));
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    s1 = e.r64f(0xce4b48u);
    e.sw16(esp + 0x2u, cw);
    eax = (u32)e.sr16(esp + 0x2u);
    s0 = xmul<PC>(s0, s1);
    eax = (u32)(eax | 0xc00u);
    { double T = s1; s1 = s0; s0 = T; }
    e.sw32(esp + 0x4u, eax);
    cw = e.sr16(esp + 0x4u);
    e.sw32(esp + 0x4u, (u32)fist32rc(s1, cw));
    eax = (u32)e.sr8(esp + 0x4u);
    e.sw8(esp + 0x6u, (u8)eax);
    cw = e.sr16(esp + 0x2u);
    s1 = ld(e.rf(ecx + 0x4u));
    e.sw16(esp + 0x2u, cw);
    s1 = xmul<PC>(s1, s0);
    eax = (u32)e.sr16(esp + 0x2u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x8u, eax);
    cw = e.sr16(esp + 0x8u);
    e.sw32(esp + 0x8u, (u32)fist32rc(s1, cw));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x8u));
    e.sw8(esp + 0x5u, (u8)edx);
    cw = e.sr16(esp + 0x2u);
    s1 = ld(e.rf(ecx + 0x8u));
    e.sw16(esp + 0x2u, cw);
    s1 = xmul<PC>(s1, s0);
    eax = (u32)e.sr16(esp + 0x2u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x8u, eax);
    cw = e.sr16(esp + 0x8u);
    e.sw32(esp + 0x8u, (u32)fist32rc(s1, cw));
    eax = (u32)e.sr8(esp + 0x8u);
    e.sw8(esp + 0x4u, (u8)eax);
    cw = e.sr16(esp + 0x2u);
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0xcu)));
    e.sw16(esp + 0x2u, cw);
    eax = (u32)e.sr16(esp + 0x2u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x8u, eax);
    cw = e.sr16(esp + 0x8u);
    e.sw32(esp + 0x8u, (u32)fist32rc(s0, cw));
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x8u));
    e.sw8(esp + 0x7u, (u8)ecx);
    eax = e.sr32(esp + 0x4u);
    ecx = e.r32(0xf8d394u);
    cw = e.sr16(esp + 0x2u);
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, x0.u[0]);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xc0u);
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x860136u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0x860136u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xa25cb0 BSP_AiPlanner_Defend_DebugDrawStripped: 181 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a25cb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb2460u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x58u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x1cu);
    ebx = e.r32(eax + 0x24u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0xa25ce1u); CallRet r = e.call(0x4c1630u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25ce1u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw32(esp + 0x20u, eax);
    eax = 0u;
    e.sw32(esp + 0x24u, eax);
    esi = (u32)(esi + 0x20u);
    e.sw32(esp + 0x70u, eax);
    eax = e.r32(esi + 0x4u);
    edi = e.r32(eax);
L_a25cf7:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.r32(esi + 0x4u);
    if (zf) goto L_a25d03;
    { e.retslot(esp - 4, 0xa25d03u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25d03u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a25d03:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a25d2d;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a25d11;
    { e.retslot(esp - 4, 0xa25d11u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25d11u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a25d11:;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa25d1fu); CallRet r = e.call(0xa2def0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa25d1fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_AiGroup_CollectMembersInWorldSet
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a25d29;
    { e.retslot(esp - 4, 0xa25d29u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25d29u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a25d29:;
    edi = e.r32(edi);
    e.tick(); goto L_a25cf7;
L_a25d2d:;
    ecx = e.sr32(esp + 0x20u);
    eax = e.r32(ecx);
    edx = esp + 0x1cu;
    ebx = edx;
    edi = eax;
    goto L_a25d40;
L_a25d40:;
    ebp = 0u;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = ecx;
    if (zf) goto L_a25d50;
    edx = esp + 0x1cu;
    { u32 A = ebx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a25d59;
L_a25d50:;
    { e.retslot(esp - 4, 0xa25d55u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25d55u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x20u);
L_a25d59:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a25ee0;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a25d6a;
    { e.retslot(esp - 4, 0xa25d6au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25d6au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a25d6a:;
    { u32 A = edi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a25d74;
    { e.retslot(esp - 4, 0xa25d74u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25d74u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a25d74:;
    esi = e.r32(edi + 0x8u);
    e.sw32(esp + 0x14u, ebp);
    e.sw32(esp + 0x18u, ebp);
    ecx = e.sr32(esp + 0x10u);
    ecx = e.r32(ecx + 0x30u);
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    e.sw8(esp + 0x78u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa25d98u); CallRet r = e.call(0xa243d0u, ecx, A, 2, RET_ST0, edx); e.popchk(0xa25d98u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_AiPlanner_StrategicGain
    { u8 A = e.r8(0xf8a9d0u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a25dd2;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xf8a9d0u, (u32)(e.r32(0xf8a9d0u) | 0x1u));
    e.w32(0xf8a9c0u, x0.u[0]);
    e.w32(0xf8a9c4u, x0.u[0]);
    e.w32(0xf8a9c8u, x0.u[0]);
    e.w32(0xf8a9ccu, x0.u[0]);
L_a25dd2:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a25ea7;
    ecx = e.r32(esi + 0x3cu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a25deb;
    { e.retslot(esp - 4, 0xa25debu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25debu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_a25deb:;
    eax = e.r32(esi + 0x3cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a25e07;
    eax = (u32)(eax + 0xccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa25e05u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa25e05u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    goto L_a25e0a;
L_a25e07:;
    eax = esi + 0x74u;
L_a25e0a:;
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
L_a25ea7:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x70u, 0x0u);
    if (zf) goto L_a25ecb;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa25ec4u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25ec4u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa25ecbu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa25ecbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a25ecb:;
    { u32 A = edi, B = (u32)(e.r32(ebx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a25ed5;
    { e.retslot(esp - 4, 0xa25ed5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa25ed5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_a25ed5:;
    edi = e.r32(edi);
    ecx = e.sr32(esp + 0x20u);
    e.tick(); goto L_a25d40;
L_a25ee0:;
    eax = e.r32(ecx);
    e.w32(ecx, ecx);
    ecx = e.sr32(esp + 0x20u);
    e.w32(ecx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, ebp);
    if (zf) goto L_a25f0c;
L_a25ef7:;
    esi = e.r32(eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa25effu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa25effu, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x24u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) { e.tick(); goto L_a25ef7; }
L_a25f0c:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa25f12u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa25f12u, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp + 0x6cu);
    esp = (u32)(esp + 0x4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x860710 BSP_DebugDraw_Circle64: 120 lenh exe, ret 0x4
template <int PC, class E> CallRet l_860710(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x4cu);
    s0 = ld(e.srf(esp + 0x50u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, e.r64f(0xd7a258u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x14u, st32(s0));
    esi = edx;
    s0 = ld(e.srf(esp + 0x14u));
    edi = ecx;
    e.swf(esp + 0x2cu, st32(s0));
    e.sw32(esp + 0xcu, eax);
    goto L_860740;
L_860740:;
    s0 = (double)(i32)e.sr32(esp + 0xcu);
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
    s0 = xmul<PC>(s0, e.r64f(0xcf6108u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x5cu));
    ebx = eax + 0x1u;
    s2 = s1;
    e.sw32(esp + 0x24u, ebx);
    s0 = xmul<PC>(s0, s2);
    e.sw32(esp + 0x38u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x24u);
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
    s0 = xmul<PC>(s0, e.r64f(0xcf6108u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    ecx = e.r32(esi);
    s1 = ld(e.srf(esp + 0x5cu));
    edx = e.r32(esi + 0x4u);
    s2 = s1;
    esp = (u32)(esp - 0x10u);
    s0 = xmul<PC>(s0, s2);
    eax = esp;
    { double T = s1; s1 = s0; s0 = T; }
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.swf(esp + 0x38u, st32(s1));
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    e.swf(esp + 0x40u, st32(s0));
    edx = e.r32(esi + 0x4u);
    s0 = ld(e.rf(edi));
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x44u, st32(s0));
    eax = esp;
    s0 = ld(e.srf(esp + 0x44u));
    e.w32(eax, ecx);
    s1 = s0;
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x60u, st32(s1));
    s1 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x44u));
    s2 = s1;
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x64u, st32(s2));
    s2 = ld(e.rf(edi + 0x8u));
    e.swf(esp + 0x44u, st32(s2));
    s2 = ld(e.srf(esp + 0x44u));
    s3 = s2;
    s3 = xadd<PC>(s3, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x68u, st32(s3));
    s3 = ld(e.srf(esp + 0x54u));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x6cu, st32(s2));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x70u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0x74u, st32(s0));
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x60u;
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x860894u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x860894u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    eax = ebx;
    { u32 A = eax, B = (u32)(0x40u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0xcu, eax);
    if ((sf!=of)) { e.tick(); goto L_860740; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x8608b0 BSP_DebugDraw_CircleWithHeading: 123 lenh exe, ret 0x10
template <int PC, class E> CallRet l_8608b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0x1u;
    { u8 A = e.r8(0xf875b8u), B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_8608fe;
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(0xf875b8u, (u32)(e.r32(0xf875b8u) | ebx));
    e.w32(0xf875acu, x1.u[0]);
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf875a8u, x0.u[0]);
    e.w32(0xf875b0u, x1.u[0]);
    e.w32(0xf875b4u, x0.u[0]);
L_8608fe:;
    s0 = ld(e.srf(esp + 0x1cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = 0xf875a8u;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x860910u); CallRet r = e.call(0x860710u, ecx, A, 1, RET_EAX, edx); e.popchk(0x860910u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DebugDraw_Circle64
    s0 = ld(e.rf(esi));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = std::fabs(s0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = e.r64f(0xd7a268u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_860978;
    s1 = 0.0;
    s1 = std::fabs(s1);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_860978;
    s1 = ld(e.srf(esp + 0x14u));
    s1 = std::fabs(s1);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_860a83;
    goto L_86097a;
L_860978:;
L_86097a:;
    ecx = esp + 0xcu;
    { e.retslot(esp - 4, 0x860983u); CallRet r = e.call(0x42b260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x860983u, 0); eax = r.eax; edx = r.edx; }   // BSP_Geometry_NormalizeVectorWithFloor
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.srf(esp + 0x1cu));
    eax = e.r32(0xf875b8u);
    { u8 A = (u8)ebx, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s2 = s1;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    if (!zf) goto L_860a20;
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    eax = (u32)(eax | ebx);
    { u8 A = (u8)ebx, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(0xf875acu, x1.u[0]);
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf875b8u, eax);
    e.w32(0xf875a8u, x0.u[0]);
    e.w32(0xf875b0u, x1.u[0]);
    e.w32(0xf875b4u, x0.u[0]);
    if (!zf) goto L_860a20;
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    eax = (u32)(eax | ebx);
    e.w32(0xf875acu, x1.u[0]);
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf875b8u, eax);
    e.w32(0xf875a8u, x0.u[0]);
    e.w32(0xf875b0u, x1.u[0]);
    e.w32(0xf875b4u, x0.u[0]);
L_860a20:;
    s0 = ld(e.rf(esi));
    ecx = e.r32(0xf875a8u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0xcu)));
    edx = e.r32(0xf875acu);
    edi = e.r32(0xf875b0u);
    ebx = e.r32(0xf875b4u);
    e.swf(esp + 0x20u, st32(s0));
    esp = (u32)(esp - 0x10u);
    s0 = ld(e.rf(esi + 0x4u));
    eax = esp;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, edi);
    e.w32(eax + 0xcu, ebx);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    esp = (u32)(esp - 0x10u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x34u)));
    eax = esp;
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, edi);
    e.swf(esp + 0x48u, st32(s0));
    edx = esp + 0x40u;
    ecx = esi;
    e.w32(eax + 0xcu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x860a83u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x860a83u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
L_860a83:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x860340 BSP_debug_draw_basis_arc_00860340: 160 lenh exe, ret 0x14
template <int PC, class E> CallRet l_860340(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x84u);
    s0 = ld(e.srf(esp + 0x90u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s1 = e.r64f(0xce3828u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    s1 = xdiv<PC>(s0, s1);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = edx;
    ebp = ecx;
    s1 = xmul<PC>(s1, (double)(i32)e.sr32(esp + 0xa8u));
    eax = (u32)ftol_sse(s1);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, 0x1u);
    if ((sf!=of)) goto L_86037a;
    e.sw32(esp + 0x14u, eax);
L_86037a:;
    s0 = xdiv<PC>(s0, (double)(i32)e.sr32(esp + 0x14u));
    eax = 0u;
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    e.swf(esp + 0x38u, st32(s0));
    if ((zf||sf!=of)) goto L_86057c;
    edi = e.sr32(esp + 0x98u);
    esi = e.sr32(esp + 0xa4u);
L_8603a0:;
    s0 = ld(e.srf(esp + 0x9cu));
    eax = (u32)(eax + 0x1u);
    s1 = ld(e.srf(esp + 0x38u));
    s2 = (double)(i32)e.sr32(esp + 0x10u);
    e.sw32(esp + 0x10u, eax);
    s2 = xmul<PC>(s2, s1);
    s2 = xadd<PC>(s2, s0);
    e.swf(esp + 0x30u, st32(s2));
    s1 = xmul<PC>(s1, (double)(i32)e.sr32(esp + 0x10u));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(edi));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x7cu, st32(s1));
    s1 = ld(e.rf(edi + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x80u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x8u)));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.rf(ebx));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.rf(ebx + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.rf(ebp));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.rf(ebp + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.rf(ebp + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x7cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x84u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(edi));
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x88u, st32(s1));
    s1 = ld(e.rf(edi + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x8cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x8u)));
    e.swf(esp + 0x90u, st32(s0));
    s0 = ld(e.rf(ebx));
    s1 = ld(e.srf(esp + 0x44u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x58u, st32(s1));
    s1 = ld(e.rf(ebx + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x5cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.rf(ebp));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.rf(ebp + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x5cu)));
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x84u, st32(s0));
    eax = esp;
    s0 = ld(e.rf(ebp + 0x8u));
    e.w32(eax, ecx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x70u)));
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.swf(esp + 0x88u, st32(s0));
    e.w32(eax + 0x8u, ecx);
    s0 = ld(e.srf(esp + 0x80u));
    ecx = e.r32(esi);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x98u)));
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x38u, st32(s0));
    eax = esp;
    s0 = ld(e.srf(esp + 0x94u));
    e.w32(eax, ecx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xacu)));
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.swf(esp + 0x3cu, st32(s0));
    e.w32(eax + 0x8u, ecx);
    s0 = ld(e.srf(esp + 0x98u));
    e.w32(eax + 0xcu, edx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xb0u)));
    edx = esp + 0x38u;
    ecx = esp + 0x44u;
    e.swf(esp + 0x40u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x86056au); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x86056au, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if ((sf!=of)) { e.tick(); goto L_8603a0; }
L_86057c:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x84u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x9d7260 BSP_ShipAiDebug_DrawBoxLines: 318 lenh exe, ret 0x0
template <int PC, class E> CallRet l_9d7260(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x48u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0x68u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9d776c;
    x0 = X{{e.r32(esi + 0x60u), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x54u));
    e.sw32(esp + 0x4u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x4u));
    e.sw32(esp + 0xcu, x0.u[0]);
    s2 = s1;
    x0 = X{{e.r32(esi + 0x5cu), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, s2);
    e.sw32(esp + 0x4u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.sw32(esp + 0x14u, x0.u[0]);
    e.swf(esp + 0x24u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x58u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    s1 = ld(e.srf(esp + 0x4u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x50u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0xcu, st32(s0));
    s1 = ld(e.rf(esi + 0x54u));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x4u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x58u)));
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x14u, st32(s1));
    s2 = ld(e.rf(esi + 0x4cu));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x24u, st32(s3));
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x50u)));
    e.swf(esp + 0x28u, st32(s2));
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xadd<PC>(s2, ld(e.rf(esi + 0x44u)));
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.rf(esi + 0x48u));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x4u)));
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x10u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s2 = ld(e.rf(esi + 0x54u));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x34u, st32(s3));
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x58u)));
    e.swf(esp + 0x38u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s2 = ld(e.rf(esi + 0x4cu));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { double T = s3; s3 = s2; s2 = T; }
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x34u, st32(s3));
    eax = esp;
    e.sw32(esp + 0x3cu, x0.u[0]);
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x50u)));
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.rf(esi + 0x44u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x24u, st32(s2));
    s2 = ld(e.rf(esi + 0x48u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x28u, st32(s2));
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x18u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x54u)));
    e.swf(esp + 0x50u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x58u)));
    e.swf(esp + 0x54u, st32(s1));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x44u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x50u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.sw32(esp + 0x44u, x1.u[0]);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.sw32(esp + 0x34u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x3cu);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x54u)));
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x40u);
    e.swf(esp + 0x28u, st32(s0));
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x50u;
    ecx = esp + 0x44u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9d74b8u); CallRet r = e.call(0x85fb30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9d74b8u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_LineRgbaFloatsOneColour
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x24u);
    edx = e.sr32(esp + 0x28u);
    x1 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x3cu);
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x40u);
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x50u;
    ecx = esp + 0x44u;
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9d7544u); CallRet r = e.call(0x85fb30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9d7544u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_LineRgbaFloatsOneColour
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x28u, x0.u[0]);
    edx = e.sr32(esp + 0x28u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.sw32(esp + 0x3cu, x0.u[0]);
    ecx = e.sr32(esp + 0x3cu);
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x40u);
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x50u;
    ecx = esp + 0x44u;
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9d75d0u); CallRet r = e.call(0x85fb30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9d75d0u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_LineRgbaFloatsOneColour
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x28u, x0.u[0]);
    edx = e.sr32(esp + 0x28u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.sw32(esp + 0x3cu, x0.u[0]);
    ecx = e.sr32(esp + 0x3cu);
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x40u);
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x50u;
    ecx = esp + 0x44u;
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9d765cu); CallRet r = e.call(0x85fb30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9d765cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_LineRgbaFloatsOneColour
    eax = e.r32(esi + 0x88u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_9d776c;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(esi + 0x60u));
    s0 = xadd<PC>(s0, e.r64f(0xce3d88u));
    e.swf(esp + 0x14u, st32(s0));
    if (!zf) goto L_9d76a8;
    s0 = ld(e.rf(esi + 0x54u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x58u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x44u)));
    goto L_9d76ce;
L_9d76a8:;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x54u)));
    e.swf(esp + 0x40u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x58u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x44u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
L_9d76ce:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.sw32(esp + 0x24u, x0.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.sw32(esp + 0x28u, x0.u[0]);
    edx = e.sr32(esp + 0x28u);
    e.swf(esp + 0x20u, st32(s0));
    x1 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.sw32(esp + 0x3cu, x0.u[0]);
    ecx = e.sr32(esp + 0x3cu);
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x40u);
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    x1 = X{{e.r32(esi + 0x44u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x48u), 0u, 0u, 0u}};
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x50u;
    ecx = esp + 0x44u;
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9d776cu); CallRet r = e.call(0x85fb30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9d776cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_LineRgbaFloatsOneColour
L_9d776c:;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x48u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x87fc60 BSP_Landscape_HeightAtWorldOrDefault: 15 lenh exe, ret 0x4 -> st0
template <int PC, class E> CallRet l_87fc60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 A = e.r32(ecx + 0x3d0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_87fc8c;
    eax = e.sr32(esp + 0x4u);
    s0 = ld(e.rf(eax + 0x4u));
    ecx = e.r32(ecx + 0x3d0u);
    edx = e.r32(ecx);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax));
    eax = e.r32(edx + 0x2cu);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x87fc89u); CallRet r = e.call(eax, ecx, A, 2, RET_ST0, edx); e.popchk(0x87fc89u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // 
    e.ret_esp(esp + 8u); return CallRet{eax, s0, edx};
L_87fc8c:;
    s0 = ld(e.rf(0xd7a260u));
    e.ret_esp(esp + 8u); return CallRet{eax, s0, edx};
}

// 0x96ead0 BSP_SurrenderSubscription_Save: 30 lenh exe, ret 0x4
template <int PC, class E> CallRet l_96ead0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edi = ecx;
    e.w32(eax, 0x0u);
    ecx = e.r32(edi + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_96eaeb;
    ecx = 0xf8a0c8u;
L_96eaeb:;
    esi = e.sr32(esp + 0x14u);
    e.w32(eax + 0x4u, ecx);
    esp = (u32)(esp - 0x8u);
    eax = esp;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xce49c0u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x96eb0du); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0x96eb0du, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    esp = (u32)(esp - 0x8u);
    eax = esp;
    edx = edi + 0xcu;
    ecx = esi;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0xd14754u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x96eb29u); CallRet r = e.call(0x96e460u, ecx, A, 2, RET_EAX, edx); e.popchk(0x96eb29u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ArchiveWriter_SaveIntSet
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa869b0 BSP_SoundStream_DrawDebug: 123 lenh exe, ret 0x8
template <int PC, class E> CallRet l_a869b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    esp = (u32)(esp - 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x20u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_a86b25;
    ecx = e.r32(esi + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa869d8u); CallRet r = e.call(0xc2de18u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa869d8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 A = eax, B = (u32)(0x2bu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_a869ed;
    ecx = e.r32(0xf8bbd8u);
    { u32 V = 0xd5ab94u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa869edu); CallRet r = e.call(0xa7a460u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa869edu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SoundSystem_SampleFmodMemoryStats
L_a869ed:;
    eax = e.r32(esi + 0x18u);
    ecx = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_a869fa;
    eax = ecx;
L_a869fa:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x3cu, eax);
    s0 = (double)(i32)e.sr32(esp + 0x3cu);
    if ((sf==of)) goto L_a86a0c;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_a86a0c:;
    s0 = xdiv<PC>(s0, e.r64f(0xce47a0u));
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x34u, st32(s0));
    if (!zf) goto L_a86a22;
    edi = 0xf8bbeeu;
L_a86a22:;
    { e.retslot(esp - 4, 0xa86a27u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa86a27u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    s0 = ld(e.srf(esp + 0x34u));
    edx = e.r32(esi + 0x20u);
    ecx = e.r32(edx * 4 + 0xe12f00u);
    ebx = e.sr32(ebp + 0x8u);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(ebp + 0xcu);
    { u32 V = 0xd5b274u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    x0.u[0] = bitsf((float)(i32)(edi));
    e.sw32(esp + 0x4u, x0.u[0]);
    x0.u[0] = bitsf((float)(i32)(ebx));
    e.sw32(esp, x0.u[0]);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa86a64u); CallRet r = e.call(0x4b47e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa86a64u, 0); edx = r.edx; }   // 
    ecx = 0u;
    edi = (u32)(edi + 0xcu);
    esp = (u32)(esp + 0x20u);
    { u32 A = e.r32(esi + 0x4cu), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(ebp + 0xcu, edi);
    e.sw32(esp + 0x34u, ecx);
    if ((zf||sf!=of)) goto L_a86b31;
    ebx = (u32)(ebx + 0x20u);
    x0.u[0] = bitsf((float)(i32)(ebx));
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x2cu, ecx);
    e.sw32(esp + 0x28u, ecx);
    goto L_a86a97;
L_a86a93:;
    ecx = e.sr32(esp + 0x2cu);
L_a86a97:;
    eax = e.r32(esi + 0x3cu);
    ebx = e.r32(eax + 0x8u);
    eax = e.r32(eax + 0x8u);
    edi = e.r32(esi + 0x48u);
    edi = (u32)(edi + e.sr32(esp + 0x28u));
    eax = (u32)(eax + ecx);
    eax = e.r32(eax + 0x4u);
    ebx = (u32)(ebx + ecx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x30u, eax);
    if (!zf) goto L_a86abe;
    e.sw32(esp + 0x30u, 0xf8bbeeu);
L_a86abe:;
    { e.retslot(esp - 4, 0xa86ac3u); CallRet r = e.call(0x4c14c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa86ac3u, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticSink_GetOrCreate
    s0 = ld(e.rf(edi + 0x4u));
    edx = e.r32(ebx + 0x10u);
    ecx = e.r32(edx * 4 + 0xe12f10u);
    edx = e.sr32(esp + 0x30u);
    edi = e.sr32(ebp + 0xcu);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x48u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5b264u; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    x0.u[0] = bitsf((float)(i32)(edi));
    e.sw32(esp + 0x4u, x0.u[0]);
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa86afeu); CallRet r = e.call(0x4b47e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa86afeu, 0); edx = r.edx; }   // 
    eax = e.sr32(esp + 0x54u);
    e.sw32(esp + 0x48u, (u32)(e.sr32(esp + 0x48u) + 0xcu));
    e.sw32(esp + 0x4cu, (u32)(e.sr32(esp + 0x4cu) + 0x14u));
    eax = (u32)(eax + 0x1u);
    edi = (u32)(edi + 0xcu);
    esp = (u32)(esp + 0x20u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(ebp + 0xcu, edi);
    e.sw32(esp + 0x34u, eax);
    if ((sf!=of)) { e.tick(); goto L_a86a93; }
L_a86b25:;
    eax = e.sr32(ebp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_a86b31:;
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xa8a8c0 BSP_ShadowTargetSingleton_Destroy: 40 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a8a8c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb63c0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x8u, edi);
    e.w32(edi, 0xd5b554u);
    e.sw32(esp + 0x1cu, 0x0u);
    { e.retslot(esp - 4, 0xa8a8f3u); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8a8f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    esi = e.r32(eax + 0x10u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xcu, 0xce37fcu);
    e.sw32(esp + 0x10u, esi);
    if (zf) goto L_a8a911;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8a90du); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8a90du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0x1u));
L_a8a911:;
    e.sw8(esp + 0x1cu, 0x1u);
    { e.retslot(esp - 4, 0xa8a91bu); CallRet r = e.call(0x415350u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8a91bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SingletonLifetime_GetManager
    ecx = e.r32(0xf8bbf0u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8a929u); CallRet r = e.call(0xbcfca0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8a929u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SingletonLifetime_Unregister
    e.w32(0xf8bbf0u, 0x0u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8a942;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8a942u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8a942u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a8a942:;
    ecx = e.sr32(esp + 0x14u);
    e.w32(edi, 0xce3818u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xaa2660 BSP_GUI_ResolveTextureAndAtlasUV: 128 lenh exe, ret 0x10
template <int PC, class E> CallRet l_aa2660(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x8u);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_aa2672;
    eax = 0xf8bc60u;
L_aa2672:;
    ecx = e.r32(0xf8c26cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaa267eu); CallRet r = e.call(0xaefb20u, ecx, A, 1, RET_EAX, edx); e.popchk(0xaa267eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlas_FindItem
    edi = eax;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aa27cc;
    esi = e.sr32(esp + 0x10u);
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(esi)));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_aa269d;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_aa269f;
L_aa269d:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0u);
L_aa269f:;
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xsub<PC>(s1, ld(e.rf(esi + 0x4u)));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_aa26b1;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_aa26b3;
L_aa26b1:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
L_aa26b3:;
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(edi + 0x14u));
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(edi + 0x18u));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(edi + 0x1cu));
    e.wf(esi + 0x8u, st32(s0));
    s0 = ld(e.rf(edi + 0x20u));
    e.wf(esi + 0xcu, st32(s0));
    if (zf) goto L_aa26dc;
    s0 = ld(e.rf(esi + 0x8u));
    x0 = X{{e.r32(esi), 0u, 0u, 0u}};
    e.wf(esi, st32(s0));
    e.w32(esi + 0x8u, x0.u[0]);
L_aa26dc:;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_aa26f0;
    s0 = ld(e.rf(esi + 0xcu));
    x0 = X{{e.r32(esi + 0x4u), 0u, 0u, 0u}};
    e.wf(esi + 0x4u, st32(s0));
    e.w32(esi + 0xcu, x0.u[0]);
L_aa26f0:;
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    x1 = X{{e.r32(ebx), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_aa27b6;
    x1 = X{{e.r32(ebx + 0x4u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_aa27b6;
    ecx = e.r32(edi + 0x8u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x3cu);
    { e.retslot(esp - 4, 0xaa2725u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaa2725u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_aa2737;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_aa2737:;
    ecx = e.r32(edi + 0x8u);
    e.swf(esp + 0x14u, st32(s0));
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x40u);
    { e.retslot(esp - 4, 0xaa2745u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xaa2745u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_aa2757;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_aa2757:;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(esi)));
    e.swf(esp + 0x10u, st32(s0));
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x10u, eax);
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    s0 = xdiv<PC>(s0, e.r64f(0xcec380u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(ebx, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xsub<PC>(s1, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0x10u, st32(s1));
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x10u, ecx);
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x18u)));
    s1 = xdiv<PC>(s1, e.r64f(0xcef1b8u));
    s0 = xmul<PC>(s0, s1);
    e.wf(ebx + 0x4u, st32(s0));
L_aa27b6:;
    edx = e.r32(edi + 0x8u);
    edx = (u32)(edx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xaa27c3u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xaa27c3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(edi + 0x8u);
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_aa27cc:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x64u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xaa27dcu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xaa27dcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xaa2b30 BSP_GUI_PreloadTexture: 19 lenh exe, ret 0x4
template <int PC, class E> CallRet l_aa2b30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    s0 = 1.0;
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    eax = esp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x24u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, x0.u[0]);
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xaa2b70u); CallRet r = e.call(0xaa2660u, ecx, A, 4, RET_EAX, edx); e.popchk(0xaa2b70u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GUI_ResolveTextureAndAtlasUV
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xad77e0 BSP_FoliageTypeRecord_Destroy: 50 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ad77e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb9546u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    eax = e.r32(esi + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0x1u);
    if (zf) goto L_ad7822;
    ecx = e.r32(esi + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad781bu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad781bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7822u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7822u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad7822:;
    eax = e.r32(esi + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x10u, 0x0u);
    if (zf) goto L_ad7844;
    ecx = e.r32(esi + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad783du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad783du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7844u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7844u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad7844:;
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xffffffffu);
    if (zf) goto L_ad7869;
    esi = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad7862u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7862u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7869u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7869u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad7869:;
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xad7b90 BSP_FoliageSystem_RemoveLandscape: 387 lenh exe, ret 0x4
template <int PC, class E> CallRet l_ad7b90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_ad7eba;
    ebp = e.sr32(esp + 0x14u);
    edi = 0u;
    goto L_ad7bb0;
L_ad7bb0:;
    ecx = e.r32(esi + 0x58u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7cfc;
    eax = e.r32(esi + 0x5cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_ad7cfc;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7bdb;
    eax = e.r32(esi + 0x5cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7be0;
L_ad7bdb:;
    { e.retslot(esp - 4, 0xad7be0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7be0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7be0:;
    eax = e.r32(esi + 0x58u);
    ecx = e.r32(eax + edi * 4);
    eax = e.r32(ecx);
    ecx = e.r32(ebp + 0x20u);
    edx = e.r32(eax + 0x20u);
    eax = (u32)(eax + 0x20u);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7cf4;
    { u32 A = edx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7c05;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    eax = ecx;
    goto L_ad7c20;
L_ad7c05:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7c10;
    eax = 0x1u;
    goto L_ad7c20;
L_ad7c10:;
    edx = e.r32(ebp + 0x24u);
    eax = e.r32(eax + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad7c1du); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xad7c1du, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_ad7c20:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7cf4;
    ecx = e.r32(esi + 0x58u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7c40;
    eax = e.r32(esi + 0x5cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7c45;
L_ad7c40:;
    { e.retslot(esp - 4, 0xad7c45u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7c45u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7c45:;
    ecx = e.r32(esi + 0x58u);
    edx = e.r32(ecx + edi * 4);
    { u32 A = e.r32(edx + 0x14u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ad7cf4;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7c64;
    eax = e.r32(esi + 0x5cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7c69;
L_ad7c64:;
    { e.retslot(esp - 4, 0xad7c69u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7c69u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7c69:;
    ecx = e.r32(esi + 0x58u);
    ecx = e.r32(ecx + edi * 4);
    eax = esi + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7c78u); CallRet r = e.call(0xae1e00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7c78u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x58u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7c8b;
    eax = e.r32(esi + 0x5cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7c90;
L_ad7c8b:;
    { e.retslot(esp - 4, 0xad7c90u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7c90u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7c90:;
    edx = e.r32(esi + 0x58u);
    ebp = e.r32(edx + edi * 4);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7caa;
    ecx = ebp;
    { e.retslot(esp - 4, 0xad7ca1u); CallRet r = e.call(0xae1c80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7ca1u, 0); eax = r.eax; edx = r.edx; }   // BSP_BushGroup_Destruct
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7ca7u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7ca7u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_ad7caa:;
    ebp = e.r32(esi + 0x58u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x5cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ad7cb7;
    { e.retslot(esp - 4, 0xad7cb7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7cb7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7cb7:;
    ebp = ebp + edi * 4;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x5cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_ad7cc5;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x58u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_ad7cca;
L_ad7cc5:;
    { e.retslot(esp - 4, 0xad7ccau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7ccau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7cca:;
    eax = e.r32(esi + 0x5cu);
    ecx = ebp + 0x4u;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_ad7ce9;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xad7ce6u); CallRet r = e.call(0xbf67a7u, ecx, A, 4, RET_EAX, edx); e.popchk(0xad7ce6u, 0); eax = r.eax; edx = r.edx; }   // _memmove_s
    esp = (u32)(esp + 0x10u);
L_ad7ce9:;
    e.w32(esi + 0x5cu, (u32)(e.r32(esi + 0x5cu) + 0xfffffffcu));
    ebp = e.sr32(esp + 0x14u);
    edi = (u32)(edi - 0x1u);
L_ad7cf4:;
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_ad7bb0;
L_ad7cfc:;
    edi = 0u;
    edi = edi;
L_ad7d00:;
    ecx = e.r32(esi + 0x68u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7e4c;
    eax = e.r32(esi + 0x6cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_ad7e4c;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7d2b;
    eax = e.r32(esi + 0x6cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7d30;
L_ad7d2b:;
    { e.retslot(esp - 4, 0xad7d30u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7d30u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7d30:;
    eax = e.r32(esi + 0x68u);
    ecx = e.r32(eax + edi * 4);
    eax = e.r32(ecx);
    ecx = e.r32(ebp + 0x20u);
    edx = e.r32(eax + 0x20u);
    eax = (u32)(eax + 0x20u);
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7e44;
    { u32 A = edx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7d55;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    eax = ecx;
    goto L_ad7d70;
L_ad7d55:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ad7d60;
    eax = 0x1u;
    goto L_ad7d70;
L_ad7d60:;
    edx = e.r32(ebp + 0x24u);
    eax = e.r32(eax + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad7d6du); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xad7d6du, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_ad7d70:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7e44;
    ecx = e.r32(esi + 0x68u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7d90;
    eax = e.r32(esi + 0x6cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7d95;
L_ad7d90:;
    { e.retslot(esp - 4, 0xad7d95u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7d95u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7d95:;
    ecx = e.r32(esi + 0x68u);
    edx = e.r32(ecx + edi * 4);
    { u32 A = e.r32(edx + 0x8u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ad7e44;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7db4;
    eax = e.r32(esi + 0x6cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7db9;
L_ad7db4:;
    { e.retslot(esp - 4, 0xad7db9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7db9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7db9:;
    ecx = e.r32(esi + 0x68u);
    ecx = e.r32(ecx + edi * 4);
    eax = esi + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7dc8u); CallRet r = e.call(0xae4f30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7dc8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x68u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7ddb;
    eax = e.r32(esi + 0x6cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_ad7de0;
L_ad7ddb:;
    { e.retslot(esp - 4, 0xad7de0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7de0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7de0:;
    edx = e.r32(esi + 0x68u);
    ebp = e.r32(edx + edi * 4);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7dfa;
    ecx = ebp;
    { e.retslot(esp - 4, 0xad7df1u); CallRet r = e.call(0xae4c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7df1u, 0); eax = r.eax; edx = r.edx; }   // BSP_TreeGroup_Destruct
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7df7u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7df7u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_ad7dfa:;
    ebp = e.r32(esi + 0x68u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x6cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ad7e07;
    { e.retslot(esp - 4, 0xad7e07u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7e07u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7e07:;
    ebp = ebp + edi * 4;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x6cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_ad7e15;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x68u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_ad7e1a;
L_ad7e15:;
    { e.retslot(esp - 4, 0xad7e1au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7e1au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ad7e1a:;
    eax = e.r32(esi + 0x6cu);
    ecx = ebp + 0x4u;
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_ad7e39;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xad7e36u); CallRet r = e.call(0xbf67a7u, ecx, A, 4, RET_EAX, edx); e.popchk(0xad7e36u, 0); eax = r.eax; edx = r.edx; }   // _memmove_s
    esp = (u32)(esp + 0x10u);
L_ad7e39:;
    e.w32(esi + 0x6cu, (u32)(e.r32(esi + 0x6cu) + 0xfffffffcu));
    ebp = e.sr32(esp + 0x14u);
    edi = (u32)(edi - 0x1u);
L_ad7e44:;
    edi = (u32)(edi + 0x1u);
    e.tick(); goto L_ad7d00;
L_ad7e4c:;
    edi = 0u;
    { u32 A = e.r32(esi + 0x4cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_ad7eba;
L_ad7e53:;
    eax = e.r32(esi + 0x48u);
    ecx = e.r32(eax + edi * 4);
    { u32 A = e.r32(ecx + 0x44u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = eax + edi * 4;
    if (!zf) goto L_ad7eb2;
    ebx = ecx;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7e7c;
    { e.retslot(esp - 4, 0xad7e6cu); CallRet r = e.call(0xad7880u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7e6cu, 0); eax = r.eax; edx = r.edx; }   // BSP_FoliageRefObject_Destroy_Provisional
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7e72u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7e72u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(ebp, 0x0u);
L_ad7e7c:;
    edx = e.r32(esi + 0x4cu);
    edx = (u32)(edx - 0x1u);
    { u32 A = edi, B = (u32)(edx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    eax = edi;
    if ((sf==of)) goto L_ad7ea9;
    goto L_ad7e90;
L_ad7e90:;
    ecx = e.r32(esi + 0x48u);
    edx = e.r32(ecx + eax * 4 + 0x4u);
    ecx = ecx + eax * 4;
    e.w32(ecx, edx);
    ecx = e.r32(esi + 0x4cu);
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx - 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_ad7e90; }
L_ad7ea9:;
    e.w32(esi + 0x4cu, (u32)(e.r32(esi + 0x4cu) + 0xffffffffu));
    edi = (u32)(edi - 0x1u);
    ebx = 0u;
L_ad7eb2:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_ad7e53; }
L_ad7eba:;
    { u32 A = e.r32(esi + 0x9cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7f47;
    e.w32(esi + 0x9cu, ebx);
    ecx = e.r32(0xf8c26cu);
    ebp = esi + 0x8cu;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7edeu); CallRet r = e.call(0xaefa30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7edeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlas_Unload
    eax = e.r32(esi + 0x7cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x7cu;
    if (zf) goto L_ad7f07;
    ecx = e.r32(edi + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7f02;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad7efbu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7efbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7f02u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7f02u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad7f02:;
    e.w32(edi + 0x4u, ebx);
    e.w32(edi, ebx);
L_ad7f07:;
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7f1f;
    edx = e.r32(edi);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7f1cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7f1cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad7f1f:;
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7f47;
    eax = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad7f2fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad7f2fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(edi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7f47;
    ecx = e.r32(ebp);
    edx = e.r32(edi + 0x4u);
    eax = e.r32(ebp + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7f44u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7f44u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad7f47:;
    { u32 A = e.r32(esi + 0xa0u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7fd9;
    e.w32(esi + 0xa0u, ebx);
    ecx = e.r32(0xf8c26cu);
    edi = esi + 0x94u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xad7f6bu); CallRet r = e.call(0xaefa30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xad7f6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TextureAtlas_Unload
    eax = e.r32(esi + 0x84u);
    esi = (u32)(esi + 0x84u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7f9a;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7f95;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad7f8eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad7f8eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7f95u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7f95u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad7f95:;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi, ebx);
L_ad7f9a:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7fb2;
    ecx = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7fafu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7fafu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad7fb2:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7fd9;
    edx = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xad7fc2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xad7fc2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ad7fd9;
    eax = e.r32(edi);
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad7fd6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad7fd6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ad7fd9:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xada0d0 BSP_Landscape_LocalGridToWorldXZ: 33 lenh exe, ret 0xc
template <int PC, class E> CallRet l_ada0d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x1cu);
    s0 = ld(e.rf(ecx + 0x1cu));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x4u));
    esi = e.r32(ecx + 0x2cu);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.sw32(esp + 0xcu, x0.u[0]);
    s1 = xadd<PC>(s1, ld(e.rf(ecx + 0x80u)));
    e.swf(esp + 0x8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    s0 = xadd<PC>(s0, ld(e.rf(ecx + 0x84u)));
    e.swf(esp + 0x10u, st32(s0));
    if (!zf) goto L_ada115;
    ecx = esi;
    { e.retslot(esp - 4, 0xada115u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xada115u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ada115:;
    esi = (u32)(esi + 0xf0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xada12au); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xada12au, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    x1 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0x24u);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xadadc0 BSP_TerrainGrid_Resize: 82 lenh exe, ret 0xc
template <int PC, class E> CallRet l_adadc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x20u);
    eax = edi;
    eax = eax * ebp;
    esi = ecx;
    ecx = 0u;
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadadecu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xadadecu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = e.r32(esi);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x20u, eax);
    if ((sf!=of)) goto L_adae03;
    e.sw32(esp + 0x20u, edi);
L_adae03:;
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if ((sf!=of)) goto L_adae12;
    e.sw32(esp + 0x10u, ebp);
L_adae12:;
    edx = 0u;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_adae74;
    ecx = ebx;
    e.sw32(esp + 0x14u, ebx);
    edi = edi;
L_adae20:;
    eax = 0u;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_adae58;
L_adae26:;
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_adae46;
    { u32 A = edx, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_adae46;
    ebx = e.r32(esi);
    ebp = e.r32(esi + 0x8u);
    ebx = ebx * edx;
    ebx = (u32)(ebx + eax);
    ebx = e.r32(ebp + ebx * 4);
    ebp = e.sr32(esp + 0x24u);
    goto L_adae4c;
L_adae46:;
    ebx = e.sr32(esp + 0x28u);
    ebx = e.r32(ebx);
L_adae4c:;
    e.w32(ecx, ebx);
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_adae26; }
L_adae58:;
    ecx = e.sr32(esp + 0x14u);
    eax = edi * 4;
    edx = (u32)(edx + 0x1u);
    ecx = (u32)(ecx + eax);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ecx);
    if ((sf!=of)) { e.tick(); goto L_adae20; }
    ebx = e.sr32(esp + 0x18u);
L_adae74:;
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_adae8b;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadae81u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xadae81u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x8u, 0x0u);
L_adae8b:;
    e.w32(esi, edi);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x4u, ebp);
    e.w32(esi + 0x8u, ebx);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xadf7e0 BSP_TerrainBlockU8_Destroy: 77 lenh exe, ret 0x0
template <int PC, class E> CallRet l_adf7e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb9c98u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, ebx);
    e.w32(ebx, 0xd5d418u);
    ecx = e.r32(ebx + 0x24u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, edi);
    if (zf) goto L_adf817;
    { e.retslot(esp - 4, 0xadf817u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadf817u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
L_adf817:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esi = ebx + 0x28u;
    ebp = ebx + 0x38u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_adf84d;
L_adf822:;
    edi = e.r32(esi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_adf844;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadf832u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xadf832u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adf83e;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xadf83eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadf83eu, 0); eax = r.eax; edx = r.edx; }   // 
L_adf83e:;
    e.w32(esi, 0x0u);
L_adf844:;
    esi = (u32)(esi + 0x4u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_adf822; }
    edi = 0u;
L_adf84d:;
    esi = e.r32(ebx + 0x1cu);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_adf86e;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadf85fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xadf85fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adf86b;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xadf86bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadf86bu, 0); eax = r.eax; edx = r.edx; }   // 
L_adf86b:;
    e.w32(ebx + 0x1cu, edi);
L_adf86e:;
    esi = e.r32(ebx + 0x20u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_adf88e;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadf87fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xadf87fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adf88b;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xadf88bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadf88bu, 0); eax = r.eax; edx = r.edx; }   // 
L_adf88b:;
    e.w32(ebx + 0x20u, edi);
L_adf88e:;
    ecx = ebx;
    e.sw32(esp + 0x18u, 0xffffffffu);
    { e.retslot(esp - 4, 0xadf89du); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadf89du, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x85f310 BSP_WaterMineClass_CreateProjectile: 127 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_85f310(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc94b38u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x50u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x470u; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f336u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x85f336u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = 0x470u; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x85f345u); CallRet r = e.call(0xbf79f0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x85f345u, 0); eax = r.eax; edx = r.edx; }   // _memset
    esp = (u32)(esp + 0x10u);
    e.sw32(esp + 0x8u, esi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, 0x0u);
    if (zf) goto L_85f368;
    eax = e.sr32(esp + 0x68u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85f364u); CallRet r = e.call(0x85e9c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x85f364u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WaterMine_Construct
    esi = eax;
    goto L_85f36a;
L_85f368:;
    esi = 0u;
L_85f36a:;
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x6cu);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = e.r32(esi);
    edx = e.r32(edx + 0x98u);
    e.w32(esi + 0x54u, ecx);
    e.w32(esi + 0x314u, edi);
    ecx = e.r32(0xe188a8u);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, x1.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.sw32(esp + 0x30u, x1.u[0]);
    e.sw32(esp + 0x34u, x0.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    eax = e.r32(ecx + 0x19ccu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x6cu, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x85f40au); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x85f40au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.r32(esi + 0x314u);
    s0 = ld(e.rf(eax + 0x50u));
    eax = e.sr32(esp + 0x74u);
    e.swf(esp + 0x68u, st32(s0));
    ecx = esi + 0x74u;
    s0 = ld(e.rf(eax));
    s1 = ld(e.srf(esp + 0x68u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(esi + 0x318u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x31cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi + 0x320u, st32(s0));
    s0 = ld(e.rf(eax));
    e.wf(ecx + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ecx + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx + 0x28u, st32(s0));
    { e.retslot(esp - 4, 0x85f472u); CallRet r = e.call(0x85dc80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85f472u, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix_OrthonormalizeBasisRows
    eax = e.sr32(esp + 0x70u);
    s0 = ld(e.rf(eax));
    edi = esi + 0x310u;
    e.wf(esi + 0xa4u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0xa8u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0xacu, st32(s0));
    s0 = ld(e.rf(eax));
    e.wf(edi + 0x60u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(edi + 0x64u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edi + 0x68u, st32(s0));
    s0 = ld(e.rf(eax));
    e.wf(edi + 0x6cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(edi + 0x70u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edi + 0x74u, st32(s0));
    e.w8(esi + 0xc8u, 0x0u);
    e.w8(esi + 0x10cu, 0x0u);
    esi = e.r32(esi + 0x48u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_85f4de;
    ecx = ecx;
L_85f4d0:;
    ecx = esi;
    { e.retslot(esp - 4, 0x85f4d7u); CallRet r = e.call(0x42ed50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85f4d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SceneNode_InvalidateSubtreePose
    esi = e.r32(esi + 0x44u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_85f4d0; }
L_85f4de:;
    ecx = e.sr32(esp + 0x58u);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x8c44b0 BSP_LuaBinding_SetLight: 289 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8c44b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca0dbeu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x520u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c44e8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c44e8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    ebx = e.sr32(esp + 0x14u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8c4516;
    edi = e.sr32(esp + 0x10u);
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd14f14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8c4503u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8c4503u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8c450fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c450fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8c4516u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8c4516u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8c4516:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.r8(0xf886fcu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8c456a;
    e.w32(0xf886fcu, (u32)(e.r32(0xf886fcu) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x53cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8c453eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x8c453eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf886f8u, ebp);
    if (zf) goto L_8c4563;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8c455cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c455cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8c4563u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8c4563u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8c4563:;
    e.sw32(esp + 0x538u, edi);
L_8c456a:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8c4574u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8c4574u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw32(esp + 0x53cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8c458du); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8c458du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x2u;
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x540u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c45a8u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c45a8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = 0xce60dcu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x540u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c45c1u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c45c1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x538u, 0x5u);
    { e.retslot(esp - 4, 0x8c45d2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c45d2u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c45e2u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c45e2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x538u, 0x6u);
    { e.retslot(esp - 4, 0x8c45f1u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8c45f1u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    s0 = xdiv<PC>(s0, e.r64f(0xce4b48u));
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ecx + 0x5fcu);
    ecx = esp + 0x18u;
    e.sw8(esp + 0x538u, 0x5u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edx + 0xf48u, st32(s0));
    { e.retslot(esp - 4, 0x8c4622u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4622u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c4631u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c4631u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x538u, 0x7u);
    { e.retslot(esp - 4, 0x8c4640u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8c4640u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    s0 = xdiv<PC>(s0, e.r64f(0xce4b48u));
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ecx + 0x5fcu);
    ecx = esp + 0x18u;
    e.sw8(esp + 0x538u, 0x5u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edx + 0xf4cu, st32(s0));
    { e.retslot(esp - 4, 0x8c4671u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4671u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c4681u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c4681u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x538u, 0x8u);
    { e.retslot(esp - 4, 0x8c4690u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8c4690u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    s0 = xdiv<PC>(s0, e.r64f(0xce4b48u));
    ecx = e.r32(0xe188a8u);
    edx = e.r32(ecx + 0x5fcu);
    e.sw8(esp + 0x538u, 0x5u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edx + 0xf50u, st32(s0));
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x8c46c1u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c46c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x5fcu);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(ecx + 0xf54u, x0.u[0]);
    ecx = esp + 0x40u;
    e.sw8(esp + 0x538u, (u8)ebx);
    { e.retslot(esp - 4, 0x8c46ecu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c46ecu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c46fbu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c46fbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = 0xce60d4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x540u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c4714u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c4714u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x18u;
    e.sw8(esp + 0x538u, 0xbu);
    { e.retslot(esp - 4, 0x8c4725u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4725u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c4735u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c4735u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x538u, 0xcu);
    { e.retslot(esp - 4, 0x8c4744u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8c4744u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    s0 = xdiv<PC>(s0, e.r64f(0xce4b48u));
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x5fcu);
    e.sw8(esp + 0x538u, 0xbu);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(ecx + 0xfc8u, st32(s0));
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0x8c4774u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4774u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c4783u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c4783u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x538u, 0xdu);
    { e.retslot(esp - 4, 0x8c4792u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8c4792u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    s0 = xdiv<PC>(s0, e.r64f(0xce4b48u));
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x5fcu);
    e.sw8(esp + 0x538u, 0xbu);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(ecx + 0xfccu, st32(s0));
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0x8c47c2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c47c2u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c47d2u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c47d2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x538u, 0xeu);
    { e.retslot(esp - 4, 0x8c47e1u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8c47e1u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    s0 = xdiv<PC>(s0, e.r64f(0xce4b48u));
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x5fcu);
    e.sw8(esp + 0x538u, 0xbu);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(ecx + 0xfd0u, st32(s0));
    ecx = esp + 0x2cu;
    { e.retslot(esp - 4, 0x8c4811u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4811u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x5fcu);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0x40u;
    e.w32(eax + 0xfd4u, x0.u[0]);
    e.sw8(esp + 0x538u, (u8)ebx);
    { e.retslot(esp - 4, 0x8c483du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c483du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c484cu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c484cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = 0xce9290u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x540u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c4865u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c4865u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = eax;
    e.sw8(esp + 0x53cu, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8c487au); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); e.popchk(0x8c487au, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x5fcu);
    s0 = xdiv<PC>(s0, e.r64f(0xce3d20u));
    e.sw8(esp + 0x538u, 0xfu);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(ecx + 0x1004u, st32(s0));
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x8c48b0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c48b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x538u, (u8)ebx);
    { e.retslot(esp - 4, 0x8c48c0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c48c0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c48cfu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c48cfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    { u32 V = 0xce9280u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x540u, 0x11u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8c48e8u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8c48e8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = eax;
    e.sw8(esp + 0x53cu, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8c48fdu); CallRet r = e.call(0xb66330u, ecx, A, 1, RET_ST0, edx); e.popchk(0x8c48fdu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_LuaReference_GetFloatOrDefault
    s0 = xmul<PC>(s0, e.r64f(0xce3d28u));
    edx = e.r32(0xe188a8u);
    eax = e.r32(edx + 0x5fcu);
    s0 = xdiv<PC>(s0, e.r64f(0xce3d20u));
    ecx = esp + 0x18u;
    e.sw8(esp + 0x538u, 0x11u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(eax + 0x1008u, st32(s0));
    { e.retslot(esp - 4, 0x8c4934u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4934u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x538u, (u8)ebx);
    { e.retslot(esp - 4, 0x8c4944u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4944u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.r32(0xe188a8u);
    { e.retslot(esp - 4, 0x8c494fu); CallRet r = e.call(0x4c9ec0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c494fu, 0); eax = r.eax; edx = r.edx; }   // BSP_Scene_EnsureDefaultLighting
    ecx = esp + 0x54u;
    { e.retslot(esp - 4, 0x8c4958u); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c4958u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ecx = esp + 0x54u;
    esi = eax;
    e.sw8(esp + 0x538u, 0x1u);
    { e.retslot(esp - 4, 0x8c496bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c496bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x68u;
    e.sw32(esp + 0x538u, edi);
    { e.retslot(esp - 4, 0x8c497bu); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8c497bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x530u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x52cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x9daf60 BSP_ShipAiLand_DebugDraw: 35 lenh exe, ret 0x8
template <int PC, class E> CallRet l_9daf60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0x1u;
    { u8 A = e.r8(0xf8a700u), B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    if (!zf) goto L_9dafa2;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(0xf8a700u, (u32)(e.r32(0xf8a700u) | eax));
    e.w32(0xf8a6f0u, x0.u[0]);
    e.w32(0xf8a6f4u, x0.u[0]);
    e.w32(0xf8a6f8u, x1.u[0]);
    e.w32(0xf8a6fcu, x0.u[0]);
L_9dafa2:;
    eax = e.r32(edi + 0x4u);
    esi = e.r32(eax + 0xaa8u);
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_9dafbb;
    ecx = esi;
    { e.retslot(esp - 4, 0x9dafbbu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x9dafbbu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_9dafbb:;
    ecx = e.r32(0xf8a6f0u);
    edx = e.r32(0xf8a6f4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(0xf8a6f8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(0xf8a6fcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = edi + 0x18u;
    ecx = esi + 0xfcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x9daff1u); CallRet r = e.call(0x85fff0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x9daff1u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_ArrowRgbaFloatsOneColour
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x880cd0 BSP_Landscape_Teardown: 18 lenh exe, ret 0x0
template <int PC, class E> CallRet l_880cd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_880cdf;
    eax = esi + 0x1e4u;
    goto L_880ce1;
L_880cdf:;
    eax = 0u;
L_880ce1:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x880ce7u); CallRet r = e.call(0x42e630u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x880ce7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SpatialIndex_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x880ceeu); CallRet r = e.call(0x98a500u, ecx, A, 1, RET_EAX, edx); e.popchk(0x880ceeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SpatialIndex_DetachNode
    { e.retslot(esp - 4, 0x880cf3u); CallRet r = e.call(0x4c17d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x880cf3u, 0); eax = r.eax; edx = r.edx; }   // BSP_AvoidZoneRegistry_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0x880cfau); CallRet r = e.call(0x423af0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x880cfau, 0); eax = r.eax; edx = r.edx; }   // BSP_AvoidZoneRegistry_ResetLayers
    e.w32(esi + 0x2dcu, 0x0u);
    ecx = esi;
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(0x9277f0u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0x8ca1f0 BSP_LuaBinding_SetGUIHighlight: 158 lenh exe, ret 0x0
template <int PC, class E> CallRet l_8ca1f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xca1b50u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x514u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ebp = 0u;
    { u32 V = 0x1du; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ca228u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8ca228u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x18u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ca256;
    esi = e.sr32(esp + 0x14u);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd154acu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ca243u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8ca243u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ca24fu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca24fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ca256u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8ca256u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ca256:;
    edi = (u32)(edi | 0xffffffffu);
    { u8 A = e.r8(0xf88828u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_8ca2aa;
    e.w32(0xf88828u, (u32)(e.r32(0xf88828u) | 0x1u));
    { u32 V = 0xd11294u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x530u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ca27eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x8ca27eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(0xf88824u, ebp);
    if (zf) goto L_8ca2a3;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x8ca29cu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca29cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ca2a3u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8ca2a3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_8ca2a3:;
    e.sw32(esp + 0x52cu, edi);
L_8ca2aa:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ca2b4u); CallRet r = e.call(0xb66c00u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8ca2b4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_ConstructBorrowed
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw32(esp + 0x530u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ca2cdu); CallRet r = e.call(0xb679b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8ca2cdu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_OpenCallFrame
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x2u;
    ecx = esp + 0x28u;
    e.sw8(esp + 0x534u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ca2e8u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8ca2e8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x3u);
    { e.retslot(esp - 4, 0x8ca2f7u); CallRet r = e.call(0x8c9f80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca2f7u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaGui_FindWidgetFromStringArg
    ecx = esp + 0x48u;
    esi = eax;
    e.sw8(esp + 0x52cu, (u8)ebx);
    { e.retslot(esp - 4, 0x8ca309u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca309u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ca406;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ca321u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8ca321u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x4u);
    { e.retslot(esp - 4, 0x8ca330u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca330u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x34u;
    e.sw8(esp + 0x13u, (u8)eax);
    e.sw8(esp + 0x52cu, (u8)ebx);
    { e.retslot(esp - 4, 0x8ca344u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca344u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x20u;
    e.sw8(esp + 0x14u, 0x0u);
    { e.retslot(esp - 4, 0x8ca352u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca352u, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8ca389;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ca366u); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8ca366u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x5u);
    { e.retslot(esp - 4, 0x8ca375u); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca375u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x34u;
    e.sw8(esp + 0x14u, (u8)eax);
    e.sw8(esp + 0x52cu, (u8)ebx);
    { e.retslot(esp - 4, 0x8ca389u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca389u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ca389:;
    ecx = esp + 0x20u;
    e.sw8(esp + 0x1cu, 0x0u);
    { e.retslot(esp - 4, 0x8ca397u); CallRet r = e.call(0xb663f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca397u, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_ReadDword0C_00b663f0
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8ca3cf;
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8ca3acu); CallRet r = e.call(0xb677e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8ca3acu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_ArgumentAt
    ecx = eax;
    e.sw8(esp + 0x52cu, 0x6u);
    { e.retslot(esp - 4, 0x8ca3bbu); CallRet r = e.call(0xb66250u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca3bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetBoolean
    ecx = esp + 0x34u;
    e.sw8(esp + 0x1cu, (u8)eax);
    e.sw8(esp + 0x52cu, (u8)ebx);
    { e.retslot(esp - 4, 0x8ca3cfu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca3cfu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
L_8ca3cf:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_8ca3f4;
    edx = e.sr32(esp + 0x1cu);
    eax = e.sr32(esp + 0x14u);
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x21d4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x8ca3f2u); CallRet r = e.call(0x6dae20u, ecx, A, 3, RET_EAX, edx); e.popchk(0x8ca3f2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_MarkerManager_AddGuiHighlight
    goto L_8ca406;
L_8ca3f4:;
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + 0x21d4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8ca406u); CallRet r = e.call(0x6dc5a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8ca406u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MarkerManager_RemoveGuiHighlight
L_8ca406:;
    ecx = esp + 0x20u;
    { e.retslot(esp - 4, 0x8ca40fu); CallRet r = e.call(0xb66400u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca40fu, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_ResultCount
    ecx = esp + 0x20u;
    esi = eax;
    e.sw8(esp + 0x52cu, 0x1u);
    { e.retslot(esp - 4, 0x8ca422u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca422u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x52cu, edi);
    { e.retslot(esp - 4, 0x8ca432u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8ca432u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x524u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x520u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x92a6d0 BSP_HullSurfaceSpray: 142 lenh exe, ret 0x0
template <int PC, class E> CallRet l_92a6d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x70u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = 0x1u;
    { e.retslot(esp - 4, 0x92a6e1u); CallRet r = e.call(0xbd2fc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92a6e1u, 0); eax = r.eax; edx = r.edx; }   // BSP_RandomThreads_NextU32
    edx = 0u;
    ecx = 0xau;
    if (!div32(eax, edx, ecx)) return e.trap(0x92a6e8u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_92a8ba;
    { e.retslot(esp - 4, 0x92a6f7u); CallRet r = e.call(0x424c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92a6f7u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameSettings_GetSingleton
    ecx = e.r32(esi + 0x354u);
    edx = esp + 0x20u;
    edi = eax;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92a70eu); CallRet r = e.call(0xc31f90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x92a70eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    s0 = ld(e.srf(esp + 0x20u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92a72au); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x92a72au, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x14u, st32(s0));
    esp = (u32)(esp - 0x8u);
    s0 = ld(e.srf(esp + 0x30u));
    ecx = 0x1u;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x92a74au); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x92a74au, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    ecx = e.r32(esi + 0x354u);
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x92a759u); CallRet r = e.call(0xc32000u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92a759u, 0); edx = r.edx; eax = r.eax; }   // BSP_Object_FieldAt8Accessor
    s0 = ld(e.rf(eax));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(eax + 0xcu));
    s3 = 0.0;
    s2 = xmul<PC>(s2, s3);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x18u));
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    s3 = xadd<PC>(s3, ld(e.rf(eax + 0x24u)));
    e.swf(esp + 0x8u, st32(s3));
    s3 = ld(e.rf(eax + 0x4u));
    x2 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    s3 = xmul<PC>(s3, s1);
    s4 = ld(e.rf(eax + 0x10u));
    s4 = xmul<PC>(s4, s0);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x1cu));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    s3 = xadd<PC>(s3, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.rf(eax + 0x8u));
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.rf(eax + 0x14u));
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, ld(e.rf(eax + 0x20u)));
    s0 = xadd<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_92a8ba;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = e.r32(0xe188a8u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x3cu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x48u, x1.u[0]);
    e.sw32(esp + 0x5cu, x1.u[0]);
    e.sw32(esp + 0x70u, x1.u[0]);
    e.sw32(esp + 0x78u, x2.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x1.u[0]);
    esi = e.r32(edx + 0x19ecu);
    ecx = esp;
    e.sw32(esp + 0x20u, esp);
    e.w32(ecx, 0x0u);
    eax = e.r32(edi + 0x72cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_92a885;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92a885u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x92a885u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_92a885:;
    edx = esi;
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x92a890u); CallRet r = e.call(0x868420u, ecx, A, 4, RET_EAX, edx); e.popchk(0x92a890u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PointEffect_CreateFromMatrix
    esi = e.r32(eax);
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_92a8b2;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x92a8a6u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x92a8a6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_92a8b2;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0x92a8b2u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x92a8b2u, 0); eax = r.eax; edx = r.edx; }   // 
L_92a8b2:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_92a8ba;
    e.w8(esi + 0x9u, 0x1u);
L_92a8ba:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x70u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xa8e2e0 BSP_DirectionalShadowBase_Construct: 414 lenh exe, ret 0x4
template <int PC, class E> CallRet l_a8e2e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb64dbu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x38u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    e.sw32(esp + 0x8u, ebx);
    e.w32(esi, 0xceb130u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.w32(esi + 0x4u, 0x1u);
    e.w32(esi + 0x34u, ebx);
    e.w32(esi, 0xd5b574u);
    e.w32(esi + 0x30u, ebx);
    e.w32(esi + 0x4f0u, ebx);
    e.w32(esi + 0x4f4u, ebx);
    e.w32(esi + 0x4f8u, ebx);
    e.w32(esi + 0x4fcu, ebx);
    e.w32(esi + 0x500u, ebx);
    e.w32(esi + 0x10u, ebx);
    e.w32(esi + 0x14u, ebx);
    e.w32(esi + 0x18u, ebx);
    e.w32(esi + 0x1cu, ebx);
    e.w32(esi + 0x20u, ebx);
    e.w32(esi + 0x24u, ebx);
    e.w32(esi + 0x28u, ebx);
    e.w32(esi + 0x2cu, ebx);
    e.w32(esi + 0x504u, ebx);
    eax = e.r32(0xf8bbf0u);
    eax = e.r32(eax + 0x4u);
    e.w32(esi + 0x388u, eax);
    ecx = e.r32(0xf8bbf0u);
    eax = e.r32(ecx + 0x8u);
    e.w32(esi + 0x38cu, eax);
    eax = e.sr32(esp + 0x54u);
    e.w32(esi + 0xcu, eax);
    edx = e.r32(eax + 0xa4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, edx);
    edi = e.r32(0xf8d394u);
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x54u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8e3a8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8e3a8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e3c6;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce77a4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8e3c3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa8e3c3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_a8e3c6:;
    edx = e.r32(edi);
    edx = e.r32(edx + 0x64u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x54u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8e3dau); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8e3dau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(esi + 0x384u, eax);
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, (u8)ebx);
    if (zf) goto L_a8e403;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8e3fcu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e3fcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8e403u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa8e403u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a8e403:;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e40au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e40au, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x54u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x2u);
    if (zf) goto L_a8e423;
    ecx = eax;
    { e.retslot(esp - 4, 0xa8e421u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e421u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    goto L_a8e425;
L_a8e423:;
    eax = 0u;
L_a8e425:;
    ecx = 0x458u;
    e.sw8(esp + 0x4cu, (u8)ebx);
    e.w32(esi + 0x504u, eax);
    { e.retslot(esp - 4, 0xa8e439u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e439u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x54u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x3u);
    if (zf) goto L_a8e471;
    { u32 V = 0xd5b5bcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e456u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa8e456u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x50u, 0x4u);
    e.sw32(esp + 0x10u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e46fu); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e46fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_a8e473;
L_a8e471:;
    eax = 0u;
L_a8e473:;
    { u8 A = e.sr8(esp + 0xcu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x20u, eax);
    e.sw32(esp + 0x4cu, ebx);
    if (zf) goto L_a8e4a5;
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0xcu, (u32)(e.sr32(esp + 0xcu) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e4a5;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8e49eu); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e49eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8e4a5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa8e4a5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a8e4a5:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xa8e4afu); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e4afu, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x54u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x6u);
    if (zf) goto L_a8e4e4;
    { u32 V = 0xd5b5a8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e4ccu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa8e4ccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0xcu, (u32)(e.sr32(esp + 0xcu) | 0x2u));
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x50u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e4e2u); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e4e2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_a8e4e6;
L_a8e4e4:;
    eax = 0u;
L_a8e4e6:;
    { u8 A = e.sr8(esp + 0xcu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x24u, eax);
    e.sw32(esp + 0x4cu, ebx);
    if (zf) goto L_a8e518;
    ecx = e.sr32(esp + 0x28u);
    e.sw32(esp + 0xcu, (u32)(e.sr32(esp + 0xcu) & 0xfffffffdu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e518;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8e511u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e511u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8e518u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa8e518u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a8e518:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xa8e522u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e522u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x54u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x9u);
    if (zf) goto L_a8e557;
    { u32 V = 0xd5b594u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e53fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa8e53fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0xcu, (u32)(e.sr32(esp + 0xcu) | 0x4u));
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x50u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e555u); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e555u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_a8e559;
L_a8e557:;
    eax = 0u;
L_a8e559:;
    { u8 A = e.sr8(esp + 0xcu), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x28u, eax);
    e.sw32(esp + 0x4cu, ebx);
    if (zf) goto L_a8e58b;
    ecx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0xcu, (u32)(e.sr32(esp + 0xcu) & 0xfffffffbu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e58b;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8e584u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e584u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8e58bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa8e58bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a8e58b:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xa8e595u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e595u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x54u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0xcu);
    if (zf) goto L_a8e5ca;
    { u32 V = 0xd5b580u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e5b2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa8e5b2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0xcu, (u32)(e.sr32(esp + 0xcu) | 0x8u));
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x50u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e5c8u); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e5c8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_a8e5cc;
L_a8e5ca:;
    eax = 0u;
L_a8e5cc:;
    { u8 A = e.sr8(esp + 0xcu), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x2cu, eax);
    e.sw32(esp + 0x4cu, ebx);
    if (zf) goto L_a8e5f9;
    ecx = e.sr32(esp + 0x38u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e5f9;
    eax = e.sr32(esp + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xa8e5f2u); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e5f2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8e5f9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa8e5f9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_a8e5f9:;
    ecx = e.r32(esi + 0x20u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e603u); CallRet r = e.call(0xb6fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e603u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetRenderModeAndMask
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e60du); CallRet r = e.call(0xb6fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e60du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetRenderModeAndMask
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e617u); CallRet r = e.call(0xb6fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e617u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetRenderModeAndMask
    ecx = e.r32(esi + 0x2cu);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e621u); CallRet r = e.call(0xb6fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e621u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetRenderModeAndMask
    ecx = e.r32(esi + 0x20u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e62bu); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e62bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e635u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e635u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e63fu); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e63fu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    ecx = e.r32(esi + 0x2cu);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e649u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e649u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    ecx = e.r32(esi + 0x20u);
    eax = (u32)(eax | 0xffffffffu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e655u); CallRet r = e.call(0xb6fe50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e655u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearColorWord
    ecx = e.r32(esi + 0x24u);
    eax = (u32)(eax | 0xffffffffu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e661u); CallRet r = e.call(0xb6fe50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e661u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearColorWord
    ecx = e.r32(esi + 0x28u);
    eax = (u32)(eax | 0xffffffffu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e66du); CallRet r = e.call(0xb6fe50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e66du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearColorWord
    ecx = e.r32(esi + 0x2cu);
    eax = (u32)(eax | 0xffffffffu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e679u); CallRet r = e.call(0xb6fe50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e679u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearColorWord
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e680u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e680u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x54u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0xfu);
    if (zf) goto L_a8e699;
    ecx = eax;
    { e.retslot(esp - 4, 0xa8e697u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e697u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    goto L_a8e69b;
L_a8e699:;
    eax = 0u;
L_a8e69b:;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x50u, (u8)ebx);
    e.w32(esi + 0x10u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e6a9u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e6a9u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x54u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x10u);
    if (zf) goto L_a8e6c2;
    ecx = eax;
    { e.retslot(esp - 4, 0xa8e6c0u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e6c0u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    goto L_a8e6c4;
L_a8e6c2:;
    eax = 0u;
L_a8e6c4:;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x50u, (u8)ebx);
    e.w32(esi + 0x14u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e6d2u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e6d2u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x54u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x11u);
    if (zf) goto L_a8e6eb;
    ecx = eax;
    { e.retslot(esp - 4, 0xa8e6e9u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e6e9u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    goto L_a8e6ed;
L_a8e6eb:;
    eax = 0u;
L_a8e6ed:;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x50u, (u8)ebx);
    e.w32(esi + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e6fbu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e6fbu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x54u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x4cu, 0x12u);
    if (zf) goto L_a8e714;
    ecx = eax;
    { e.retslot(esp - 4, 0xa8e712u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e712u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    goto L_a8e716;
L_a8e714:;
    eax = 0u;
L_a8e716:;
    ecx = e.r32(esi + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x20u);
    e.sw8(esp + 0x50u, (u8)ebx);
    e.w32(esi + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e729u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e729u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    edx = e.r32(esi + 0x14u);
    ecx = e.r32(esi + 0x24u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e735u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e735u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    eax = e.r32(esi + 0x18u);
    ecx = e.r32(esi + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e741u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e741u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = e.r32(esi + 0x1cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x2cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e74du); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e74du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e75bu); CallRet r = e.call(0xb1f750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e75bu, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMinimumDepth
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e769u); CallRet r = e.call(0xb1f750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e769u, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMinimumDepth
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e777u); CallRet r = e.call(0xb1f750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e777u, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMinimumDepth
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e785u); CallRet r = e.call(0xb1f750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e785u, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMinimumDepth
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e793u); CallRet r = e.call(0xb1f760u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e793u, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMaximumDepth
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e7a1u); CallRet r = e.call(0xb1f760u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e7a1u, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMaximumDepth
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e7afu); CallRet r = e.call(0xb1f760u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e7afu, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMaximumDepth
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e7bdu); CallRet r = e.call(0xb1f760u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e7bdu, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMaximumDepth
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x504u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e7ceu); CallRet r = e.call(0xb1f750u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e7ceu, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMinimumDepth
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x504u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e7dfu); CallRet r = e.call(0xb1f760u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e7dfu, 1); edx = r.edx; esp += 4; }   // BSP_Viewport_SetMaximumDepth
    edx = e.r32(esi + 0x388u);
    eax = e.r32(esi + 0x38cu);
    ecx = esp + 0x3cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x504u);
    e.sw32(esp + 0x40u, edx);
    e.sw32(esp + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e803u); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e803u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x0.u[0]);
    e.w32(esi + 0x3cu, x1.u[0]);
    e.w32(esi + 0x40u, x0.u[0]);
    ecx = e.sr32(esp + 0x44u);
    e.w32(esi + 0x390u, x0.u[0]);
    e.w32(esi + 0x394u, x0.u[0]);
    e.w32(esi + 0x398u, x0.u[0]);
    e.w32(esi + 0x39cu, x0.u[0]);
    x0 = X{{e.r32(0xce77fcu), 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x8u, x0.u[0]);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x44u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xa8e860 BSP_DirectionalShadowOwner_RenderGroundOrthoView: 120 lenh exe, ret 0xc
template <int PC, class E> CallRet l_a8e860(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb64fbu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.r32(0xf8bbf0u);
    esp = (u32)(esp - 0x90u);
    { u8 A = e.r8(eax + 0xcu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_a8e9fe;
    { u8 A = e.r8(eax + 0xdu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e9fe;
    ebp = e.r32(esi + 0x30u);
    edi = e.sr32(esp + 0xacu);
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e8d3;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x30u, edi);
    if (zf) goto L_a8e8b8;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e8b8u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e8b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_a8e8b8:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e8d3;
    ecx = ebp + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e8c6u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e8c6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8e8d3;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xa8e8d3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e8d3u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8e8d3:;
    ecx = e.r32(esi + 0x504u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8e8e6u); CallRet r = e.call(0xa8aaa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8e8e6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_ShadowOwner_BuildViewportMatrix
    eax = e.r32(esi + 0x504u);
    ecx = e.r32(esi + 0x20u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e8f5u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e8f5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = e.sr32(esp + 0xb4u);
    edx = e.sr32(esp + 0xb0u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xa8e90du); CallRet r = e.call(0xa8aeb0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xa8e90du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_DirectionalShadow_FitSingleView_Provisional
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x44u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8e91fu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8e91fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x144u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e92bu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e92bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    s0 = ld(e.rf(esi + 0x4acu));
    e.wf(esi + 0x14cu, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x4b0u));
    e.wf(esi + 0x15cu, st32(s0));
    s0 = ld(e.rf(esi + 0x4b4u));
    e.wf(esi + 0x16cu, st32(s0));
    s0 = ld(e.rf(esi + 0x4b8u));
    e.wf(esi + 0x17cu, st32(s0));
    ecx = e.r32(0xf8c210u);
    s0 = 1.0;
    e.swf(esp, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa8e96du); CallRet r = e.call(0xad7a30u, ecx, A, 2, RET_EAX, edx); e.popchk(0xa8e96du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FoliageSystem_RenderForCamera_Provisional
    esp = (u32)(esp - 0x8u);
    ecx = esp;
    e.sw32(esp + 0x20u, esp);
    { u32 V = 0xd5b5d0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e980u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xa8e980u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0xacu, 0x0u);
    { e.retslot(esp - 4, 0xa8e990u); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e990u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    edx = e.r32(esi + 0x500u);
    ecx = e.r32(esi + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0xb8u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xa8e9b1u); CallRet r = e.call(0xb1f4d0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xa8e9b1u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RenderCommandQueue_SubmitScene
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, 0x0u);
    e.sw32(esp + 0x14u, 0x62u);
    e.sw32(esp + 0x18u, 0x1eu);
    { e.retslot(esp - 4, 0xa8e9d3u); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e9d3u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e9dau); CallRet r = e.call(0xb1cb50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e9dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderCommandQueue_SetLastCommandMetadata
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_a8e9fe;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa8e9ebu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xa8e9ebu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_a8e9f7;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xa8e9f7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa8e9f7u, 0); eax = r.eax; edx = r.edx; }   // 
L_a8e9f7:;
    e.w32(esi + 0x30u, 0x0u);
L_a8e9fe:;
    ecx = e.sr32(esp + 0x9cu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x9cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xa98400 BSP_JoystickInputDevice_ResetFeedback: 22 lenh exe, ret 0x0
template <int PC, class E> CallRet l_a98400(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x220u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x58u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa98413u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xa98413u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(esi + 0x220u);
    ecx = e.r32(eax);
    edx = e.r32(ecx + 0x58u);
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa98423u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xa98423u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = e.r32(esi + 0x220u);
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x58u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xa98433u); CallRet r = e.call(ecx, ecx, A, 2, RET_EAX, edx); e.popchk(0xa98433u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xad97d0 BSP_FoliageTypeRecordVector_Destroy: 29 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ad97d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb9808u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x4u, esi);
    ecx = esi + 0x8u;
    e.sw32(esp + 0x10u, 0x0u);
    { e.retslot(esp - 4, 0xad97fdu); CallRet r = e.call(0xad9520u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad97fdu, 0); eax = r.eax; edx = r.edx; }   // BSP_FoliageTypeRecordVector_DestroyElements
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, 0xffffffffu);
    if (zf) goto L_ad9821;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xad981au); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xad981au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xad9821u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xad9821u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ad9821:;
    ecx = e.sr32(esp + 0x8u);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xadf960 BSP_TerrainTile_CreateFloatBlock: 47 lenh exe, ret 0x4
template <int PC, class E> CallRet l_adf960(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb9cbbu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x38u; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadf981u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xadf981u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x8u, eax);
    esi = 0u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, esi);
    if (zf) goto L_adf99f;
    { u32 V = 0x21u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x21u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xadf99du); CallRet r = e.call(0xaedac0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xadf99du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_TerrainFloatBlock_Construct
    esi = eax;
L_adf99f:;
    ecx = e.sr32(esp + 0x1cu);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x18u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadf9b5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xadf9b5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadf9bdu); CallRet r = e.call(0xadf8b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xadf9bdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TerrainTile_SetBlock
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xadf9c7u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xadf9c7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_adf9d3;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xadf9d3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xadf9d3u, 0); eax = r.eax; edx = r.edx; }   // 
L_adf9d3:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

}  // namespace rr
