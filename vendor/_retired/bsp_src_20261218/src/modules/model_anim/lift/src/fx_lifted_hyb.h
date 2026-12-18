#pragma once
// SINH TU DONG boi tools\fxlift.py --hyb, tu bsp_hybrid.exe (theo code cave) - khong sua tay
#include "fx_lift.h"
namespace mal {

// 0x7c6820 BSP_Plane_DriveActuatorChannels: 275 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_7c6820(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.srf(esp + 0x4u));
    esp = (u32)(esp - 0x4cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ebp = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c6833u); CallRet r = e.call(0x956600u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c6833u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_UnitInstance_UpdateTimers
    ecx = e.r32(ebp + 0xe80u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7c684a;
    s0 = ld(e.srf(esp + 0x54u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c684au); CallRet r = e.call(0x7e27b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c684au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_UpdateDamageEffects
L_7c684a:;
    { u8 A = e.r8(ebp + 0xc0cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6878;
    eax = e.r32(ebp + 0x72cu);
    edx = e.r32(eax + 0x38u);
    ecx = ebp + 0x72cu;
    { e.retslot(esp - 4, 0x7c6864u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c6864u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6871;
    { u32 A = e.r32(ebp + 0x900u), B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6878;
L_7c6871:;
    e.w8(ebp + 0xc0cu, 0x1u);
L_7c6878:;
    { u8 A = e.r8(ebp + 0xa9du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_7c68dc;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x7c6888u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c6888u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(ebp + 0x9ecu));
    e.swf(esp + 0xcu, st32(s0));
    esi = eax + 0x84u;
    s0 = ld(e.rf(ebp + 0x9e4u));
    ecx = 0xdu;
    edi = esp + 0x24u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x38u)));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(ebp + 0xa18u, st32(s1));
    s1 = ld(e.rf(ebp + 0x9e8u));
    s1 = -s1;
    edi = e.sr32(esp); esp += 4;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x2cu)));
    s2 = ld(e.srf(esp + 0x38u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.wf(ebp + 0xa24u, st32(s0));
L_7c68dc:;
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x58u));
    s1 = s0;
    e.w32(ebp + 0xa24u, x0.u[0]);
    e.w32(ebp + 0xa18u, x0.u[0]);
    s1 = xdiv<PC>(s1, ld(e.rf(ebp + 0xa20u)));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x8u, st32(s1));
    s1 = 1.0;
    s2 = ld(e.srf(esp + 0x8u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7c6919;
    e.sw32(esp + 0x8u, x0.u[0]);
    goto L_7c6925;
L_7c6919:;
    x1 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x1.u[0]);
L_7c6925:;
    s2 = ld(e.rf(ebp + 0xa1cu));
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.rf(ebp + 0xa18u));
    s3 = ld(e.srf(esp + 0xcu));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    s4 = ld(e.srf(esp + 0x8u));
    s2 = xmul<PC>(s2, s4);
    s2 = xadd<PC>(s2, s3);
    e.wf(ebp + 0xa1cu, st32(s2));
    s2 = ld(e.rf(ebp + 0xa2cu));
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7c6969;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
L_7c6969:;
    s0 = ld(e.rf(ebp + 0xa28u));
    e.sw32(esp + 0x8u, x0.u[0]);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebp + 0xa24u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x8u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.wf(ebp + 0xa28u, st32(s0));
    eax = e.r32(ebp + 0x360u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7c69a7;
    eax = e.r32(eax + 0x160u);
    goto L_7c69a9;
L_7c69a7:;
    eax = 0u;
L_7c69a9:;
    esi = e.r32(eax + 0xcu);
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19fcu);
    { e.retslot(esp - 4, 0x7c69bcu); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c69bcu, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x48u);
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0x7c69cbu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c69cbu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7c69d2u); CallRet r = e.call(0x7c1180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7c69d2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Sphere_TransformAffine
    { e.retslot(esp - 4, 0x7c69d7u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c69d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    esi = e.sr32(esp); esp += 4;
    if ((cf||zf)) goto L_7c69f3;
    e.sw32(esp + 0x4u, x0.u[0]);
    goto L_7c69f9;
L_7c69f3:;
    e.sw32(esp + 0x4u, x1.u[0]);
L_7c69f9:;
    s0 = ld(e.rf(eax + 0xcu));
    edx = e.r32(0xe188a8u);
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x4u)));
    eax = e.r32(edx + 0x19fcu);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x4cu));
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x8u, ecx);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7c6a5b;
    x0 = X{{0u, 0u, 0u, 0u}};
L_7c6a3c:;
    e.sw32(esp + 0x4u, x0.u[0]);
L_7c6a42:;
    { e.retslot(esp - 4, 0x7c6a47u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c6a47u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.srf(esp + 0x4u));
    s1 = ld(e.rf(eax + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7c6a76;
    eax = 0x1u;
    goto L_7c6a78;
L_7c6a5b:;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_7c6a3c; }
    e.sw32(esp + 0x4u, x1.u[0]);
    e.tick(); goto L_7c6a42;
L_7c6a76:;
    eax = 0u;
L_7c6a78:;
    ecx = e.r32(ebp + 0xdecu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w8(ebp + 0xc48u, (u8)eax);
    if (zf) goto L_7c6a8d;
    { e.retslot(esp - 4, 0x7c6a8du); CallRet r = e.call(0x7de9a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c6a8du, 0); eax = r.eax; edx = r.edx; }   // BSP_ActuatorBlock_PushPartAnimFrame
L_7c6a8d:;
    { u8 A = e.r8(ebp + 0x520u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6c23;
    { u8 A = e.r8(ebp + 0xdf0u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_7c6aba;
    { u8 A = e.r8(ebp + 0xc25u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6aba;
    { u32 A = e.r32(ebp + 0xc20u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6aba;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
    goto L_7c6ac8;
L_7c6aba:;
    ecx = (u32)e.r16(0xf876b8u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(ebp + ecx * 8 + 0x9c3u));
L_7c6ac8:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2fu; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7c6ad3u); CallRet r = e.callx(0x1251940u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x7c6ad3u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7c6b16;
    ecx = e.r32(ebp + 0xdecu);
    { u8 A = e.r8(ecx + 0x61u), B = (u8)(0x1u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6af5;
    x0 = X{{e.r32(ecx + 0x64u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_7c6b0a;
L_7c6af5:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(ecx + 0x64u, x0.u[0]);
    e.w8(ecx + 0x61u, 0x1u);
    e.w8(ecx + 0x68u, 0x1u);
L_7c6b0a:;
    { u8 A = e.r8(ecx + 0x68u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c6b32;
    e.w8(ecx + 0x11u, 0x1u);
    goto L_7c6b32;
L_7c6b16:;
    eax = e.r32(ebp + 0xdecu);
    { u8 A = e.r8(eax + 0x61u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c6b28;
    e.w8(eax + 0x61u, (u8)ebx);
    e.w8(eax + 0x68u, 0x1u);
L_7c6b28:;
    { u8 A = e.r8(eax + 0x68u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c6b32;
    e.w8(eax + 0x11u, 0x1u);
L_7c6b32:;
    edx = e.r32(ebp + 0x72cu);
    eax = e.r32(edx + 0x38u);
    ecx = ebp + 0x72cu;
    { e.retslot(esp - 4, 0x7c6b43u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c6b43u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (!zf) goto L_7c6bb2;
    { u32 A = e.r32(ebp + 0x900u), B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6b6c;
    ecx = e.r32(ebp + 0x538u);
    x0 = X{{e.r32(ecx + 0x198u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c6bb2;
L_7c6b6c:;
    ecx = e.r32(ebp + 0xdecu);
    e.w8(ebp + 0xc1cu, 0x1u);
    { u8 A = e.r8(ecx + 0x29u), B = (u8)(0x1u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6b91;
    x0 = X{{e.r32(ecx + 0x2cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_7c6ba6;
L_7c6b91:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(ecx + 0x2cu, x0.u[0]);
    e.w8(ecx + 0x29u, 0x1u);
    e.w8(ecx + 0x30u, 0x1u);
L_7c6ba6:;
    { u8 A = e.r8(ecx + 0x30u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c6bd4;
    e.w8(ecx + 0x11u, 0x1u);
    goto L_7c6bd4;
L_7c6bb2:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(ebp + 0xc1cu));
    eax = e.r32(ebp + 0xdecu);
    { u8 A = e.r8(eax + 0x29u), B = (u8)((u8)ecx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c6bca;
    e.w8(eax + 0x29u, (u8)ecx);
    e.w8(eax + 0x30u, 0x1u);
L_7c6bca:;
    { u8 A = e.r8(eax + 0x30u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c6bd4;
    e.w8(eax + 0x11u, 0x1u);
L_7c6bd4:;
    s0 = ld(e.srf(esp + 0x54u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c6be3u); CallRet r = e.call(0x7c4dd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c6be3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_UpdateEngineEffects
    { u8 A = e.r8(ebp + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6bf3;
    ecx = ebp;
    { e.retslot(esp - 4, 0x7c6bf3u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c6bf3u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7c6bf3:;
    s0 = ld(e.rf(ebp + 0x100u));
    s1 = e.r64f(0xce7630u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7c6c13;
    ecx = ebp;
    { e.retslot(esp - 4, 0x7c6c0cu); CallRet r = e.call(0x7c3700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c6c0cu, 0); eax = r.eax; edx = r.edx; }   // BSP_Plane_UpdateBowWaveEffect
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7c6c13:;
    { u8 A = e.r8(ebp + 0xc34u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c6c23;
    e.w8(ebp + 0xc34u, 0x1u);
L_7c6c23:;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

}  // namespace mal
