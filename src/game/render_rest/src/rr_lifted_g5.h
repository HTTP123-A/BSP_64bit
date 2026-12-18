#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "rr_lift.h"
namespace rr {

// 0xb9d7b0 BSP_OceanWaveField_RefreshGridTiles: 246 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b9d7b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{}, x5{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x48u);
    eax = e.r32(ecx + 0x2b0u);
    edx = e.r32(eax + 0x4u);
    x4 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, eax);
    eax = e.r32(eax);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, eax);
    eax = 0u;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, ecx);
    e.sw32(esp + 0x1cu, edx);
    e.sw32(esp + 0x18u, eax);
    if ((cf||zf)) goto L_b9da0d;
    x3 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    goto L_b9d7f0;
L_b9d7f0:;
    ebx = 0u;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b9d9fe;
    eax = (u32)(eax & 0x3fu);
    { u32 A = eax; u32 R = A << 6; eax = R; }
    e.sw32(esp + 0x38u, eax);
    goto L_b9d814;
L_b9d810:;
    eax = e.sr32(esp + 0x38u);
L_b9d814:;
    esi = e.r32(ecx + 0xbcu);
    ecx = ebx;
    ecx = (u32)(ecx & 0x3fu);
    edi = ecx + eax;
    ecx = e.r32(esi + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b9d835;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b9d845;
L_b9d835:;
    { e.retslot(esp - 4, 0xb9d83au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb9d83au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x4 = X{{0u, 0u, 0u, 0u}};
    x3 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
L_b9d845:;
    edx = e.r32(esi + 0x30u);
    ecx = e.r32(esi + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x5 = X{{e.r32(edx + edi * 8), 0u, 0u, 0u}};
    ebp = edx + edi * 8;
    e.sw32(esp + 0x40u, x5.u[0]);
    if (zf) goto L_b9d869;
    eax = e.r32(esi + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b9d87f;
L_b9d869:;
    { e.retslot(esp - 4, 0xb9d86eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb9d86eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x5 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    x4 = X{{0u, 0u, 0u, 0u}};
    x3 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
L_b9d87f:;
    eax = e.r32(esi + 0x20u);
    x2 = X{{e.r32(ebp + 0x4u), 0u, 0u, 0u}};
    x0 = x3;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax + edi * 8)));
    { float A = fbits(x0.u[0]), B = fbits(x4.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b9d89c;
    e.sw32(esp + 0x20u, x0.u[0]);
    goto L_b9d8a9;
L_b9d89c:;
    x1 = x3;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x20u, x1.u[0]);
L_b9d8a9:;
    ecx = e.sr32(esp + 0x14u);
    s0 = ld(e.rf(ecx + 0xb8u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ecx + 0x104u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x24u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b9d8db;
    x1 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    goto L_b9d8e1;
L_b9d8db:;
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_b9d8e1:;
    { float A = fbits(x5.u[0]), B = fbits(x4.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.w32(ecx + 0x104u, x1.u[0]);
    if ((cf||zf)) goto L_b9d8f3;
    x1 = x5;
    goto L_b9d8fa;
L_b9d8f3:;
    x1 = x3;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x5.u[0]));
L_b9d8fa:;
    s0 = ld(e.rf(ecx + 0x108u));
    e.sw32(esp + 0x2cu, x1.u[0]);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x2cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_b9d91e;
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_b9d91e:;
    { float A = fbits(x0.u[0]), B = fbits(x4.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.w32(ecx + 0x108u, x1.u[0]);
    if ((cf||zf)) goto L_b9d930;
    x1 = x0;
    goto L_b9d937;
L_b9d930:;
    x1 = x3;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
L_b9d937:;
    s0 = ld(e.rf(ecx + 0x10cu));
    e.sw32(esp + 0x30u, x1.u[0]);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x30u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_b9d95b;
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_b9d95b:;
    { float A = fbits(x2.u[0]), B = fbits(x4.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.w32(ecx + 0x10cu, x1.u[0]);
    if ((cf||zf)) goto L_b9d96d;
    x1 = x2;
    goto L_b9d974;
L_b9d96d:;
    x1 = x3;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x2.u[0]));
L_b9d974:;
    s0 = ld(e.rf(ecx + 0x110u));
    e.sw32(esp + 0x34u, x1.u[0]);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_b9d998;
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
L_b9d998:;
    e.w32(ecx + 0x110u, x1.u[0]);
    ecx = e.sr32(esp + 0x3cu);
    eax = e.r32(ecx);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + ebx);
    edx = eax + eax * 2;
    eax = e.r32(ecx + 0x8u);
    ecx = e.sr32(esp + 0x14u);
    eax = eax + edx * 8;
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.w32(eax, x5.u[0]);
    e.w32(eax + 0x8u, x2.u[0]);
    e.w32(eax + 0xcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(eax + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.w32(eax + 0x14u, x0.u[0]);
    if (cf) { e.tick(); goto L_b9d810; }
    eax = e.sr32(esp + 0x18u);
    edx = e.sr32(esp + 0x1cu);
L_b9d9fe:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if (cf) { e.tick(); goto L_b9d7f0; }
L_b9da0d:;
    x0 = X{{e.r32(0xce54a0u), 0u, 0u, 0u}};
    esi = e.r32(ecx + 0x2b4u);
    e.sw32(esp + 0x44u, x0.u[0]);
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.r32(0xce3860u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 A = esi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; esi = R; (void)R; }
    edx = 0x0u;
    e.sw32(esp + 0x40u, x4.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x38u, esi);
    e.sw32(esp + 0x34u, edx);
    if (zf) goto L_b9db35;
    edi = 0u;
    e.sw32(esp + 0x30u, edi);
    ecx = ecx;
L_b9da70:;
    eax = e.r32(ecx + 0x2b0u);
    ebx = e.r32(edi + eax + 0xcu);
    x0 = X{{e.sr32(esp + edx * 4 + 0x40u), 0u, 0u, 0u}};
    edi = (u32)(edi + eax);
    eax = e.r32(edi + 0x10u);
    e.sw32(esp + 0x10u, ebx);
    ebx = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x3cu, x0.u[0]);
    if ((cf||zf)) goto L_b9db1b;
    ebp = ebx + 0x1u;
L_b9daa0:;
    esi = 0u;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b9db05;
    goto L_b9dab0;
L_b9dab0:;
    eax = e.r32(edi);
    s0 = ld(e.srf(esp + 0x3cu));
    ecx = e.r32(edi + 0x8u);
    edx = ebp;
    edx = edx * eax;
    eax = eax * ebx;
    eax = (u32)(eax + esi);
    eax = eax + eax * 2;
    edx = edx + esi * 2;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 A = eax; u32 R = A << 4; eax = R; }
    eax = (u32)(eax + ecx);
    edx = edx + edx * 2;
    e.swf(esp, st32(s0));
    edx = ecx + edx * 8;
    ecx = edx + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x14u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = eax + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0xcu);
    eax = eax * ebx;
    eax = (u32)(eax + esi);
    eax = eax + eax * 2;
    ecx = ecx + eax * 8;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb9daf8u); CallRet r = e.call(0xb9a990u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb9daf8u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_OceanGrid_AverageQuad
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b9dab0; }
    eax = e.sr32(esp + 0x1cu);
L_b9db05:;
    ebx = (u32)(ebx + 0x1u);
    ebp = (u32)(ebp + 0x2u);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b9daa0; }
    ecx = e.sr32(esp + 0x14u);
    esi = e.sr32(esp + 0x38u);
    edx = e.sr32(esp + 0x34u);
L_b9db1b:;
    edi = e.sr32(esp + 0x30u);
    edx = (u32)(edx + 0x1u);
    edi = (u32)(edi + 0xcu);
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, edx);
    e.sw32(esp + 0x30u, edi);
    if (cf) { e.tick(); goto L_b9da70; }
L_b9db35:;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x48u);
    { e.ret_esp(esp + 4u); return e.call(eax, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0xb8ef10 BSP_Group_Render: 110 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b8ef10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x20u);
    eax = e.r32(ebx + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ebx + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    x0 = X{{e.r32(edi + 0xacu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0xcu, eax);
    if ((cf||zf)) goto L_b8f062;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x38u);
    ecx = ebp;
    ecx = (u32)(ecx & 0x555u);
    { u32 A = ecx, B = (u32)(0x555u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = ebp;
    if (zf) goto L_b8ef70;
    { u8 A = e.r8(edi + 0x138u), B = (u8)(0x3u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b8ef70;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x48u);
    ecx = edi;
    { e.retslot(esp - 4, 0xb8ef68u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8ef68u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8ef70u); CallRet r = e.call(0xb71530u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8ef70u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeCamera_ClassifySphere
L_b8ef70:;
    { u32 A = eax, B = (u32)(0xaaau); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b8f061;
    ecx = e.sr32(esp + 0x10u);
    { e.retslot(esp - 4, 0xb8ef84u); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8ef84u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    edx = e.r32(edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x48u);
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { e.retslot(esp - 4, 0xb8ef93u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8ef93u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb8ef9au); CallRet r = e.call(0x7c1180u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb8ef9au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Sphere_TransformAffine
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b8efb5;
    e.sw32(esp + 0x2cu, x0.u[0]);
    goto L_b8efbb;
L_b8efb5:;
    e.sw32(esp + 0x2cu, x1.u[0]);
L_b8efbb:;
    s0 = ld(e.srf(esp + 0x24u));
    edx = e.sr32(esp + 0x10u);
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(edx + 0x4cu));
    ecx = e.sr32(esp + 0x2cu);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x2cu, ecx);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b8f06b;
    x0 = X{{0u, 0u, 0u, 0u}};
L_b8eff7:;
    e.sw32(esp + 0x2cu, x0.u[0]);
L_b8effd:;
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.rf(edi + 0x184u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b8f061;
    esi = e.r32(edi + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b8f061;
    goto L_b8f020;
L_b8f020:;
    eax = e.r32(esi + 0x48u);
    ecx = e.sr32(esp + 0x14u);
    { u32 A = e.r32(ecx + 0x19cu), B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b8f05a;
    s0 = ld(e.rf(edi + 0xacu));
    edx = e.r32(esi);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    eax = e.r32(edx + 0x20u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x44u, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x44u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb8f05au); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xb8f05au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
L_b8f05a:;
    esi = e.r32(esi + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b8f020; }
L_b8f061:;
    ebp = e.sr32(esp); esp += 4;
L_b8f062:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_b8f06b:;
    x0 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_b8eff7; }
    e.sw32(esp + 0x2cu, x1.u[0]);
    e.tick(); goto L_b8effd;
}

// 0xb9a990 BSP_OceanGrid_AverageQuad: 127 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b9a990(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x24u);
    eax = e.sr32(esp + 0x28u);
    s0 = ld(e.rf(eax));
    edx = e.sr32(esp + 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = e.sr32(esp + 0x34u);
    s0 = xadd<PC>(s0, ld(e.rf(ecx)));
    esi = e.sr32(esp + 0x3cu);
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3d34u), 0u, 0u, 0u}};
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x20u, x0.u[0]);
    s0 = ld(e.rf(eax + 0x4u));
    e.sw32(esp + 0x24u, x1.u[0]);
    s0 = xadd<PC>(s0, ld(e.rf(ecx + 0x4u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xadd<PC>(s0, ld(e.rf(ecx + 0x8u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edx));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = e.r64f(0xd7a348u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(edi, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(edi + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(edi + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0xcu));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0xcu)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x10u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ecx + 0x14u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x14u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(edx + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(edx + 0x10u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edx + 0x14u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x10u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x14u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    eax = esp + 0x40u;
    e.swf(esp + 0x1cu, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb9aacfu); CallRet r = e.call(0x5803e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb9aacfu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Float3_LerpRounded
    esi = eax;
    ecx = esi;
    { e.retslot(esp - 4, 0xb9aad8u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb9aad8u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    e.swf(esp + 0x30u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x30u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_b9aaf2;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x30u, st32(s0));
    goto L_b9aafd;
L_b9aaf2:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
L_b9aafd:;
    s0 = ld(e.rf(esi));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.rf(esi + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(edi + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(edi + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(edi + 0x14u, st32(s0));
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xb960c0 BSP_OceanSpectrum_SampleGrid: 176 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_b960c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    s0 = ld(e.srf(esp + 0x1cu));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s1 = e.r64f(0xd099a0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, s1);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    esp = (u32)(esp - 0x8u);
    esi = ecx;
    e.swf(esp + 0x30u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.sw64f(esp, s0);
    s0 = std::floor(e.sr64f(esp));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.sw64f(esp, s0);
    s0 = std::floor(e.sr64f(esp));
    e.swf(esp + 0x1cu, st32(s0));
    esp = (u32)(esp + 0x8u);
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.sw32(esp + 0x10u, (u32)fist32rc(s0, cw));
    eax = e.sr32(esp + 0x10u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = 0x3fu;
    if ((sf==of)) goto L_b9614d;
    e.sw32(esp + 0x28u, ebx);
    goto L_b96159;
L_b9614d:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x28u, edi);
    if ((!zf&&sf==of)) goto L_b96159;
    e.sw32(esp + 0x28u, eax);
L_b96159:;
    s0 = ld(e.srf(esp + 0x14u));
    e.sw32(esp + 0xcu, (u32)fist32rc(s0, cw));
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b9616d;
    eax = 0u;
    goto L_b96173;
L_b9616d:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b96173;
    eax = edi;
L_b96173:;
    edx = e.sr32(esp + 0x28u);
    ecx = edx + 0x1u;
    { u32 A = ecx, B = (u32)(0x8000003fu); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (!sf) goto L_b9618f;
    { u32 A = ecx, B = 1; u32 R = (u32)(A - B); ecx = R; (void)B; }
    ecx = (u32)(ecx | 0xffffffc0u);
    { u32 A = ecx, B = 1; u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)B; }
    if (!sf) goto L_b9618f;
    e.sw32(esp + 0x2cu, ebx);
    goto L_b9619b;
L_b9618f:;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    if ((!zf&&sf==of)) goto L_b9619b;
    e.sw32(esp + 0x2cu, ecx);
L_b9619b:;
    ecx = eax + 0x1u;
    { u32 A = ecx, B = (u32)(0x8000003fu); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (!sf) goto L_b961b1;
    { u32 A = ecx, B = 1; u32 R = (u32)(A - B); ecx = R; (void)B; }
    ecx = (u32)(ecx | 0xffffffc0u);
    { u32 A = ecx, B = 1; u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)B; }
    if (!sf) goto L_b961b1;
    edi = 0u;
    goto L_b961b7;
L_b961b1:;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b961b7;
    edi = ecx;
L_b961b7:;
    ecx = e.r32(esi + 0x20u);
    { u32 A = eax; u32 R = A << 6; eax = R; }
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = eax;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ebx + edx;
    if (zf) goto L_b961d3;
    eax = e.r32(esi + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b961d8;
L_b961d3:;
    { e.retslot(esp - 4, 0xb961d8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb961d8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b961d8:;
    ecx = e.sr32(esp + 0x30u);
    eax = e.r32(esi + 0x20u);
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    ebx = (u32)(ebx + ecx);
    ecx = eax;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(eax + ebp * 8)));
    e.sw32(esp + 0x1cu, x1.u[0]);
    ebp = e.sr32(esp); esp += 4;
    if (zf) goto L_b9620a;
    eax = e.r32(esi + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b96217;
L_b9620a:;
    { e.retslot(esp - 4, 0xb9620fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb9620fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
L_b96217:;
    edx = e.r32(esi + 0x20u);
    eax = e.sr32(esp + 0x28u);
    { u32 A = edi; u32 R = A << 6; edi = R; }
    ecx = edx;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(edx + ebx * 8)));
    e.sw32(esp + 0x14u, x1.u[0]);
    ebx = edi + eax;
    if (zf) goto L_b96244;
    eax = e.r32(esi + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b96251;
L_b96244:;
    { e.retslot(esp - 4, 0xb96249u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb96249u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
L_b96251:;
    ecx = e.r32(esi + 0x20u);
    edx = e.sr32(esp + 0x2cu);
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(ecx + ebx * 8)));
    edi = (u32)(edi + edx);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x28u, x0.u[0]);
    if (zf) goto L_b96275;
    eax = e.r32(esi + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b9627a;
L_b96275:;
    { e.retslot(esp - 4, 0xb9627au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb9627au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b9627a:;
    s0 = ld(e.srf(esp + 0x14u));
    eax = e.r32(esi + 0x20u);
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.rf(eax + edi * 8));
    edi = e.sr32(esp); esp += 4;
    s1 = -s1;
    esi = e.sr32(esp); esp += 4;
    s2 = ld(e.srf(esp + 0x20u));
    ebx = e.sr32(esp); esp += 4;
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0xb73260 BSP_Geometry_GetVertexStream: 3 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b73260(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    eax = e.r32(ecx + eax * 4 + 0x64u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xba5030 BSP_OceanWaveField_UploadHeightTexture: 115 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ba5030(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc3808u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x58u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    ecx = e.r32(ebx + 0x274u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x40u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, ebx);
    { e.retslot(esp - 4, 0xba505eu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba505eu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(ebx + 0x274u);
    e.sw32(esp + 0xcu, eax);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x3cu);
    { e.retslot(esp - 4, 0xba506fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba506fu, 0); eax = r.eax; edx = r.edx; }   // 
    edi = 0u;
    e.sw32(esp + 0x10u, eax);
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    ecx = e.r32(ebx + 0x274u);
    ebp = 0u;
    e.sw32(esp + 0x6cu, edi);
    e.sw32(esp + 0x1cu, ebp);
    { e.retslot(esp - 4, 0xba5092u); CallRet r = e.call(0xb33e50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba5092u, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB3_read_dword_14_00b33e50
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_ba51a5;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, edi);
    goto L_ba50a3;
L_ba50a1:;
    edi = 0u;
L_ba50a3:;
    ecx = e.r32(ebx + 0x274u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x34u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xba50b8u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xba50b8u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.sr32(esp + 0x30u);
    edx = e.r32(ebx + 0x2b0u);
    eax = e.sr32(esp + 0x18u);
    esi = e.r32(edx + eax + 0x8u);
    e.sw32(esp + 0x24u, ecx);
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    e.sw32(esp + 0x60u, edi);
    if ((cf||zf)) goto L_ba516f;
    e.sw32(esp + 0x1cu, ecx);
L_ba50e2:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_ba5154;
    ebx = e.sr32(esp + 0x60u);
    ebx = ebx * ecx;
    ebp = eax;
L_ba50f3:;
    eax = e.sr32(esp + 0x24u);
    x0 = X{{e.r32(esi), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0x8u), 0u, 0u, 0u}};
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = ebx + edi;
    ecx = eax + edx * 8;
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x4u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x1.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba5130u); CallRet r = e.call(0xc2dfceu, ecx, A, 3, RET_EAX, edx); e.popchk(0xba5130u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.sr32(esp + 0x10u);
    edi = (u32)(edi + 0x1u);
    eax = (u32)(eax + 0xffffffffu);
    edi = (u32)(edi & eax);
    esi = (u32)(esi + 0x18u);
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    if (!zf) { e.tick(); goto L_ba50f3; }
    ebx = e.sr32(esp + 0x28u);
    ebp = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x10u);
    eax = e.sr32(esp + 0x14u);
L_ba5154:;
    edx = e.sr32(esp + 0x60u);
    edx = (u32)(edx + 0x1u);
    eax = (u32)(eax + 0xffffffffu);
    edx = (u32)(edx & eax);
    { u32 A = e.sr32(esp + 0x1cu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x1cu, R); (void)R; }
    e.sw32(esp + 0x60u, edx);
    if (!zf) { e.tick(); goto L_ba50e2; }
L_ba516f:;
    ecx = e.r32(ebx + 0x274u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x38u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba517du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba517du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(ebx + 0x274u);
    { u32 A = e.sr32(esp + 0x10u); u32 R = A >> 1; e.sw32(esp + 0x10u, R); }
    { u32 A = e.sr32(esp + 0x14u); u32 R = A >> 1; e.sw32(esp + 0x14u, R); }
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0xcu));
    ebp = (u32)(ebp + 0x1u);
    e.sw32(esp + 0x20u, ebp);
    { e.retslot(esp - 4, 0xba519cu); CallRet r = e.call(0xb33e50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba519cu, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB3_read_dword_14_00b33e50
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba50a1; }
    esi = e.sr32(esp); esp += 4;
L_ba51a5:;
    ecx = e.sr32(esp + 0x64u);
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb85d30 BSP_DrawSectionPool_AllocateSlot: 108 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b85d30(E& e, u32 ecx, u32 edx, u32 esp) {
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85d40u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85d40u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
    { u32 A = e.r32(esi + 0x34u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b85de2;
    eax = e.r32(esi + 0x2cu);
    { u32 V = 0x1984u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85d60u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb85d60u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b85d76;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85d72u); CallRet r = e.call(0xb85650u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb85d72u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSectionPoolSlab_Construct
    ebp = eax;
    goto L_b85d78;
L_b85d76:;
    ebp = 0u;
L_b85d78:;
    eax = e.r32(esi + 0x30u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b85dcc;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85d94u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb85d94u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b85db9;
    ecx = edi;
L_b85da2:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b85dae;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_b85dae:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b85da2; }
L_b85db9:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b85dc9;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85dc6u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb85dc6u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_b85dc9:;
    e.w32(esi + 0x28u, edi);
L_b85dcc:;
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x28u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b85ddb;
    e.w32(eax, ebp);
L_b85ddb:;
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
L_b85de2:;
    ecx = e.r32(esi + 0x28u);
    eax = e.r32(esi + 0x34u);
    eax = e.r32(ecx + eax * 4);
    e.w16(eax + 0x1980u, (u16)(e.r16(eax + 0x1980u) + 0xffffu));
    ecx = (u32)e.r16(eax + 0x1980u);
    edi = (u32)(u16)ecx;
    edi = (u32)e.r16(eax + edi * 2 + 0x1900u);
    edi = edi * 0x64u;
    edi = (u32)(edi + eax);
    { u16 A = (u16)ecx, B = (u16)((u16)ecx); u16 R = (u16)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b85e4f;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(esi + 0x34u, edx);
    if (!cf) goto L_b85e4f;
    ecx = e.r32(esi + 0x28u);
    ecx = ecx + eax * 4;
L_b85e24:;
    ebp = e.r32(ecx);
    { u16 A = e.r16(ebp + 0x1980u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b85e4c;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b85e24; }
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85e45u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85e45u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b85e4c:;
    e.w32(esi + 0x34u, eax);
L_b85e4f:;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85e59u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85e59u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb86390 BSP_DrawSection_ClearResources: 57 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b86390(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ebx + 0x20u);
    ebp = 0u;
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b863b7;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb863a8u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb863a8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b863b4;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb863b4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb863b4u, 0); eax = r.eax; edx = r.edx; }   // 
L_b863b4:;
    e.w32(ebx + 0x20u, ebp);
L_b863b7:;
    { u32 A = e.r32(ebx + 0x4cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b863ee;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ebx + 0x3cu;
L_b863c0:;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b863e2;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb863d0u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb863d0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b863dc;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb863dcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb863dcu, 0); eax = r.eax; edx = r.edx; }   // 
L_b863dc:;
    e.w32(edi, 0x0u);
L_b863e2:;
    ebp = (u32)(ebp + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = ebp, B = (u32)(e.r32(ebx + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b863c0; }
    edi = e.sr32(esp); esp += 4;
L_b863ee:;
    esi = e.r32(ebx + 0x50u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b86412;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb863ffu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb863ffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b8640b;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb8640bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8640bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b8640b:;
    e.w32(ebx + 0x50u, 0x0u);
L_b86412:;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc302a0 BSP_TextureSource_SetTime: 23 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c302a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x14u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c302e3;
    s0 = ld(e.srf(esp + 0x10u));
    edx = 0u;
    s1 = ld(e.rf(ecx + 0xcu));
    s1 = xdiv<PC>(e.r64f(0xce47a0u), s1);
    s0 = xdiv<PC>(s0, s1);
    e.sw16(esp + 0x10u, cw);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x4u, eax);
    cw = e.sr16(esp + 0x4u);
    e.sw64(esp + 0x4u, (u64)fist64rc(s0, cw));
    eax = e.sr32(esp + 0x4u);
    if (!div32(eax, edx, esi)) return e.trap(0xc302dau);
    cw = e.sr16(esp + 0x10u);
    e.w32(ecx + 0x8u, edx);
L_c302e3:;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb71990 BSP_Camera_SetViewport: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b71990(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x180u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b719cd;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + 0x180u, eax);
    if (zf) goto L_b719b3;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb719b3u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb719b3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b719b3:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b719cd;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb719c1u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb719c1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b719cd;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb719cdu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb719cdu, 0); eax = r.eax; edx = r.edx; }   // 
L_b719cd:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb859b0 BSP_DrawSectionPool_ReturnSlot: 33 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b859b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb859bfu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb859bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
    eax = e.sr32(esp + 0x10u);
    ebx = e.r32(eax + 0x60u);
    ecx = e.r32(esi + 0x28u);
    ecx = e.r32(ecx + ebx * 4);
    eax = (u32)(eax - ecx);
    edx = eax;
    eax = 0x51eb851fu;
    { i64 P = (i64)(i32)eax * (i32)(edx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 5); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    edx = (u32)e.r16(ecx + 0x1980u);
    e.w16(ecx + edx * 2 + 0x1900u, (u16)eax);
    e.w16(ecx + 0x1980u, (u16)(e.r16(ecx + 0x1980u) + 0x1u));
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x34u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b85a04;
    e.w32(esi + 0x34u, ebx);
L_b85a04:;
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0xffffffffu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85a0fu); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85a0fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb84da0 BSP_FogOwner_LoadScalar80_X87: 2 lenh exe, ret 0x0 -> st0
template <int PC, class E> CallRet l_b84da0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.rf(ecx + 0x80u));
    e.ret_esp(esp + 4u); return CallRet{eax, s0, edx};
}

// 0xbbd310 BSP_CloudManager_UpdateFrameAndInstances: 102 lenh exe, ret 0x8
template <int PC, class E> CallRet l_bbd310(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x30u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0x98u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbd336;
    s0 = 0.0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x30u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbd32fu); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbd32fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_bbd336:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x3cu);
    { u8 A = e.r8(ebx + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbd348;
    ecx = ebx;
    { e.retslot(esp - 4, 0xbbd348u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbd348u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_bbd348:;
    x0 = X{{e.r32(ebx + 0x110u), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x114u), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x118u), 0u, 0u, 0u}};
    edi = esi + 0x50u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = eax;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x1cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbd387u); CallRet r = e.call(0x4f9b30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbd387u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_Cross
    edx = eax;
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbd392u); CallRet r = e.call(0x4f9b30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbd392u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_Cross
    edx = eax;
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0xbbd39du); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbd39du, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    e.wf(edi, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x4u));
    edx = esp + 0x10u;
    e.wf(edi + 0x4u, st32(s0));
    ecx = esp + 0x34u;
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edi + 0x8u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbd3bbu); CallRet r = e.call(0x4f9b30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbd3bbu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_Cross
    edx = eax;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0xbbd3c6u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbd3c6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x44u, st32(s0));
    ecx = edi;
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x4cu, st32(s0));
    { e.retslot(esp - 4, 0xbbd3deu); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbbd3deu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    s1 = ld(e.rf(0xce3800u));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bbd412;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(edi, x0.u[0]);
    e.w32(edi + 0x4u, x1.u[0]);
    e.w32(edi + 0x8u, x0.u[0]);
    e.w32(esi + 0x44u, x1.u[0]);
    e.w32(esi + 0x48u, x0.u[0]);
    e.w32(esi + 0x4cu, x0.u[0]);
L_bbd412:;
    edi = 0u;
    { u32 A = e.r32(esi + 0x1cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.w32(esi + 0x5cu, x1.u[0]);
    e.w32(esi + 0x90u, edi);
    if ((zf||sf!=of)) goto L_bbd45d;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esi + 0x38u;
    goto L_bbd430;
L_bbd430:;
    s0 = ld(e.srf(esp + 0x48u));
    ecx = e.r32(esi + 0x18u);
    ecx = e.r32(ecx + edi * 4);
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x34u));
    e.swf(esp, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xbbd454u); CallRet r = e.call(0xbbe8b0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xbbd454u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_CloudInstance_Update
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x1cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bbd430; }
    ebp = e.sr32(esp); esp += 4;
L_bbd45d:;
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb73bb0 BSP_Geometry_SetVertexStream: 34 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b73bb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x7cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if ((sf!=of)) goto L_b73bd3;
    edx = 0x1u;
L_b73bc0:;
    esi = e.r32(ecx + 0x7cu);
    e.w32(ecx + esi * 4 + 0x64u, 0x0u);
    e.w32(ecx + 0x7cu, (u32)(e.r32(ecx + 0x7cu) + edx));
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x7cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) { e.tick(); goto L_b73bc0; }
L_b73bd3:;
    esi = e.r32(ecx + eax * 4 + 0x64u);
    edx = e.sr32(esp + 0xcu);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b73c0b;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + eax * 4 + 0x64u, edx);
    if (zf) goto L_b73bf1;
    edx = (u32)(edx + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb73bf1u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb73bf1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b73bf1:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b73c0b;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb73bffu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb73bffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b73c0b;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb73c0bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb73c0bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b73c0b:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb84c40 BSP_SystemFogOwner_SetColor08: 10 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b84c40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    edx = e.r32(eax);
    e.w32(ecx + 0x8u, edx);
    edx = e.r32(eax + 0x4u);
    e.w32(ecx + 0xcu, edx);
    edx = e.r32(eax + 0x8u);
    e.w32(ecx + 0x10u, edx);
    eax = e.r32(eax + 0xcu);
    e.w32(ecx + 0x14u, eax);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb86550 BSP_DrawSection_ClearVertexStreams: 36 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b86550(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    ebx = 0u;
    { u32 A = e.r32(ebp + 0x4cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b86599;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ebp + 0x3cu;
L_b86560:;
    esi = e.r32(edi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b86582;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86570u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb86570u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b8657c;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb8657cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8657cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b8657c:;
    e.w32(edi, 0x0u);
L_b86582:;
    ebx = (u32)(ebx + 0x1u);
    edi = (u32)(edi + 0x4u);
    { u32 A = ebx, B = (u32)(e.r32(ebp + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b86560; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.w32(ebp + 0x4cu, 0x0u);
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_b86599:;
    e.w32(ebp + 0x4cu, ebx);
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb85ef0 BSP_DrawSection_CopyConstruct: 167 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b85ef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc24b8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.w32(esi, 0xceb130u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    e.w32(esi + 0x4u, 0x1u);
    edi = e.sr32(esp + 0x24u);
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    e.w32(esi, 0xd63194u);
    ebp = 0u;
    e.w32(esi + 0x20u, ebp);
    e.w32(esi + 0x24u, x0.u[0]);
    e.w32(esi + 0x28u, x0.u[0]);
    e.w32(esi + 0x2cu, x0.u[0]);
    e.w32(esi + 0x30u, x1.u[0]);
    e.w32(esi + 0x34u, x0.u[0]);
    e.w32(esi + 0x38u, ebp);
    e.w32(esi + 0x4cu, ebp);
    e.w32(esi + 0x50u, ebp);
    e.w32(esi + 0x5cu, ebp);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edi + 0x58u));
    e.w8(esi + 0x58u, (u8)eax);
    ecx = e.r32(edi + 0x8u);
    e.w32(esi + 0x8u, ecx);
    edx = e.r32(edi + 0xcu);
    e.w32(esi + 0xcu, edx);
    eax = e.r32(edi + 0x10u);
    e.w32(esi + 0x10u, eax);
    ecx = e.r32(edi + 0x14u);
    e.w32(esi + 0x14u, ecx);
    edx = e.r32(edi + 0x18u);
    e.w32(esi + 0x18u, edx);
    eax = e.r32(edi + 0x1cu);
    e.w32(esi + 0x1cu, eax);
    ebx = e.r32(esi + 0x20u);
    eax = e.r32(edi + 0x20u);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebp);
    if (zf) goto L_b85fbf;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x20u, eax);
    if (zf) goto L_b85fa5;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85fa5u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85fa5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b85fa5:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b85fbf;
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85fb3u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85fb3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b85fbf;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb85fbfu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb85fbfu, 0); eax = r.eax; edx = r.edx; }   // 
L_b85fbf:;
    s0 = ld(e.rf(edi + 0x24u));
    e.wf(esi + 0x24u, st32(s0));
    s0 = ld(e.rf(edi + 0x28u));
    e.wf(esi + 0x28u, st32(s0));
    s0 = ld(e.rf(edi + 0x2cu));
    e.wf(esi + 0x2cu, st32(s0));
    s0 = ld(e.rf(edi + 0x30u));
    e.wf(esi + 0x30u, st32(s0));
    s0 = ld(e.rf(edi + 0x34u));
    e.wf(esi + 0x34u, st32(s0));
    ebx = e.r32(esi + 0x38u);
    eax = e.r32(edi + 0x38u);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b86012;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x38u, eax);
    if (zf) goto L_b85ff8;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb85ff8u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb85ff8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b85ff8:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b86012;
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86006u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb86006u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b86012;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb86012u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb86012u, 0); eax = r.eax; edx = r.edx; }   // 
L_b86012:;
    { u32 A = e.r32(edi + 0x4cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b8604a;
    ecx = edi + 0x3cu;
    e.sw32(esp + 0x24u, ecx);
    edi = edi;
L_b86020:;
    edx = e.sr32(esp + 0x24u);
    ebx = e.r32(edx);
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86030u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb86030u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x4cu);
    e.sw32(esp + 0x24u, (u32)(e.sr32(esp + 0x24u) + 0x4u));
    e.w32(esi + ecx * 4 + 0x3cu, ebx);
    e.w32(esi + 0x4cu, (u32)(e.r32(esi + 0x4cu) + 0x1u));
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b86020; }
    ebp = 0u;
L_b8604a:;
    ebx = e.r32(esi + 0x50u);
    eax = e.r32(edi + 0x50u);
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b8607f;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x50u, eax);
    if (zf) goto L_b86065;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86065u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb86065u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b86065:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b8607f;
    edx = ebx + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86073u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb86073u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b8607f;
    eax = e.r32(ebx);
    edx = e.r32(eax);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb8607fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8607fu, 0); eax = r.eax; edx = r.edx; }   // 
L_b8607f:;
    eax = e.r32(edi + 0x54u);
    e.w32(esi + 0x54u, eax);
    ebx = e.r32(esi + 0x5cu);
    edi = e.r32(edi + 0x5cu);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b860ba;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x5cu, edi);
    if (zf) goto L_b860a0;
    edi = (u32)(edi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb860a0u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb860a0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b860a0:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b860ba;
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb860aeu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb860aeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b860ba;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb860bau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb860bau, 0); eax = r.eax; edx = r.edx; }   // 
L_b860ba:;
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb90490 BSP_SkinModel_Render: 69 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b90490(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(ebx + 0xcu);
    esi = ecx;
    e.sw32(esp + 0x20u, x0.u[0]);
    { e.retslot(esp - 4, 0xb904b0u); CallRet r = e.call(0xb6d810u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb904b0u, 0); edx = r.edx; eax = r.eax; }   // BSP_Node_GetNotificationContext
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b90530;
    ecx = edi;
    { e.retslot(esp - 4, 0xb904bbu); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb904bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    edx = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x48u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb904cau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb904cau, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb904d1u); CallRet r = e.call(0x7c1180u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb904d1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Sphere_TransformAffine
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b904ec;
    e.sw32(esp + 0x24u, x0.u[0]);
    goto L_b904f2;
L_b904ec:;
    e.sw32(esp + 0x24u, x1.u[0]);
L_b904f2:;
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(edi + 0x4cu));
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x24u, ecx);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x24u)));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b90558;
    x0 = X{{0u, 0u, 0u, 0u}};
L_b9052a:;
    e.sw32(esp + 0x20u, x0.u[0]);
L_b90530:;
    edx = e.sr32(esp + 0x2cu);
    s0 = ld(e.srf(esp + 0x28u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb9054fu); CallRet r = e.call(0xb748e0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xb9054fu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_NativeGeneratedModel_Render
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_b90558:;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_b9052a; }
    e.sw32(esp + 0x20u, x1.u[0]);
    e.tick(); goto L_b90530;
}

// 0xb782d0 BSP_Optimized3dNodeAnimator_HasType: 12 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b782d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.sr32(esp + 0x4u);
    eax = 0x10900fcu;
L_b782e0:;
    { u32 A = e.r32(eax), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b782f3;
    eax = (u32)(eax + 0x4u);
    { u32 A = eax, B = (u32)(0x1090108u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b782e0; }
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_b782f3:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xba2ff0 BSP_OceanBeams_Update: 678 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ba2ff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xe0u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 A = e.r32(edi + 0x2cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ba33a7;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0xecu);
    { u8 A = e.r8(ebp + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3018;
    ecx = ebp;
    { e.retslot(esp - 4, 0xba3018u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3018u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ba3018:;
    x0 = X{{e.r32(ebp + 0x120u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x124u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(ebp + 0x128u), 0u, 0u, 0u}};
    ecx = ebp;
    e.sw32(esp + 0x28u, x0.u[0]);
    { e.retslot(esp - 4, 0xba3049u); CallRet r = e.call(0xb6fc60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3049u, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedB6_AddAddressBits1AC_00b6fc60
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x24u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x14u);
    if ((cf||zf)) goto L_ba3a4a;
    s0 = 1.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3067u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba3067u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    s0 = ld(e.rf(edi + 0xf0u));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.wf(edi + 0xecu, st32(s0));
    { float A = fbits(x0.u[0]), B = fbits(e.r32(edi + 0xecu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = ld(e.rf(edi + 0x30u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xf0u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(edi + 0xf0u, st32(s0));
    if ((cf||zf)) goto L_ba30a5;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.w32(edi + 0xecu, x0.u[0]);
L_ba30a5:;
    eax = e.r32(edi + 0x14u);
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xecu)));
    eax = e.r32(eax + 0x170u);
    ecx = e.r32(eax + 0x1cu);
    eax = (u32)(eax + 0x18u);
    e.swf(esp + 0x50u, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba30ca;
    { e.retslot(esp - 4, 0xba30cau); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba30cau, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ba30ca:;
    edx = e.r32(esi + 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1e0u);
    ecx = esp + 0xe4u;
    { e.retslot(esp - 4, 0xba30e0u); CallRet r = e.call(0x419510u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba30e0u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_Normalize
    s0 = ld(e.rf(eax + 0x4u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = -s0;
    e.swf(esp + 0x44u, st32(s0));
    x1 = x0;
    s0 = ld(e.srf(esp + 0x44u));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.r32(eax)));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax + 0x8u)));
    s0 = xmul<PC>(s0, s0);
    s1 = 1.0;
    e.sw32(esp + 0x40u, x1.u[0]);
    s0 = xsub<PC>(s1, s0);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x18u, st32(s0));
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x18u));
    e.sw32(esp + 0x38u, x0.u[0]);
    e.swf(esp + 0x24u, st32(s0));
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    ecx = esp + 0x38u;
    e.sw32(esp + 0x3cu, x0.u[0]);
    { e.retslot(esp - 4, 0xba314du); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xba314du, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x38u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x7cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    ebx = 0u;
    { u32 A = e.r32(edi + 0xdcu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    s0 = -s0;
    e.swf(esp + 0xe8u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = s0;
    s2 = ld(e.srf(esp + 0xe8u));
    s3 = s2;
    s1 = xdiv<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    s3 = ld(e.srf(esp + 0x18u));
    s4 = s3;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x7cu)));
    s2 = xsub<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x5cu, st32(s3));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s0; s0 = T; }
    s1 = xsub<PC>(s2, s1);
    e.swf(esp + 0x60u, st32(s1));
    s1 = ld(e.srf(esp + 0x80u));
    s0 = xmul<PC>(s0, s1);
    s0 = xsub<PC>(ld(e.srf(esp + 0x30u)), s0);
    e.swf(esp + 0x64u, st32(s0));
    if ((cf||zf)) goto L_ba3369;
L_ba3202:;
    edx = e.r32(edi + 0xe8u);
    esi = e.r32(edx + ebx * 4);
    x0 = X{{e.r32(esi + 0xcu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_ba3240;
    x0 = X{{e.r32(esi + 0x10u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x18u, x0.u[0]);
    if (cf) goto L_ba33b1;
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.rf(edi + 0xf0u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba335a;
L_ba3240:;
    s0 = ld(e.rf(edi + 0xf0u));
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.wf(esi + 0xcu, st32(s0));
    e.w32(esi + 0x10u, x0.u[0]);
    { u8 A = e.r8(0xe13a85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba3270;
    { u8 A = e.r8(0xe13a84u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3270;
    eax = 0u;
    e.w32(eax, 0x3u);
L_ba3270:;
    ecx = 0xe130c0u;
    { e.retslot(esp - 4, 0xba327au); CallRet r = e.call(0xba2c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba327au, 0); eax = r.eax; edx = r.edx; }   // BSP_RandomState_NextU32
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_ba328c;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_ba328c:;
    { u8 A = e.r8(0xe13a85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = xmul<PC>(s0, e.r64f(0xd63b80u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edi + 0x54u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x50u)));
    e.swf(esp + 0x10u, st32(s0));
    if (zf) goto L_ba32be;
    { u8 A = e.r8(0xe13a84u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba32be;
    eax = 0u;
    e.w32(eax, 0x3u);
L_ba32be:;
    ecx = 0xe130c0u;
    { e.retslot(esp - 4, 0xba32c8u); CallRet r = e.call(0xba2c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba32c8u, 0); eax = r.eax; edx = r.edx; }   // BSP_RandomState_NextU32
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x14u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    if ((sf==of)) goto L_ba32da;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_ba32da:;
    s0 = xmul<PC>(s0, e.r64f(0xd63b80u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x68u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a258u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.wf(esi, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.wf(esi + 0x8u, st32(s0));
L_ba335a:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.r32(edi + 0xdcu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba3202; }
L_ba3369:;
    eax = e.r32(edi + 0xdcu);
    ecx = e.r32(edi + 0x1cu);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    e.w32(ecx + 0x10u, eax);
    edx = e.r32(edi + 0xdcu);
    eax = e.r32(edi + 0x1cu);
    edx = (u32)(edx + edx);
    e.w32(eax + 0x18u, edx);
    { u32 A = e.r32(edi + 0xdcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_ba34b9;
    s0 = 0.0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(edi + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba33a4u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba33a4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    ebx = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
L_ba33a7:;
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xe0u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_ba33b1:;
    s0 = ld(e.rf(esi));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.rf(edi + 0x60u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba33ee;
    x0 = X{{e.r32(edi + 0x6cu), 0u, 0u, 0u}};
    goto L_ba3413;
L_ba33ee:;
    s1 = ld(e.rf(edi + 0x64u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba33fe;
    x0 = X{{e.r32(edi + 0x70u), 0u, 0u, 0u}};
    goto L_ba3413;
L_ba33fe:;
    s1 = ld(e.rf(edi + 0x68u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba340e;
    x0 = X{{e.r32(edi + 0x74u), 0u, 0u, 0u}};
    goto L_ba3413;
L_ba340e:;
    x0 = X{{e.r32(edi + 0x78u), 0u, 0u, 0u}};
L_ba3413:;
    e.sw32(esp + 0x20u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x20u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87crt(0xbfa910u, s0);   // _CIlog: ST0 -> ST0 (L 12/12)
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87crt(0xbfeeecu, s0);
    e.swf(esp + 0x14u, st32(s0));
    { u8 A = e.r8(0xe13a85u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x20u, st32(s0));
    if (zf) goto L_ba346d;
    { u8 A = e.r8(0xe13a84u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba346d;
    eax = 0u;
    e.w32(eax, 0x3u);
L_ba346d:;
    ecx = 0xe130c0u;
    { e.retslot(esp - 4, 0xba3477u); CallRet r = e.call(0xba2c20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3477u, 0); eax = r.eax; edx = r.edx; }   // BSP_RandomState_NextU32
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_ba3489;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_ba3489:;
    s0 = xmul<PC>(s0, e.r64f(0xd63b80u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_ba335a; }
    s0 = ld(e.rf(edi + 0xd0u));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xf0u)));
    e.wf(esi + 0x10u, st32(s0));
    e.tick(); goto L_ba335a;
L_ba34b9:;
    { u8 A = e.r8(ebp + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba34c6;
    ecx = ebp;
    { e.retslot(esp - 4, 0xba34c6u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba34c6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ba34c6:;
    ecx = e.r32(edi + 0x24u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba34d6u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba34d6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 A = e.r32(edi + 0xdcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    e.sw32(esp + 0x1cu, 0x0u);
    if ((cf||zf)) goto L_ba3a33;
    ecx = ecx;
L_ba34f0:;
    ecx = e.r32(edi + 0xe8u);
    edx = e.sr32(esp + 0x1cu);
    esi = e.r32(ecx + edx * 4);
    s0 = ld(e.rf(esi));
    e.swf(esp + 0x90u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    e.swf(esp + 0x98u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x90u)));
    e.swf(esp + 0xb4u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x98u)));
    e.swf(esp + 0xbcu, st32(s0));
    s0 = ld(e.srf(esp + 0xbcu));
    s1 = ld(e.srf(esp + 0xb4u));
    s1 = xmul<PC>(s1, s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(0xd7a270u);
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_ba35bf;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0xbcu)));
    e.swf(esp + 0xd8u, st32(s1));
    s1 = ld(e.srf(esp + 0xb4u));
    s1 = -s1;
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0xe0u, st32(s0));
    s0 = ld(e.srf(esp + 0xd8u));
    e.swf(esp + 0x9cu, st32(s0));
    s0 = ld(e.srf(esp + 0xe0u));
    e.swf(esp + 0xa4u, st32(s0));
    goto L_ba35de;
L_ba35bf:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x9cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0xa4u, x0.u[0]);
L_ba35de:;
    s0 = ld(e.rf(edi + 0x58u));
    eax = e.r32(edi + 0x10u);
    e.swf(esp + 0x10u, st32(s0));
    eax = e.r32(eax + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x9cu));
    s1 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.r32(edi + 0x4cu), 0u, 0u, 0u}};
    s2 = s1;
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x90u));
    s3 = s2;
    s3 = xadd<PC>(s3, s0);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0xa4u));
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x98u));
    s4 = s3;
    s4 = xadd<PC>(s4, s1);
    e.swf(esp + 0x30u, st32(s4));
    { double T = s3; s3 = s2; s2 = T; }
    s0 = xsub<PC>(s3, s0);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x84u, st32(s2));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x8cu, st32(s0));
    if (zf) goto L_ba364b;
    ecx = eax - 0x4u;
    goto L_ba364d;
L_ba364b:;
    ecx = 0u;
L_ba364d:;
    s0 = ld(e.srf(esp + 0x30u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3664u); CallRet r = e.call(0x78c890u, ecx, A, 2, RET_ST0, edx); e.popchk(0xba3664u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_OceanWaveField_SampleHeight
    ecx = e.r32(edi + 0x10u);
    e.swf(esp + 0x2cu, st32(s0));
    eax = e.r32(ecx + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba3677;
    ecx = eax - 0x4u;
    goto L_ba3679;
L_ba3677:;
    ecx = 0u;
L_ba3679:;
    s0 = ld(e.srf(esp + 0x8cu));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x8cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3696u); CallRet r = e.call(0x78c890u, ecx, A, 2, RET_ST0, edx); e.popchk(0xba3696u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_OceanWaveField_SampleHeight
    edx = e.r32(edi + 0x10u);
    e.swf(esp + 0x88u, st32(s0));
    eax = e.r32(edx + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba36ac;
    ecx = eax - 0x4u;
    goto L_ba36ae;
L_ba36ac:;
    ecx = 0u;
L_ba36ae:;
    s0 = ld(e.srf(esp + 0x98u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    eax = esp + 0x40u;
    s0 = ld(e.srf(esp + 0x98u));
    e.swf(esp, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba36d0u); CallRet r = e.call(0xba2b50u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba36d0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_OceanWaveField_SampleHorizontalDisplacement
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xadd<PC>(s1, e.r64f(0xd63b90u));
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
    if ((cf||zf)) goto L_ba3729;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s0));
    goto L_ba3734;
L_ba3729:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
L_ba3734:;
    s0 = ld(e.srf(esp + 0x24u));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s1 = s0;
    e.sw32(esp + 0x20u, x0.u[0]);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0xccu, st32(s1));
    s1 = e.r64f(0xd638f0u);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0xd0u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0xd4u, st32(s0));
    s0 = ld(e.rf(edi + 0xf0u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s1 = xsub<PC>(s1, ld(e.rf(esi + 0xcu)));
    s2 = ld(e.rf(edi + 0xccu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba3796;
    s1 = xmul<PC>(s1, ld(e.rf(edi + 0xd4u)));
    e.swf(esp + 0x20u, st32(s1));
    goto L_ba3798;
L_ba3796:;
L_ba3798:;
    x0 = X{{e.r32(esi + 0x10u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x58u, x0.u[0]);
    if (cf) goto L_ba37ca;
    s0 = xsub<PC>(ld(e.srf(esp + 0x58u)), s0);
    s1 = ld(e.rf(edi + 0xd0u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba37ca;
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0xd8u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s0));
    goto L_ba37cc;
L_ba37ca:;
L_ba37cc:;
    s0 = ld(e.rf(edi + 0x5cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0xccu));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xc0u, st32(s1));
    s1 = ld(e.srf(esp + 0xd0u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0xc4u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xd4u)));
    e.swf(esp + 0xc8u, st32(s0));
    s0 = ld(e.srf(esp + 0xc0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x7cu)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0xc4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xe8u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0xc8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = ld(e.srf(esp + 0x48u));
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
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_ba38a2;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s0));
    goto L_ba38aa;
L_ba38a2:;
    e.sw32(esp + 0x34u, x0.u[0]);
L_ba38aa:;
    s0 = ld(e.srf(esp + 0x40u));
    ebp = 0u;
    s1 = ld(e.srf(esp + 0x34u));
    esi = ebx + 0x14u;
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xa8u, st32(s1));
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0xacu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0xb0u, st32(s0));
    goto L_ba38e3;
L_ba38e0:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_ba38e3:;
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x18u));
    if (zf) goto L_ba392e;
    { u32 A = ebp, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba392e;
    x1 = X{{e.sr32(esp + 0x84u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x88u), 0u, 0u, 0u}};
    e.sw32(esp + 0x50u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x8cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x54u, x1.u[0]);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x74u, x1.u[0]);
    goto L_ba3958;
L_ba392e:;
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x50u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x54u, x1.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
L_ba3958:;
    { u32 A = ebp, B = (u32)(0x2u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_ba39b0;
    s1 = ld(e.srf(esp + 0xa8u));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x68u, st32(s1));
    s1 = ld(e.srf(esp + 0xacu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x6cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xb0u)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x54u, st32(s0));
    goto L_ba39b2;
L_ba39b0:;
L_ba39b2:;
    eax = edi + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x7cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba39c5u); CallRet r = e.call(0x4fb850u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba39c5u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Color_ConvertFloatRgbaToArgb
    ecx = e.r32(eax);
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.w32(ebx, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.w32(esi - 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.w32(esi - 0xcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    e.w32(esi + 0x4u, ecx);
    e.w32(esi - 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    e.w32(esi - 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.w32(esi, x0.u[0]);
    ebp = (u32)(ebp + 0x1u);
    ebx = (u32)(ebx + 0x1cu);
    esi = (u32)(esi + 0x1cu);
    { u32 A = ebp, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_ba38e0; }
    eax = e.sr32(esp + 0x1cu);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(edi + 0xdcu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    if (cf) { e.tick(); goto L_ba34f0; }
L_ba3a33:;
    ecx = e.r32(edi + 0x24u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x14u);
    { e.retslot(esp - 4, 0xba3a3du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3a3du, 0); eax = r.eax; edx = r.edx; }   // 
    ebx = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xe0u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_ba3a4a:;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3a54u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba3a54u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    ebp = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xe0u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb865a0 BSP_DrawSection_RebuildVertexLayout: 64 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b865a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = 0u;
    { u32 A = e.r32(esi + 0x50u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b865d9;
    { e.retslot(esp - 4, 0xb865b4u); CallRet r = e.call(0xb86550u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb865b4u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_ClearVertexStreams
    ebx = e.r32(esi + 0x50u);
    { u32 A = ebx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b865d4;
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb865c5u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb865c5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b865d1;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb865d1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb865d1u, 0); eax = r.eax; edx = r.edx; }   // 
L_b865d1:;
    e.w32(esi + 0x50u, edi);
L_b865d4:;
    { u32 A = e.r32(esi + 0x50u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b86646;
L_b865d9:;
    { u32 A = e.r32(esi + 0x4cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b865ff;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb865e8u); CallRet r = e.call(0xb73260u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb865e8u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Geometry_GetVertexStream
    ebx = eax;
    ecx = ebx + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb865f4u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb865f4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(esi + 0x4cu);
    e.w32(esi + edx * 4 + 0x3cu, ebx);
    e.w32(esi + 0x4cu, (u32)(e.r32(esi + 0x4cu) + 0x1u));
L_b865ff:;
    { u32 A = e.r32(esi + 0x4cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x1cu, edi);
    if ((zf||sf!=of)) goto L_b86631;
    ebx = esi + 0x3cu;
    goto L_b86610;
L_b86610:;
    ecx = e.r32(ebx);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x24u);
    { e.retslot(esp - 4, 0xb86619u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb86619u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x1cu);
    e.sw32(esp + ecx * 4 + 0xcu, eax);
    e.sw32(esp + 0x1cu, (u32)(e.sr32(esp + 0x1cu) + 0x1u));
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b86610; }
L_b86631:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x40u);
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86643u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb86643u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x50u, eax);
L_b86646:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbc12f0 BSP_Waterdrops_Update: 336 lenh exe, ret 0x14
template <int PC, class E> CallRet l_bc12f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xb4u);
    s0 = ld(e.srf(esp + 0xbcu));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xc0u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x1acu)));
    x1 = x0;
    x2 = x0;
    ebx = edi + 0x1b8u;
    e.swf(esp + 0x20u, st32(s0));
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x20u)));
    s0 = ld(e.srf(esp + 0xccu));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x1b0u)));
    ecx = esi;
    e.swf(esp + 0x28u, st32(s0));
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(e.sr32(esp + 0x28u)));
    s0 = ld(e.srf(esp + 0xd4u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x1b4u)));
    e.w32(ebx, x1.u[0]);
    e.w32(ebx + 0x4u, x2.u[0]);
    e.swf(esp + 0x2cu, st32(s0));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x2cu)));
    e.w32(ebx + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xccu), 0u, 0u, 0u}};
    e.w32(edi + 0x1acu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xd0u), 0u, 0u, 0u}};
    e.w32(edi + 0x1b0u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xd4u), 0u, 0u, 0u}};
    e.w32(edi + 0x1b4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc13a5u); CallRet r = e.call(0xb6fcb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc13a5u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = ebx;
    ecx = esp + 0xbcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc13b4u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc13b4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x2cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc13dau); CallRet r = e.call(0xb6fcb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc13dau, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    ecx = esp + 0xb0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc13ebu); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc13ebu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    { u32 A = e.r32(edi + 0x1a8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    if (zf) goto L_bc13fd;
    s0 = 1.0;
    goto L_bc13ff;
L_bc13fd:;
    s0 = 0.0;
L_bc13ff:;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc1407u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc1407u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    esi = e.r32(edi + 0x184u);
    e.w32(edi + 0x1a8u, 0x0u);
    eax = e.r32(edi + 0x188u);
    eax = eax * 0x34u;
    eax = (u32)(eax + esi);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc1836;
    s0 = ld(e.srf(esp + 0xd4u));
    x2 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
L_bc143c:;
    s1 = ld(e.rf(esi + 0x20u));
    s1 = xsub<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = 0.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bc1456;
    x1 = x0;
    goto L_bc145c;
L_bc1456:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
L_bc145c:;
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    e.w32(esi + 0x20u, x1.u[0]);
    if (!pf) goto L_bc181a;
    e.w32(edi + 0x1a8u, (u32)(e.r32(edi + 0x1a8u) + 0x1u));
    s1 = ld(e.rf(esi + 0x14u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0xb4u)));
    x1 = X{{e.r32(esi + 0x2cu), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x30u, x1.u[0]);
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.rf(esi + 0x18u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0xb8u)));
    e.swf(esp + 0x70u, st32(s1));
    if (cf) goto L_bc1667;
    { u8 A = e.r8(edi + 0x1d7u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc1667;
    esp = (u32)(esp - 0x8u);
    s0 = 1.0;
    ecx = 0u;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc14cdu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc14cdu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x3cu, st32(s0));
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc14eau); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc14eau, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x40u, st32(s0));
    ecx = esp + 0x3cu;
    { e.retslot(esp - 4, 0xbc14f7u); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbc14f7u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    esp = (u32)(esp - 0x8u);
    s1 = s0;
    ecx = 0u;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x9cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0xa0u, st32(s0));
    s0 = ld(e.rf(0xcf01f0u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd7a23cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc1534u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc1534u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0xcu, st32(s0));
    ecx = ebx;
    s0 = ld(e.srf(esp + 0x94u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x44u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x98u)));
    e.swf(esp + 0x48u, st32(s0));
    { e.retslot(esp - 4, 0xbc155fu); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbc155fu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    e.swf(esp + 0xcu, st32(s0));
    x0 = X{{e.r32(esi + 0x2cu), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x44u));
    e.sw32(esp + 0x9cu, x0.u[0]);
    s1 = ld(e.srf(esp + 0xcu));
    ecx = ebx;
    s2 = s1;
    e.sw32(esp + 0x30u, x0.u[0]);
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x5cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = ld(e.srf(esp + 0x9cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x8cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x60u)));
    e.swf(esp + 0x90u, st32(s0));
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8cu)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x90u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(esi + 0x4u, st32(s0));
    { e.retslot(esp - 4, 0xbc15e3u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbc15e3u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0xa0u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x70u)));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0xa4u, st32(s0));
    s0 = ld(e.rf(esi + 0x10u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0xa0u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x7cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xa4u)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s1 = ld(e.srf(esp + 0xd4u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x80u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x4cu)));
    e.wf(esi, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x50u)));
    e.wf(esi + 0x4u, st32(s1));
L_bc1667:;
    s1 = ld(e.srf(esp + 0x30u));
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xce3d10u));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0xcu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bc168d;
    x1 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    goto L_bc1690;
L_bc168d:;
    x1 = x0;
L_bc1690:;
    s0 = ld(e.rf(0xd64748u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.w32(esi + 0x2cu, x1.u[0]);
    s0 = ld(e.rf(0xd64744u));
    e.w32(esi + 0x24u, x0.u[0]);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.swf(esp, st32(s0));
    ecx = 0u;
    e.w32(esi + 0x28u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc16c4u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc16c4u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xa8u)));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0xacu)));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    x2 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xacu)));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0xa8u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.rf(esi + 0x2cu));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bc1762;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    goto L_bc177e;
L_bc1762:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bc1775;
    e.sw32(esp + 0x2cu, x2.u[0]);
    goto L_bc177b;
L_bc1775:;
    e.sw32(esp + 0x2cu, x0.u[0]);
L_bc177b:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_bc177e:;
    s0 = ld(e.srf(esp + 0x54u));
    s1 = ld(e.srf(esp + 0xd4u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.srf(esp + 0x58u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x68u, st32(s1));
    s1 = ld(e.rf(edi + 0x1c4u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x64u));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x74u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x78u, st32(s1));
    s1 = ld(e.rf(esi + 0x10u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x74u));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x84u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x88u, st32(s1));
    s1 = ld(e.srf(esp + 0x84u));
    s2 = ld(e.srf(esp + 0x2cu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x20u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x88u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xadd<PC>(s1, ld(e.rf(esi)));
    e.wf(esi, st32(s1));
    s1 = ld(e.rf(esi + 0x4u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.wf(esi + 0x4u, st32(s1));
L_bc181a:;
    ecx = e.r32(edi + 0x188u);
    ecx = ecx * 0x34u;
    ecx = (u32)(ecx + e.r32(edi + 0x184u));
    esi = (u32)(esi + 0x34u);
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_bc143c; }
L_bc1836:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xb4u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xc389c0 DYN_ConvexHull_BuildVertexAdjacency_00C389C0: 441 lenh exe, ret 0x10
template <int PC, class E> CallRet l_c389c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc80eeu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x254u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x268u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if ((cf||zf)) goto L_c38a58;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c38a58;
    eax = ebx;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38a02u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38a02u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    edi = 0u;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if ((cf||zf)) goto L_c38a43;
    edx = 0u;
    ecx = eax;
L_c38a14:;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c38a35;
    eax = e.r32(esi);
    ebp = e.r32(eax + edx);
    eax = (u32)(eax + edx);
    e.w32(ecx, ebp);
    ebp = e.r32(eax + 0x4u);
    e.w32(ecx + 0x4u, ebp);
    ebp = e.r32(eax + 0x8u);
    e.w32(ecx + 0x8u, ebp);
    eax = e.r32(eax + 0xcu);
    e.w32(ecx + 0xcu, eax);
    ebp = 0u;
L_c38a35:;
    edi = (u32)(edi + 0x1u);
    edx = (u32)(edx + 0x10u);
    ecx = (u32)(ecx + 0x10u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c38a14; }
L_c38a43:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c38a52;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38a4fu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38a4fu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c38a52:;
    ecx = e.sr32(esp + 0x18u);
    e.w32(esi, ecx);
L_c38a58:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    x0 = X{{e.r32(0xd7a248u), 0u, 0u, 0u}};
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x18u, x0.u[0]);
    e.w32(esi + 0x1cu, x0.u[0]);
    e.w32(esi + 0x20u, x0.u[0]);
    x0 = X{{e.r32(0xd7a244u), 0u, 0u, 0u}};
    e.w32(esi + 0x24u, x0.u[0]);
    e.w32(esi + 0x28u, x0.u[0]);
    e.w32(esi + 0x2cu, x0.u[0]);
    if ((zf||sf!=of)) goto L_c38b7e;
    ecx = e.sr32(esp + 0x278u);
    edx = 0u;
    ecx = (u32)(ecx + 0x8u);
    edi = ebx;
L_c38aa0:;
    ebp = e.r32(ecx - 0x8u);
    eax = e.r32(esi);
    e.w32(edx + eax, ebp);
    ebp = e.r32(ecx - 0x4u);
    e.w32(edx + eax + 0x4u, ebp);
    ebp = e.r32(ecx);
    e.w32(edx + eax + 0x8u, ebp);
    s0 = ld(e.rf(ecx - 0x8u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(esi + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c38ad4;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x18u, x0.u[0]);
L_c38ad4:;
    s0 = ld(e.rf(ecx - 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(esi + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c38af3;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
L_c38af3:;
    s0 = ld(e.rf(ecx));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(esi + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c38b11;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x20u, x0.u[0]);
L_c38b11:;
    s0 = ld(e.rf(ecx - 0x8u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x24u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c38b30;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x24u, x0.u[0]);
L_c38b30:;
    s0 = ld(e.rf(ecx - 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c38b4f;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x28u, x0.u[0]);
L_c38b4f:;
    s0 = ld(e.rf(ecx));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x2cu));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c38b6d;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x2cu, x0.u[0]);
L_c38b6d:;
    edx = (u32)(edx + 0x10u);
    ecx = (u32)(ecx + 0xcu);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edi = R; (void)R; }
    if (!zf) { e.tick(); goto L_c38aa0; }
    ebp = 0u;
L_c38b7e:;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x26cu, ebp);
    if ((cf||zf)) goto L_c38bd0;
    edx = ebx + ebx * 2;
    edx = (u32)(edx + edx);
    edx = (u32)(edx + edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38ba6u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38ba6u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x1cu, eax);
    if ((cf||zf)) goto L_c38bd0;
    ecx = ebx;
L_c38bb3:;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c38bbf;
    e.w32(eax, ebp);
    e.w32(eax + 0x4u, ebp);
    e.w32(eax + 0x8u, ebp);
L_c38bbf:;
    eax = (u32)(eax + 0xcu);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c38bb3; }
    goto L_c38bd0;
L_c38bd0:;
    { u32 V = 0x200u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x64u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc38be4u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xc38be4u, 0); eax = r.eax; edx = r.edx; }   // _memset
    e.sw32(esp + 0x26cu, ebp);
    e.sw32(esp + 0x34u, ebp);
    e.sw32(esp + 0x38u, ebp);
    edi = e.sr32(esp + 0x288u);
    ecx = edi + edi;
    e.sw8(esp + 0x278u, 0x3u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x40u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xc38c0fu); CallRet r = e.call(0xbf55beu, ecx, A, 4, RET_EAX, edx); e.popchk(0xc38c0fu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x10u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, eax);
    e.sw32(esp + 0x28u, eax);
    if ((cf||zf)) goto L_c38c2f;
    ecx = edi;
L_c38c20:;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c38c27;
    e.w16(eax, (u16)ebp);
L_c38c27:;
    eax = (u32)(eax + 0x2u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c38c20; }
L_c38c2f:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x14u, ebp);
    if ((zf||sf!=of)) goto L_c38da1;
    edx = e.sr32(esp + 0x280u);
    edx = (u32)(edx + 0x8u);
    e.sw32(esp + 0x18u, edx);
    ecx = ecx;
L_c38c50:;
    eax = e.sr32(esp + 0x18u);
    edi = e.r32(eax - 0x4u);
    ebp = e.r32(eax - 0x8u);
    eax = e.r32(eax);
    e.sw32(esp + 0x10u, eax);
    ebx = edi;
    eax = ebp;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xc38c6du); CallRet r = e.callx(0xc35de0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38c6du, 0); eax = r.eax; edx = r.edx; }   // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    ebx = ebp;
    eax = edi;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xc38c7au); CallRet r = e.callx(0xc35de0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38c7au, 0); eax = r.eax; edx = r.edx; }   // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    ebx = e.sr32(esp + 0x10u);
    eax = ebp;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xc38c89u); CallRet r = e.callx(0xc35de0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38c89u, 0); eax = r.eax; edx = r.edx; }   // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    eax = e.sr32(esp + 0x10u);
    ebx = ebp;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xc38c98u); CallRet r = e.callx(0xc35de0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38c98u, 0); eax = r.eax; edx = r.edx; }   // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    ebx = e.sr32(esp + 0x10u);
    eax = edi;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xc38ca7u); CallRet r = e.callx(0xc35de0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38ca7u, 0); eax = r.eax; edx = r.edx; }   // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    eax = e.sr32(esp + 0x10u);
    ebx = edi;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0xc38cb6u); CallRet r = e.callx(0xc35de0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38cb6u, 0); eax = r.eax; edx = r.edx; }   // DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0
    { u16 A = (u16)ebp, B = (u16)((u16)edi); u16 R = (u16)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x44u, 0x0u);
    if (!cf) goto L_c38ccf;
    e.sw16(esp + 0x3cu, (u16)ebp);
    e.sw16(esp + 0x3eu, (u16)edi);
    goto L_c38cd9;
L_c38ccf:;
    e.sw16(esp + 0x3eu, (u16)ebp);
    e.sw16(esp + 0x3cu, (u16)edi);
L_c38cd9:;
    eax = e.sr32(esp + 0x10u);
    ecx = 0u;
    { u16 A = (u16)ebp, B = (u16)((u16)eax); u16 R = (u16)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x50u, ecx);
    if (!cf) goto L_c38cf4;
    e.sw16(esp + 0x48u, (u16)ebp);
    e.sw16(esp + 0x4au, (u16)eax);
    goto L_c38cfe;
L_c38cf4:;
    e.sw16(esp + 0x4au, (u16)ebp);
    e.sw16(esp + 0x48u, (u16)eax);
L_c38cfe:;
    { u16 A = (u16)edi, B = (u16)((u16)eax); u16 R = (u16)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x5cu, ecx);
    if (!cf) goto L_c38d13;
    e.sw16(esp + 0x54u, (u16)edi);
    e.sw16(esp + 0x56u, (u16)eax);
    goto L_c38d1d;
L_c38d13:;
    e.sw16(esp + 0x56u, (u16)edi);
    e.sw16(esp + 0x54u, (u16)eax);
L_c38d1d:;
    ebp = esp + 0x44u;
    e.sw32(esp + 0x10u, 0x3u);
    edi = 0x1u;
    edi = edi;
L_c38d30:;
    ecx = esp + 0x60u;
    ebx = ebp - 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    eax = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38d43u); CallRet r = e.callx(0x407a50u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38d43u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_EdgeHashMap_Find_00407A50
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38d5d;
    edx = e.r32(eax + 0x8u);
    ecx = (ecx & 0xFFFF0000u) | (u16)(e.sr16(esp + 0x14u));
    e.w16(eax + edx * 2 + 0x4u, (u16)ecx);
    e.w32(eax + 0x8u, (u32)(e.r32(eax + 0x8u) + edi));
    goto L_c38d7c;
L_c38d5d:;
    edx = e.r32(ebp);
    eax = (eax & 0xFFFF0000u) | (u16)(e.sr16(esp + 0x14u));
    e.w16(ebp + edx * 2 - 0x4u, (u16)eax);
    e.w32(ebp, (u32)(e.r32(ebp) + 0x1u));
    edi = esp + 0x60u;
    { e.retslot(esp - 4, 0xc38d77u); CallRet r = e.callx(0x407af0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38d77u, 0); eax = r.eax; edx = r.edx; }   // DYN_EdgeHashMap_FindOrInsert_00407AF0
    edi = 0x1u;
L_c38d7c:;
    ebp = (u32)(ebp + 0xcu);
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x10u, R); (void)R; }
    if (!zf) { e.tick(); goto L_c38d30; }
    eax = e.sr32(esp + 0x14u);
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0xcu));
    eax = (u32)(eax + edi);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x27cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if ((sf!=of)) { e.tick(); goto L_c38c50; }
L_c38da1:;
    eax = e.sr32(esp + 0x27cu);
    ebp = e.sr32(esp + 0x274u);
    ebx = ebp + eax * 2;
    ebx = (u32)(ebx + eax);
    edi = 0u;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x10u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c38e36;
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x14u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c38e13;
    ecx = ebx + ebx;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38dcdu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38dcdu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebp = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x10u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c38df9;
    ecx = ebp;
    goto L_c38de0;
L_c38de0:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38dee;
    edx = e.r32(esi + 0xcu);
    edx = (edx & 0xFFFF0000u) | (u16)(e.r16(edx + eax * 2));
    e.w16(ecx, (u16)edx);
L_c38dee:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x2u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x10u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c38de0; }
L_c38df9:;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38e09;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38e06u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38e06u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c38e09:;
    e.w32(esi + 0xcu, ebp);
    ebp = e.sr32(esp + 0x274u);
L_c38e13:;
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c38e36;
    ebx = ebx;
L_c38e20:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx + eax * 2;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38e2f;
    e.w16(ecx, 0x0u);
L_c38e2f:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c38e20; }
L_c38e36:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.w32(esi + 0x10u, ebx);
    if ((zf||sf!=of)) goto L_c38e97;
    edx = e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x18u, 0x0u);
    e.sw32(esp + 0x14u, ebp);
    ecx = ecx;
L_c38e50:;
    eax = e.r32(esi);
    ecx = e.sr32(esp + 0x18u);
    e.w16(ecx + eax + 0xcu, (u16)edi);
    ecx = e.r32(edx + 0x4u);
    eax = e.r32(esi + 0xcu);
    e.w16(eax + edi * 2, (u16)ecx);
    edi = (u32)(edi + 0x1u);
    eax = 0u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_c38e88;
    edi = edi;
L_c38e70:;
    ebx = e.r32(edx);
    ebx = (ebx & 0xFFFF0000u) | (u16)(e.r16(ebx + eax * 2));
    ebp = e.r32(esi + 0xcu);
    e.w16(ebp + edi * 2, (u16)ebx);
    eax = (u32)(eax + 0x1u);
    edi = (u32)(edi + 0x1u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c38e70; }
L_c38e88:;
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0x10u));
    edx = (u32)(edx + 0xcu);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x14u, R); (void)R; }
    if (!zf) { e.tick(); goto L_c38e50; }
L_c38e97:;
    ebp = (u32)(ebp | 0xffffffffu);
    ebx = ebx;
L_c38ea0:;
    eax = (u32)(eax | 0xffffffffu);
    e.sw32(esp + 0x14u, eax);
L_c38ea7:;
    ebx = (u32)(ebx | 0xffffffffu);
    ebx = ebx;
L_c38eb0:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c38ebc;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c38ebc;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38efd;
L_c38ebc:;
    x0.u[0] = bitsf((float)(i32)(ebp));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0.u[0] = bitsf((float)(i32)(e.sr32(esp + 0x14u)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0.u[0] = bitsf((float)(i32)(ebx));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edi = esp + 0x2cu;
    e.sw32(esp + 0x34u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38ee6u); CallRet r = e.callx(0xc35bf0u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc38ee6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_ConvexHull_SupportVertex_00C35BF0
    ecx = e.sr32(esp + 0x14u);
    ecx = ecx + ebp * 2;
    ecx = (u32)(ecx + ebp);
    edx = ebx + ecx * 2;
    edx = (u32)(edx + ecx);
    e.w16(esi + edx * 2 + 0x4au, (u16)eax);
    eax = e.sr32(esp + 0x14u);
L_c38efd:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_c38eb0; }
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if ((zf||sf!=of)) { e.tick(); goto L_c38ea7; }
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_c38ea0; }
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38f2a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38f27u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38f27u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c38f2a:;
    eax = esp + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38f34u); CallRet r = e.call(0x408340u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38f34u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_EdgeHashMap_Clear_00408340
    ebx = e.sr32(esp + 0x1cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38f70;
    edi = e.sr32(esp + 0x274u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_c38f67;
    esi = ebx;
L_c38f50:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c38f5f;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38f5cu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38f5cu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c38f5f:;
    esi = (u32)(esi + 0xcu);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edi = R; (void)R; }
    if (!zf) { e.tick(); goto L_c38f50; }
L_c38f67:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc38f6du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc38f6du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c38f70:;
    ecx = e.sr32(esp + 0x264u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x260u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xb71940 BSP_Camera_SetSystemFogOwner: 24 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b71940(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x184u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b7197d;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + 0x184u, eax);
    if (zf) goto L_b71963;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb71963u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb71963u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b71963:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b7197d;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb71971u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb71971u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b7197d;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb7197du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb7197du, 0); eax = r.eax; edx = r.edx; }   // 
L_b7197d:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb94ca0 BSP_OceanSpectrum_PhillipsTerm: 141 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_b94ca0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    s0 = ld(e.srf(esp + 0x14u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s1 = ld(e.srf(esp + 0x1cu));
    esi = ecx;
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = ld(e.rf(0xcf7fe8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b94d01;
    x0 = X{{e.r32(0xcf7fe8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x4u));
L_b94d01:;
    s1 = s0;
    s2 = 1.0;
    s1 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x78u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x7cu)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xdiv<PC>(e.r64f(0xd7a250u), s1);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = e.x87crt(0xbfeeecu, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    x0 = X{{e.r32(esi + 0x84u), 0u, 0u, 0u}};
    e.swf(esp + 0xcu, st32(s0));
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x10u));
    x1 = X{{0u, 0u, 0u, 0u}};
    s1 = s0;
    e.sw32(esp + 0x10u, x0.u[0]);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x6cu)));
    s2 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x70u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_b94dbd;
    e.sw32(esp + 0x8u, x1.u[0]);
    goto L_b94e01;
L_b94dbd:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b94dd5;
    x3 = x2;
    x3.u[0] = bitsf(fbits(x3.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x18u, x3.u[0]);
L_b94dd5:;
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FYL2X, s0, s1);
    s1 = s0;
    s1 = rnd_rc(s1, cw);
    s0 = xsub<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = e.x87op(X87_F2XM1, s1, 0.0);
    s2 = 1.0;
    s1 = xadd<PC>(s1, s2);
    s1 = e.x87op(X87_FSCALE, s1, s0);
    s0 = s1;
    e.swf(esp + 0x1cu, st32(s0));
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
L_b94e01:;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    x3 = X{{e.r32(0xce3d34u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x10u, x3.u[0]);
    if (pf) goto L_b94e2c;
    e.sw32(esp + 0x18u, x1.u[0]);
    goto L_b94e67;
L_b94e2c:;
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b94e3b;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x18u, x2.u[0]);
L_b94e3b:;
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FYL2X, s0, s1);
    s1 = s0;
    s1 = rnd_rc(s1, cw);
    s0 = xsub<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = e.x87op(X87_F2XM1, s1, 0.0);
    s2 = 1.0;
    s1 = xadd<PC>(s1, s2);
    s1 = e.x87op(X87_FSCALE, s1, s0);
    s0 = s1;
    e.swf(esp + 0x4u, st32(s0));
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
L_b94e67:;
    s0 = ld(e.rf(esi + 0x80u));
    esi = e.sr32(esp); esp += 4;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0xc35bf0 DYN_ConvexHull_SupportVertex_00C35BF0: 149 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c35bf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    eax = e.sr32(esp + 0x1cu);
    x0 = X{{e.r32(0xd7a244u), 0u, 0u, 0u}};
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(eax + 0x4u);
    ecx = 0u;
    { u32 A = ebp, B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0xcu, 0xffffffffu);
    e.sw32(esp + 0x8u, x0.u[0]);
    if ((sf!=of)) goto L_c35d4d;
    x0 = X{{e.r32(edi + 0x4u), 0u, 0u, 0u}};
    eax = e.r32(eax);
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.r32(edi), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x8u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x14u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, x0.u[0]);
    s2 = ld(e.srf(esp + 0x1cu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = ebp - 0x3u;
    esi = eax + 0x8u;
    edx = eax + 0x18u;
L_c35c55:;
    s3 = ld(e.rf(esi - 0x8u));
    s3 = xmul<PC>(s3, s1);
    s4 = ld(e.rf(esi - 0x4u));
    s4 = xmul<PC>(s4, s0);
    s3 = xadd<PC>(s3, s4);
    s4 = s2;
    s4 = xmul<PC>(s4, ld(e.rf(esi)));
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = ld(e.srf(esp + 0xcu));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c35c89;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x14u, ecx);
L_c35c89:;
    s3 = ld(e.rf(edx - 0x4u));
    s3 = xmul<PC>(s3, s0);
    s4 = ld(e.rf(esi + 0x8u));
    s4 = xmul<PC>(s4, s1);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(edx));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = ld(e.srf(esp + 0xcu));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c35cc0;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    eax = ecx + 0x1u;
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x14u, eax);
L_c35cc0:;
    s3 = ld(e.rf(edx + 0xcu));
    s3 = xmul<PC>(s3, s0);
    s4 = ld(e.rf(esi + 0x18u));
    s4 = xmul<PC>(s4, s1);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(edx + 0x10u));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = ld(e.srf(esp + 0xcu));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c35cf8;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    eax = ecx + 0x2u;
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x14u, eax);
L_c35cf8:;
    s3 = ld(e.rf(edx + 0x1cu));
    s3 = xmul<PC>(s3, s0);
    s4 = ld(e.rf(esi + 0x28u));
    s4 = xmul<PC>(s4, s1);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(edx + 0x20u));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = ld(e.srf(esp + 0xcu));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c35d30;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    eax = ecx + 0x3u;
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x14u, eax);
L_c35d30:;
    ecx = (u32)(ecx + 0x4u);
    esi = (u32)(esi + 0x40u);
    edx = (u32)(edx + 0x40u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c35c55; }
    eax = e.sr32(esp + 0x28u);
    s0 = s2;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_c35d4d:;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_c35dc8;
    x0 = X{{e.r32(edi + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    x0 = X{{e.r32(edi), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x8u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x14u));
    edx = ecx;
    e.sw32(esp + 0x18u, x0.u[0]);
    s2 = ld(e.srf(esp + 0x18u));
    { u32 A = edx; u32 R = A << 4; edx = R; }
    edx = (u32)(edx + e.r32(eax));
L_c35d84:;
    s3 = ld(e.rf(edx + 0x4u));
    s3 = xmul<PC>(s3, s0);
    s4 = ld(e.rf(edx));
    s4 = xmul<PC>(s4, s1);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(edx + 0x8u));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x4u, st32(s3));
    s3 = ld(e.srf(esp + 0x8u));
    s4 = ld(e.srf(esp + 0x4u));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c35db8;
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    e.sw32(esp + 0xcu, ecx);
L_c35db8:;
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x10u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c35d84; }
    s0 = s2;
L_c35dc8:;
    eax = e.sr32(esp + 0xcu);
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb7aa70 BSP_Light_GetRuntimeTypeToken: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b7aa70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(0x109018cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb96c80 BSP_OceanSpectrum_StepSlot: 20 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b96c80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x14u);
    { e.retslot(esp - 4, 0xb96c8au); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb96c8au, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = ld(e.srf(esp + 0x8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb96c99u); CallRet r = e.call(0xb95d30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb96c99u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanSpectrum_Advance
    ecx = e.r32(esi + 0x8u);
    eax = e.r32(ecx);
    edx = e.r32(eax);
    { e.retslot(esp - 4, 0xb96ca2u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb96ca2u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi);
    edx = e.r32(eax + 0x10u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb96cabu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb96cabu, 0); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb9cf50 BSP_OceanWaveField_CoverageMask: 139 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_b9cf50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x624u);
    edx = 0u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_b9cfa0;
    s0 = ld(e.srf(esp + 0x18u));
    ecx = e.r32(ecx + 0x620u);
    s1 = ld(e.srf(esp + 0x14u));
L_b9cf6e:;
    s2 = ld(e.rf(ecx + 0x10u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s1 = s2;
    if (cf) goto L_b9cf92;
    s2 = ld(e.rf(ecx + 0x14u));
    { double T = s2; s2 = s0; s0 = T; }
    { double A = s2, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s2;
    if (cf) goto L_b9cf92;
    s2 = ld(e.rf(ecx + 0x18u));
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_b9cf92;
    s2 = ld(e.rf(ecx + 0x1cu));
    { double A = s2, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_b9cfa9;
L_b9cf92:;
    edx = (u32)(edx + 0x1u);
    ecx = (u32)(ecx + 0x30u);
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b9cf6e; }
    s0 = s1;
L_b9cfa0:;
    s0 = 1.0;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
L_b9cfa9:;
    s2 = ld(e.rf(ecx + 0x2cu));
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.rf(ecx + 0x14u));
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.rf(ecx + 0x24u));
    s0 = xmul<PC>(s0, s2);
    s2 = 1.0;
    s3 = s2;
    s0 = xsub<PC>(s3, s0);
    s3 = ld(e.srf(esp + 0x18u));
    s4 = s3;
    s0 = xmul<PC>(s0, s4);
    { double T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s3));
    s3 = ld(e.rf(ecx + 0x28u));
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    s4 = s3;
    e.sw16(esp + 0x18u, cw);
    eax = (u32)e.sr16(esp + 0x18u);
    s4 = xsub<PC>(s4, s2);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x14u, eax);
    cw = e.sr16(esp + 0x14u);
    e.sw64(esp + 0x8u, (u64)fist64rc(s4, cw));
    edx = e.sr32(esp + 0x8u);
    cw = e.sr16(esp + 0x18u);
    s4 = ld(e.rf(ecx + 0x10u));
    s1 = xsub<PC>(s1, s4);
    s4 = ld(e.rf(ecx + 0x20u));
    s1 = xmul<PC>(s1, s4);
    s4 = s3;
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    e.sw16(esp + 0x18u, cw);
    eax = (u32)e.sr16(esp + 0x18u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x14u, eax);
    cw = e.sr16(esp + 0x14u);
    e.sw64(esp + 0x8u, (u64)fist64rc(s3, cw));
    eax = e.sr32(esp + 0x8u);
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    cw = e.sr16(esp + 0x18u);
    if (!(cf||zf)) goto L_b9d03f;
    edx = eax;
L_b9d03f:;
    e.sw16(esp + 0x18u, cw);
    eax = (u32)e.sr16(esp + 0x18u);
    s0 = xsub<PC>(s0, s2);
    eax = (u32)(eax | 0xc00u);
    { double T = s1; s1 = s0; s0 = T; }
    e.sw32(esp + 0x14u, eax);
    cw = e.sr16(esp + 0x14u);
    e.sw64(esp + 0x8u, (u64)fist64rc(s1, cw));
    esi = e.sr32(esp + 0x8u);
    cw = e.sr16(esp + 0x18u);
    s1 = ld(e.srf(esp + 0x4u));
    e.sw16(esp + 0x18u, cw);
    eax = (u32)e.sr16(esp + 0x18u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x14u, eax);
    cw = e.sr16(esp + 0x14u);
    e.sw64(esp + 0x8u, (u64)fist64rc(s1, cw));
    eax = e.sr32(esp + 0x8u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    cw = e.sr16(esp + 0x18u);
    if (!(cf||zf)) goto L_b9d091;
    esi = eax;
L_b9d091:;
    e.sw16(esp + 0x18u, cw);
    eax = (u32)e.sr16(esp + 0x18u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x14u, eax);
    cw = e.sr16(esp + 0x14u);
    e.sw64(esp + 0x8u, (u64)fist64rc(s0, cw));
    eax = e.sr32(esp + 0x8u);
    cw = e.sr16(esp + 0x18u);
    eax = eax * esi;
    eax = (u32)(eax + e.r32(ecx + 0x4u));
    ecx = (u32)e.r8(eax + edx);
    e.sw32(esp + 0x18u, ecx);
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    s0 = xdiv<PC>(s0, e.r64f(0xce4b48u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b9d0ef;
    x0 = X{{0u, 0u, 0u, 0u}};
L_b9d0de:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
L_b9d0ef:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_b9d0de; }
    e.sw32(esp + 0x18u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0xb83ec0 BSP_Scene_UnregisterLightNodeIfType: 22 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b83ec0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0xcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi);
    ebx = ecx;
    { e.retslot(esp - 4, 0xb83ed0u); CallRet r = e.call(0xb7aa70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb83ed0u, 0); edx = r.edx; eax = r.eax; }   // BSP_Light_GetRuntimeTypeToken
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb83ed8u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb83ed8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b83eed;
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + 0x14u;
    e.sw32(esp + 0x14u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb83eedu); CallRet r = e.call(0xb83e50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb83eedu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneRegistry_EraseKey
L_b83eed:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb7c6d0 BSP_DirectionalLight_IsType: 12 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b7c6d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.sr32(esp + 0x4u);
    eax = 0x109019cu;
L_b7c6e0:;
    { u32 A = e.r32(eax), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b7c6f3;
    eax = (u32)(eax + 0x4u);
    { u32 A = eax, B = (u32)(0x10901acu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b7c6e0; }
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_b7c6f3:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb84fd0 BSP_FogOwner_GetDirectionalColor: 4 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b84fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax; u32 R = A << 4; eax = R; }
    eax = eax + ecx + 0x28u;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb9ded0 BSP_OceanPtrVector_EraseValueSwapLast: 46 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b9ded0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.r32(ecx);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(ecx + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = edx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = eax + ebx * 4;
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_b9df29;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x14u);
    ebp = e.r32(ebp);
L_b9def0:;
    { u32 A = e.r32(eax), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b9df0a;
    eax = (u32)(eax + 0x4u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b9def0; }
    ebp = e.sr32(esp); esp += 4;
    eax = 0u;
    { u32 A = edi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_b9df0a:;
    eax = (u32)(eax - edx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    edi = eax;
    { u32 A = edi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b9df28;
    eax = ebx - 0x1u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b9df24;
    eax = e.r32(edx + ebx * 4 - 0x4u);
    e.w32(edx + edi * 4, eax);
L_b9df24:;
    e.w32(ecx + 0x4u, (u32)(e.r32(ecx + 0x4u) + 0xffffffffu));
L_b9df28:;
    ebp = e.sr32(esp); esp += 4;
L_b9df29:;
    eax = 0u;
    { u32 A = edi, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb86690 BSP_DrawSection_ScalarDeletingDestructor: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b86690(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xb86698u); CallRet r = e.call(0xb86420u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb86698u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b866aa;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0x10901d4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb866aau); CallRet r = e.call(0xb859b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb866aau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSectionPool_ReturnSlot
L_b866aa:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb86420 BSP_DrawSection_Destroy: 52 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b86420(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc24f8u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    e.w32(esi, 0xd63194u);
    edi = e.r32(esi + 0x38u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(0xce2220u);
    e.sw32(esp + 0x18u, 0x0u);
    if (zf) goto L_b86473;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86460u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb86460u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b8646c;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb8646cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8646cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b8646c:;
    e.w32(esi + 0x38u, 0x0u);
L_b86473:;
    edi = e.r32(esi + 0x5cu);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b86493;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86480u); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb86480u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b8648c;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb8648cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8648cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b8648c:;
    e.w32(esi + 0x5cu, 0x0u);
L_b86493:;
    ecx = esi;
    { e.retslot(esp - 4, 0xb8649au); CallRet r = e.call(0xb86390u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8649au, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_ClearResources
    ecx = esi;
    e.sw32(esp + 0x18u, 0xffffffffu);
    { e.retslot(esp - 4, 0xb864a9u); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb864a9u, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbc93e0 BSP_LightningModel_ConstructBase: 64 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bc93e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5440u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x14u, edi);
    e.sw32(esp + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc9417u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc9417u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc9435;
    ecx = e.sr32(esp + 0xcu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64abcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc9432u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc9432u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc9435:;
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x20u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc9445u); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc9445u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1cu, 0x2u);
    if (zf) goto L_bc9469;
    eax = e.sr32(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc9462u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc9462u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc9469u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc9469u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc9469:;
    ecx = e.sr32(esp + 0x14u);
    e.w32(esi, 0xd64a50u);
    e.w32(esi + 0x188u, edi);
    e.w32(esi + 0x18cu, edi);
    e.w32(esi + 0x190u, edi);
    e.w32(esi + 0x194u, edi);
    e.w32(esi + 0x198u, edi);
    e.w32(esi + 0x19cu, edi);
    e.w32(esi + 0x1a0u, edi);
    e.w32(esi + 0x1a4u, edi);
    e.w32(esi + 0x1a8u, edi);
    e.w32(esi + 0x1acu, edi);
    e.w32(esi + 0x1b0u, edi);
    e.w32(esi + 0x1b4u, edi);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbc4fb0 BSP_CloudRenderModelPool_Destroy: 51 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bc4fb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esi = 0u;
    { u32 A = e.r32(edi + 0x2cu), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w32(edi, 0xd648d8u);
    if ((cf||zf)) goto L_bc4fd8;
L_bc4fc1:;
    eax = e.r32(edi + 0x28u);
    ecx = e.r32(eax + esi * 4);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc4fcdu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc4fcdu, 0); eax = r.eax; edx = r.edx; }   // _free
    esi = (u32)(esi + 0x1u);
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc4fc1; }
L_bc4fd8:;
    eax = e.r32(edi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc4fe8;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc4fe5u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc4fe5u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_bc4fe8:;
    { u32 A = e.r32(edi + 0x24u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = edi + 0xcu;
    if ((zf||sf!=of)) goto L_bc5006;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(0xce2210u);
L_bc4ff8:;
    e.w32(esi + 0x18u, (u32)(e.r32(esi + 0x18u) + 0xffffffffu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc4fffu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc4fffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = e.r32(esi + 0x18u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_bc4ff8; }
    ebx = e.sr32(esp); esp += 4;
L_bc5006:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc500du); CallRet r = e.call(e.r32(0xce2214u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc500du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(edi, 0xd7a0c0u);
    if (zf) goto L_bc5022;
    edx = e.r32(edi + 0x8u);
    e.w32(eax + 0x8u, edx);
    goto L_bc502a;
L_bc5022:;
    eax = e.r32(edi + 0x8u);
    e.w32(0xe188b4u, eax);
L_bc502a:;
    eax = e.r32(edi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc5037;
    ecx = e.r32(edi + 0x4u);
    e.w32(eax + 0x4u, ecx);
L_bc5037:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb93e60 BSP_Mesh_ReadVertexStream: 109 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b93e60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc2e38u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { e.retslot(esp - 4, 0xb93e87u); CallRet r = e.call(0xbe99f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93e87u, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNode_ReadDwordSlot38
    ebx = eax;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93e95u); CallRet r = e.call(0xbea010u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb93e95u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_StructuredNodeHandle_ReadString
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x24u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93eafu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb93eafu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(0xf8d394u);
    edi = eax;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x5cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb93ec2u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb93ec2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    esi = eax;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93eceu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb93eceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b93eda;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb93edau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93edau, 0); eax = r.eax; edx = r.edx; }   // 
L_b93eda:;
    edx = e.r32(esi);
    edi = e.r32(edi + 0xccu);
    eax = e.r32(edx + 0x10u);
    edi = edi * ebx;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb93ef1u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb93ef1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb93efau); CallRet r = e.call(0xbe9a20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb93efau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_StructuredNode_ReadRawBytes
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b93f20;
    { u32 V = 0xd5eb1cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb93f0du); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb93f0du, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b93f20;
    ecx = ebp;
    { e.retslot(esp - 4, 0xb93f20u); CallRet r = e.call(0xbe9c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93f20u, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNode_SkipAndDetach
L_b93f20:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb93f29u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93f29u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp + 0x28u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93f35u); CallRet r = e.call(0xb72b20u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb93f35u, 0); edx = r.edx; eax = r.eax; }   // BSP_Geometry_GetVertexStreamCount
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb93f3du); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb93f3du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93f47u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb93f47u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b93f53;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb93f53u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93f53u, 0); eax = r.eax; edx = r.edx; }   // 
L_b93f53:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x14u, 0xffffffffu);
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b93f7d;
    ecx = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb93f76u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb93f76u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb93f7du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb93f7du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b93f7d:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb93d30 BSP_Material_ReadTextureField: 92 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b93d30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc2e20u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x20u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93d5au); CallRet r = e.call(0xbea010u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb93d5au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_StructuredNodeHandle_ReadString
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x64u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb93d76u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb93d76u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = esi;
    edi = eax;
    { e.retslot(esp - 4, 0xb93d7fu); CallRet r = e.call(0xbe99f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93d7fu, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNode_ReadDwordSlot38
    ecx = e.sr32(esp + 0x20u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb93d8au); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb93d8au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = esi;
    { e.retslot(esp - 4, 0xb93d91u); CallRet r = e.call(0x715bf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93d91u, 0); edx = r.edx; eax = r.eax; }   // BSP_StructuredNode_HasRemaining
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b93e07;
L_b93d95:;
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93da1u); CallRet r = e.call(0xbea680u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb93da1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_StructuredNode_CreateChild
    ecx = e.sr32(esp + 0x24u);
    eax = e.r32(ecx + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x1u);
    if (zf) goto L_b93de5;
    { u32 V = 0xd637e8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb93dbcu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0xb93dbcu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b93de5;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0xb93dd1u); CallRet r = e.call(0xbe99f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93dd1u, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNode_ReadDwordSlot38
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0xb93ddau); CallRet r = e.call(0xbe99f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93ddau, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNode_ReadDwordSlot38
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0xb93de3u); CallRet r = e.call(0xbe99f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93de3u, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNode_ReadDwordSlot38
    goto L_b93dee;
L_b93de5:;
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0xb93deeu); CallRet r = e.call(0xbe9c40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93deeu, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNode_SkipAndDetach
L_b93dee:;
    ecx = esp + 0x24u;
    e.sw8(esp + 0x18u, 0x0u);
    { e.retslot(esp - 4, 0xb93dfcu); CallRet r = e.call(0xbe9ed0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93dfcu, 0); eax = r.eax; edx = r.edx; }   // BSP_StructuredNodeHandle_Release
    ecx = esi;
    { e.retslot(esp - 4, 0xb93e03u); CallRet r = e.call(0x715bf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93e03u, 0); edx = r.edx; eax = r.eax; }   // BSP_StructuredNode_HasRemaining
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b93d95; }
L_b93e07:;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb93e11u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb93e11u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b93e1d;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0xb93e1du); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb93e1du, 0); eax = r.eax; edx = r.edx; }   // 
L_b93e1d:;
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    e.sw32(esp + 0x14u, 0xffffffffu);
    esi = e.sr32(esp); esp += 4;
    if (zf) goto L_b93e45;
    eax = e.sr32(esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb93e3eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb93e3eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb93e45u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb93e45u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_b93e45:;
    ecx = e.sr32(esp + 0x8u);
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xba1400 BSP_OceanWaveFieldBase_Construct: 1171 lenh exe, ret 0x4
template <int PC, class E> CallRet l_ba1400(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc3515u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    edi = esi + 0x4u;
    e.sw32(esp + 0x10u, ebx);
    ecx = edi;
    e.sw32(esp + 0x14u, esi);
    e.w32(esi, 0xd63928u);
    { e.retslot(esp - 4, 0xba1438u); CallRet r = e.call(0x925490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1438u, 0); eax = r.eax; edx = r.edx; }   // BSP_WeakOwner_Construct
    e.w32(esi, 0xd63b5cu);
    e.w32(edi, 0xd63b54u);
    e.w32(esi + 0x14u, ebx);
    e.w8(esi + 0x84u, (u8)ebx);
    e.sw32(esp + 0x38u, ebx);
    e.w32(esi + 0xa0u, ebx);
    e.w32(esi + 0xa4u, ebx);
    e.w32(esi + 0xa8u, ebx);
    e.w32(esi + 0xacu, ebx);
    x0 = X{{e.r32(0xce3930u), 0u, 0u, 0u}};
    e.w32(esi + 0x114u, x0.u[0]);
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w32(esi + 0xbcu, ebx);
    e.w32(esi + 0xc0u, ebx);
    e.w32(esi + 0xc4u, ebx);
    e.w32(esi + 0xc8u, ebx);
    e.w8(esi + 0xccu, (u8)ebx);
    e.w32(esi + 0xd0u, ebx);
    e.w32(esi + 0xe4u, ebx);
    e.w32(esi + 0xe8u, ebx);
    e.w32(esi + 0xf0u, ebx);
    e.w32(esi + 0xf4u, ebx);
    e.w8(esi + 0xf8u, 0x1u);
    e.w32(esi + 0x118u, x0.u[0]);
    e.w32(esi + 0x11cu, ebx);
    e.w32(esi + 0x120u, ebx);
    e.w32(esi + 0x124u, ebx);
    e.w32(esi + 0x12cu, ebx);
    e.w32(esi + 0x130u, ebx);
    e.w32(esi + 0x27cu, ebx);
    e.w32(esi + 0x280u, ebx);
    e.w32(esi + 0x284u, ebx);
    e.w32(esi + 0x288u, ebx);
    e.w32(esi + 0x2acu, ebx);
    e.w32(esi + 0x2b0u, ebx);
    e.w32(esi + 0x2b4u, ebx);
    e.w32(esi + 0x2b8u, ebx);
    e.w32(esi + 0x2bcu, ebx);
    e.w32(esi + 0x498u, ebx);
    e.w32(esi + 0x49cu, ebx);
    e.w32(esi + 0x4a0u, ebx);
    e.w32(esi + 0x4e4u, ebx);
    e.w32(esi + 0x4e8u, ebx);
    e.w32(esi + 0x4f0u, ebx);
    e.w32(esi + 0x4f8u, ebx);
    e.w32(esi + 0x4fcu, ebx);
    e.w32(esi + 0x500u, ebx);
    e.w32(esi + 0x504u, ebx);
    e.w32(esi + 0x5f4u, ebx);
    e.w32(esi + 0x5f8u, ebx);
    e.w32(esi + 0x5fcu, ebx);
    e.w32(esi + 0x600u, ebx);
    e.w32(esi + 0x604u, ebx);
    e.w32(esi + 0x60cu, ebx);
    e.w32(esi + 0x610u, ebx);
    e.w32(esi + 0x614u, ebx);
    e.w32(esi + 0x618u, ebx);
    e.w32(esi + 0x61cu, ebx);
    e.w32(esi + 0x620u, ebx);
    e.w32(esi + 0x624u, ebx);
    e.w32(esi + 0x628u, ebx);
    ecx = e.r32(0xf8d394u);
    { u32 V = 0x71u; esp -= 4; e.sw32(esp, V); }
    ebp = ebx + 0x8u;
    e.sw8(esp + 0x3cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba15bfu); CallRet r = e.call(0xb20190u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba15bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_D3D9Renderer_CheckVertexTextureRenderTargetFormat
    x0 = X{{e.r32(0xd1af84u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    e.w8(esi + 0x10u, (u8)eax);
    e.w32(esi + 0x66cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x670u, x0.u[0]);
    e.w32(esi + 0x674u, x0.u[0]);
    e.w32(esi + 0x678u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0xd4u, x1.u[0]);
    x1 = X{{e.r32(0xce7638u), 0u, 0u, 0u}};
    e.w32(esi + 0x20u, x0.u[0]);
    e.w32(esi + 0xd8u, x1.u[0]);
    e.w32(esi + 0x34u, x0.u[0]);
    e.w32(esi + 0x38u, x0.u[0]);
    e.w32(esi + 0x3cu, x0.u[0]);
    e.w32(esi + 0x40u, x0.u[0]);
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0xe0u, ebx);
    e.w32(esi + 0xdcu, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1641u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1641u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x9u);
    if (zf) goto L_ba167c;
    { u32 V = 0xd63b40u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1661u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1661u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x3cu, 0xau);
    e.sw32(esp + 0x14u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba167au); CallRet r = e.call(0xb724e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba167au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeScene_Construct
    goto L_ba167e;
L_ba167c:;
    eax = 0u;
L_ba167e:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x14u, eax);
    e.sw32(esp + 0x38u, ebp);
    if (zf) goto L_ba16b0;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba16b0;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba16a9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba16a9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba16b0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba16b0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba16b0:;
    ecx = e.r32(0xf8c274u);
    { e.retslot(esp - 4, 0xba16bbu); CallRet r = e.call(0xaf0f20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba16bbu, 0); eax = r.eax; edx = r.edx; }   // BSP_FoliageGroupManager_CreateFloatingParticles
    ecx = e.r32(0xf8c274u);
    edx = e.r32(esi + 0x14u);
    ecx = e.r32(ecx + 0x24u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba16cdu); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba16cdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xba16d7u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba16d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x18u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0xcu);
    if (zf) goto L_ba170c;
    { u32 V = 0xd63b30u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba16f4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba16f4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x3cu, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba170au); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba170au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_ba170e;
L_ba170c:;
    eax = 0u;
L_ba170e:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0xc8u, eax);
    e.sw32(esp + 0x38u, ebp);
    if (zf) goto L_ba1743;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1743;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba173cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba173cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1743u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1743u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1743:;
    ecx = e.r32(esi + 0xc8u);
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1750u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1750u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1757u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1757u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0xfu);
    if (zf) goto L_ba1770;
    ecx = eax;
    { e.retslot(esp - 4, 0xba176eu); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba176eu, 0); edx = r.edx; eax = r.eax; }   // BSP_FrameTargets_Construct
    goto L_ba1772;
L_ba1770:;
    eax = 0u;
L_ba1772:;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3cu, 0x8u);
    e.w32(esi + 0x604u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1784u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1784u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x10u);
    if (zf) goto L_ba179f;
    ecx = eax;
    { e.retslot(esp - 4, 0xba179bu); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba179bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    edi = eax;
    goto L_ba17a1;
L_ba179f:;
    edi = 0u;
L_ba17a1:;
    ecx = e.r32(esi + 0xc8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba17b2u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba17b2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    ecx = esp + 0x28u;
    ebp = 0x200u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba17cbu); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba17cbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba17d5u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba17d5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba17e1;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0xba17e1u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba17e1u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba17e1:;
    { u32 V = 0x94u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba17ebu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba17ebu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x11u);
    if (zf) goto L_ba1806;
    ecx = eax;
    { e.retslot(esp - 4, 0xba1802u); CallRet r = e.call(0xb84e50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1802u, 0); eax = r.eax; edx = r.edx; }   // BSP_SystemFogOwner_Construct
    edi = eax;
    goto L_ba1808;
L_ba1806:;
    edi = 0u;
L_ba1808:;
    ecx = e.r32(esi + 0xc8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1819u); CallRet r = e.call(0xb71940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1819u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetSystemFogOwner
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1823u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba1823u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba182f;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba182fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba182fu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba182f:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xba1839u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1839u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x18u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x12u);
    if (zf) goto L_ba186e;
    { u32 V = 0xd63b20u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1856u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1856u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4u));
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x3cu, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba186cu); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba186cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_ba1870;
L_ba186e:;
    eax = 0u;
L_ba1870:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0xd0u, eax);
    e.sw32(esp + 0x38u, 0x8u);
    if (zf) goto L_ba18a9;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba18a9;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba18a2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba18a2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba18a9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba18a9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba18a9:;
    ecx = e.r32(esi + 0xd0u);
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba18b6u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba18b6u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba18bdu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba18bdu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x15u);
    if (zf) goto L_ba18d6;
    ecx = eax;
    { e.retslot(esp - 4, 0xba18d4u); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba18d4u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrameTargets_Construct
    goto L_ba18d8;
L_ba18d6:;
    eax = 0u;
L_ba18d8:;
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3cu, 0x8u);
    e.w32(esi + 0x608u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba18eau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba18eau, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x16u);
    if (zf) goto L_ba1905;
    ecx = eax;
    { e.retslot(esp - 4, 0xba1901u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1901u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    edi = eax;
    goto L_ba1907;
L_ba1905:;
    edi = 0u;
L_ba1907:;
    ecx = e.r32(esi + 0xd0u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1918u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1918u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba192cu); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba192cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1936u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba1936u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba1942;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba1942u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1942u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba1942:;
    { u32 V = 0x94u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba194cu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba194cu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x17u);
    if (zf) goto L_ba1967;
    ecx = eax;
    { e.retslot(esp - 4, 0xba1963u); CallRet r = e.call(0xb84e50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1963u, 0); eax = r.eax; edx = r.edx; }   // BSP_SystemFogOwner_Construct
    edi = eax;
    goto L_ba1969;
L_ba1967:;
    edi = 0u;
L_ba1969:;
    ecx = e.r32(esi + 0xd0u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x3cu, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba197au); CallRet r = e.call(0xb71940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba197au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetSystemFogOwner
    ebp = e.r32(0xce2220u);
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1986u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1986u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba1992;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba1992u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1992u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba1992:;
    x0 = X{{e.r32(0xce3ae8u), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0x40u);
    e.w32(esi + 0xb0u, x0.u[0]);
    x0 = X{{e.r32(0xd63b1cu), 0u, 0u, 0u}};
    e.w32(esi + 0xb4u, x0.u[0]);
    x0 = X{{e.r32(0xd06874u), 0u, 0u, 0u}};
    e.w32(esi + 0xb8u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x24u, x0.u[0]);
    edi = e.r32(esi + 0xc0u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1a02;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0xc0u, eax);
    if (zf) goto L_ba19ec;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba19ecu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xba19ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_ba19ec:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1a02;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba19f6u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba19f6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba1a02;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba1a02u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1a02u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba1a02:;
    ecx = 0x184u;
    e.w32(esi + 0x278u, ebx);
    e.w32(esi + 0x274u, ebx);
    { e.retslot(esp - 4, 0xba1a18u); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1a18u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    edi = eax;
    e.sw32(esp + 0x18u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x18u);
    if (zf) goto L_ba1a4d;
    { u32 V = 0xd63b0cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1a35u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1a35u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x8u));
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x3cu, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1a4bu); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1a4bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    goto L_ba1a4f;
L_ba1a4d:;
    eax = 0u;
L_ba1a4f:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x11cu, eax);
    e.sw32(esp + 0x38u, 0x8u);
    if (zf) goto L_ba1a88;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffff7u));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1a88;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1a81u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1a81u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1a88u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1a88u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1a88:;
    edx = e.r32(esi + 0xc0u);
    ecx = e.r32(esi + 0x11cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1a9au); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1a9au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x28cu, x0.u[0]);
    e.w32(esi + 0x294u, x0.u[0]);
    e.w32(esi + 0x290u, x1.u[0]);
    e.w32(esi + 0x298u, x1.u[0]);
    e.w32(esi + 0x29cu, x0.u[0]);
    e.w32(esi + 0x2a4u, x0.u[0]);
    x0 = X{{e.r32(0xd63924u), 0u, 0u, 0u}};
    e.w32(esi + 0x2a0u, x1.u[0]);
    e.w32(esi + 0x2a8u, x0.u[0]);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x10u));
    { u8 A = (u8)eax, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ecx = esp + 0x18u;
    if (zf) goto L_ba1b77;
    { u32 V = 0xd63af0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1b02u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1b02u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd5ef60u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x3cu, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1b15u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1b15u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd63ae0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x3cu, 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1b28u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1b28u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x4cu, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xba1b46u); CallRet r = e.call(0xb4c700u, ecx, A, 5, RET_EAX, edx); e.popchk(0xba1b46u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_D3D9Renderer_CreateGeneratedModel
    e.w32(esi + 0x4a0u, eax);
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x1cu);
    if (zf) goto L_ba1b70;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1b69u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1b69u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1b70u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1b70u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1b70:;
    e.sw8(esp + 0x38u, 0x1bu);
    goto L_ba1bf4;
L_ba1b77:;
    { u32 V = 0xd63accu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1b81u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1b81u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd5ef60u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0x3cu, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1b94u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1b94u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xd63ae0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x3cu, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1ba7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1ba7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x4cu, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xba1bc5u); CallRet r = e.call(0xb4c700u, ecx, A, 5, RET_EAX, edx); e.popchk(0xba1bc5u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_D3D9Renderer_CreateGeneratedModel
    e.w32(esi + 0x4a0u, eax);
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x1fu);
    if (zf) goto L_ba1bef;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1be8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1be8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1befu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1befu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1bef:;
    e.sw8(esp + 0x38u, 0x1eu);
L_ba1bf4:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1c13;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1c0cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1c0cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1c13u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1c13u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1c13:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x8u);
    if (zf) goto L_ba1c37;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1c30u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1c30u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1c37u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1c37u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1c37:;
    edx = e.r32(esi + 0x14u);
    ecx = e.r32(esi + 0x4a0u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1c46u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1c46u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1c5bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1c5bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1c79;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd0e634u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1c76u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1c76u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba1c79:;
    ecx = e.r32(esi + 0x4a0u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x40u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1c8bu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1c8bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1c92u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1c92u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x66cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1caau); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1caau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x8u);
    if (zf) goto L_ba1cce;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1cc7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1cc7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1cceu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1cceu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1cce:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1ce3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1ce3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1d01;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63abcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1cfeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1cfeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba1d01:;
    ecx = e.r32(esi + 0x4a0u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x40u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1d13u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1d13u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1d1au); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1d1au, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    edx = esi + 0x67cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1d30u); CallRet r = e.call(0xb18b40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1d30u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterMatrixParameter
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x8u);
    if (zf) goto L_ba1d54;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1d4du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1d4du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1d54u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1d54u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1d54:;
    ecx = e.r32(esi + 0x4a0u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1d61u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1d61u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1d68u); CallRet r = e.call(0xb73260u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1d68u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Geometry_GetVertexStream
    edi = eax;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1d76u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1d76u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd0c5f8u), 0u, 0u, 0u}};
    edx = e.r32(edi);
    e.w32(eax + 0x8u, x1.u[0]);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    e.w32(eax + 0xcu, x1.u[0]);
    x1 = X{{e.r32(0xd63ab8u), 0u, 0u, 0u}};
    e.w32(eax + 0x10u, x0.u[0]);
    e.w32(eax + 0x14u, x1.u[0]);
    e.w32(eax + 0x18u, x1.u[0]);
    e.w32(eax + 0x1cu, x0.u[0]);
    e.w32(eax + 0x20u, x1.u[0]);
    eax = e.r32(edx + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xba1dbeu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1dbeu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x3cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1dc5u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1dc5u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x23u);
    if (zf) goto L_ba1dff;
    { u32 V = 0xce76acu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1de5u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1de5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x10u));
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x3cu, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1dfbu); CallRet r = e.call(0xb83c50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1dfbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneResource_Construct
    edi = eax;
    goto L_ba1e01;
L_ba1dff:;
    edi = 0u;
L_ba1e01:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x38u, 0x8u);
    if (zf) goto L_ba1e34;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffefu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1e34;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1e2du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1e2du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1e34u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1e34u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1e34:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1e3du); CallRet r = e.call(0xb723f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1e3du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Scene_SetSceneResource
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1e53;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1e47u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1e47u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba1e53;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0xba1e53u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1e53u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba1e53:;
    ecx = e.r32(esi + 0xc0u);
    { e.retslot(esp - 4, 0xba1e5eu); CallRet r = e.call(0xb72110u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1e5eu, 0); edx = r.edx; eax = r.eax; }   // BSP_Scene_GetLightingOwner
    ecx = e.r32(eax + 0x1cu);
    edi = e.r32(ecx);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba1e6c;
    { e.retslot(esp - 4, 0xba1e6cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1e6cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_ba1e6c:;
    ebp = e.r32(edi + 0x8u);
    ecx = 0x1ecu;
    { e.retslot(esp - 4, 0xba1e79u); CallRet r = e.call(0xb7bd40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1e79u, 0); eax = r.eax; edx = r.edx; }   // BSP_DirectionalLightPool_AllocateStaticSlot
    edi = eax;
    e.sw32(esp + 0x18u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x26u);
    if (zf) goto L_ba1eae;
    { u32 V = 0xd63ab0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1e96u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba1e96u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x20u));
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x3cu, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1eacu); CallRet r = e.call(0xb7c6b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1eacu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DirectionalLight_Construct
    goto L_ba1eb0;
L_ba1eae:;
    eax = 0u;
L_ba1eb0:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x20u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x600u, eax);
    e.sw32(esp + 0x38u, 0x8u);
    if (zf) goto L_ba1ee9;
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffdfu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1ee9;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1ee2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1ee2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1ee9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1ee9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba1ee9:;
    ecx = ebp;
    { e.retslot(esp - 4, 0xba1ef0u); CallRet r = e.call(0xb7aab0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1ef0u, 0); edx = r.edx; eax = r.eax; }   // BSP_Light_GetShadowMapOwner
    ecx = e.r32(esi + 0x600u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1efcu); CallRet r = e.call(0xb7bdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1efcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DirectionalLight_SetShadowOwner
    edi = e.r32(esi + 0x600u);
    ecx = e.r32(esi + 0x14u);
    ebp = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1f0eu); CallRet r = e.call(0xb72110u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1f0eu, 0); edx = r.edx; eax = r.eax; }   // BSP_Scene_GetLightingOwner
    edx = e.r32(ebp + 0x50u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1f16u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1f16u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = e.r32(esi + 0x4a0u);
    ecx = e.r32(esi + 0x14u);
    ebp = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1f28u); CallRet r = e.call(0xb72110u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1f28u, 0); edx = r.edx; eax = r.eax; }   // BSP_Scene_GetLightingOwner
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebp + 0x50u);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1f30u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1f30u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1f45u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1f45u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1f63;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63aa0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1f60u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1f60u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba1f63:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw8(esp + 0x40u, 0x29u);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1f7du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1f7du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1f9b;
    edx = e.sr32(esp + 0x20u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5ef60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1f98u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1f98u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba1f9b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x40u, 0x2au);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba1fb5u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba1fb5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1fd3;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a94u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba1fd0u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba1fd0u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba1fd3:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x4cu, 0x2bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xba1ff1u); CallRet r = e.call(0xb4c700u, ecx, A, 5, RET_EAX, edx); e.popchk(0xba1ff1u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_D3D9Renderer_CreateGeneratedModel
    e.w32(esi + 0x120u, eax);
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x2au);
    if (zf) goto L_ba201b;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2014u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2014u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba201bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba201bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba201b:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x29u);
    if (zf) goto L_ba203f;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2038u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2038u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba203fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba203fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba203f:;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x8u);
    if (zf) goto L_ba2063;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba205cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba205cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2063u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2063u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba2063:;
    ecx = e.r32(esi + 0x120u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba2070u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba2070u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba2077u); CallRet r = e.call(0xb73260u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba2077u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Geometry_GetVertexStream
    edi = eax;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2085u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2085u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd0c5f8u), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x1.u[0]);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    e.w32(eax + 0xcu, x1.u[0]);
    x1 = X{{e.r32(0xd63ab8u), 0u, 0u, 0u}};
    e.w32(eax + 0x10u, x0.u[0]);
    e.w32(eax + 0x14u, x1.u[0]);
    e.w32(eax + 0x18u, x1.u[0]);
    e.w32(eax + 0x1cu, x0.u[0]);
    e.w32(eax + 0x20u, x1.u[0]);
    eax = e.r32(edi);
    edx = e.r32(eax + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xba20cdu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba20cdu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba20e2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba20e2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba2100;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a80u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba20fdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba20fdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba2100:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw8(esp + 0x40u, 0x2cu);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba211au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba211au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba2138;
    edx = e.sr32(esp + 0x20u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a6cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2135u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2135u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba2138:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x40u, 0x2du);
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba2152u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba2152u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba2170;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba216du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba216du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba2170:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x4cu, 0x2eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xba218cu); CallRet r = e.call(0xb4c700u, ecx, A, 5, RET_EAX, edx); e.popchk(0xba218cu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_D3D9Renderer_CreateGeneratedModel
    e.w32(esi + 0x504u, eax);
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x2du);
    if (zf) goto L_ba21b6;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba21afu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba21afu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba21b6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba21b6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba21b6:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x2cu);
    if (zf) goto L_ba21da;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba21d3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba21d3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba21dau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba21dau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba21da:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x8u);
    if (zf) goto L_ba21fe;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba21f7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba21f7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba21feu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba21feu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba21fe:;
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba2205u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba2205u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x18u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x2fu);
    if (zf) goto L_ba223d;
    { u32 V = 0xd63a50u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba2225u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba2225u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x40u));
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x3cu, 0x30u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba223bu); CallRet r = e.call(0xb724e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba223bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeScene_Construct
    goto L_ba223f;
L_ba223d:;
    eax = 0u;
L_ba223f:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x40u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x4e4u, eax);
    e.sw32(esp + 0x38u, 0x8u);
    if (zf) goto L_ba2273;
    ecx = e.sr32(esp + 0x2cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba2273;
    eax = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba226cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba226cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2273u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2273u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba2273:;
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x18u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.w32(esi + 0x104u, x0.u[0]);
    e.w32(esi + 0x108u, x0.u[0]);
    e.w32(esi + 0x10cu, x0.u[0]);
    e.w32(esi + 0x110u, x0.u[0]);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba22b0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba22b0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba22ce;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a34u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba22cbu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba22cbu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba22ce:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw8(esp + 0x40u, 0x32u);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba22e8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba22e8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba2306;
    edx = e.sr32(esp + 0x20u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5ef60u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2303u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2303u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba2306:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw8(esp + 0x40u, 0x33u);
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba2320u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba2320u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba233e;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba233bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba233bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba233e:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x4cu, 0x34u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xba235cu); CallRet r = e.call(0xb4c700u, ecx, A, 5, RET_EAX, edx); e.popchk(0xba235cu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_D3D9Renderer_CreateGeneratedModel
    edi = eax;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x33u);
    if (zf) goto L_ba2382;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba237bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba237bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba2382u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba2382u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba2382:;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x32u);
    if (zf) goto L_ba23a6;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba239fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba239fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba23a6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba23a6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba23a6:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x38u, 0x8u);
    if (zf) goto L_ba23ca;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba23c3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba23c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba23cau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba23cau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba23ca:;
    eax = e.sr32(esp + 0x40u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba23d6u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba23d6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba23dfu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba23dfu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba23e6u); CallRet r = e.call(0xb73260u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba23e6u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Geometry_GetVertexStream
    edi = eax;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba23f4u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba23f4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd0c5f8u), 0u, 0u, 0u}};
    edx = e.r32(edi);
    e.w32(eax + 0x8u, x1.u[0]);
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    e.w32(eax + 0xcu, x1.u[0]);
    x1 = X{{e.r32(0xd63ab8u), 0u, 0u, 0u}};
    e.w32(eax + 0x10u, x0.u[0]);
    e.w32(eax + 0x14u, x1.u[0]);
    e.w32(eax + 0x18u, x1.u[0]);
    e.w32(eax + 0x1cu, x0.u[0]);
    e.w32(eax + 0x20u, x1.u[0]);
    eax = e.r32(edx + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xba243cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba243cu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0x30u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbbe8b0 BSP_CloudInstance_Update: 606 lenh exe, ret 0x14
template <int PC, class E> CallRet l_bbe8b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc4e70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x48u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0xbbe8d8u); CallRet r = e.call(0xbbe640u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbe8d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_CloudInstance_EnsureLighting
    edi = e.sr32(ebp + 0x8u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbe8e8;
    ecx = edi;
    { e.retslot(esp - 4, 0xbbe8e8u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbe8e8u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_bbe8e8:;
    s0 = 1.0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbe8f7u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbe8f7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbe904;
    ecx = esi;
    { e.retslot(esp - 4, 0xbbe904u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbe904u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_bbe904:;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(esi + 0x120u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x124u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x128u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    if (!zf) goto L_bbe93b;
    ecx = edi;
    { e.retslot(esp - 4, 0xbbe93bu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbe93bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_bbe93b:;
    s0 = ld(e.rf(edi + 0x120u));
    ecx = esp + 0x30u;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(edi + 0x124u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(edi + 0x128u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x38u, st32(s0));
    { e.retslot(esp - 4, 0xbbe99eu); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbbe99eu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    ecx = e.r32(esi + 0x184u);
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0xbbe9adu); CallRet r = e.call(0xbc3010u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbbe9adu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Raw_LoadF32_2C_00bc3010
    s0 = xsub<PC>(ld(e.srf(esp + 0x14u)), s0);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bbe9cc;
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_bbe9d8;
L_bbe9cc:;
    x1 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x1.u[0]);
L_bbe9d8:;
    s0 = ld(e.srf(esp + 0xcu));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, e.r64f(0xcf0dd8u));
    s0 = xdiv<PC>(s0, e.r64f(0xd20198u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_bbea13;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bbea13;
    e.sw32(esp + 0xcu, x1.u[0]);
    goto L_bbea19;
L_bbea13:;
    e.sw32(esp + 0xcu, x0.u[0]);
L_bbea19:;
    s0 = ld(e.srf(esp + 0xcu));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    s1 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xsub<PC>(s1, s0);
    ecx = esi;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x1c4u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbea44u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbea44u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_bbebc9;
    ebx = esi + 0x1b8u;
    ecx = ebx;
    { e.retslot(esp - 4, 0xbbea65u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbbea65u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    s1 = 0.0;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_bbf175;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbea84;
    ecx = esi;
    { e.retslot(esp - 4, 0xbbea84u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbea84u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_bbea84:;
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(esi + 0x120u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(esi + 0x124u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(esi + 0x128u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x4u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x20u, st32(s0));
    if (!zf) goto L_bbeacf;
    ecx = edi;
    { e.retslot(esp - 4, 0xbbeacfu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbeacfu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_bbeacf:;
    s0 = ld(e.rf(edi + 0x120u));
    ecx = esp + 0x40u;
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(edi + 0x124u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(edi + 0x128u));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x48u, st32(s0));
    { e.retslot(esp - 4, 0xbbeb1au); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbbeb1au, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    ecx = e.r32(esi + 0x184u);
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0xbbeb29u); CallRet r = e.call(0xbc3010u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbbeb29u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Raw_LoadF32_2C_00bc3010
    s0 = xsub<PC>(ld(e.srf(esp + 0x14u)), s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bbeb42;
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_bbeb48;
L_bbeb42:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
L_bbeb48:;
    e.sw32(esp + 0xcu, x0.u[0]);
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xsub<PC>(s0, e.r64f(0xcf0dd8u));
    s0 = xmul<PC>(s0, e.r64f(0xced0e0u));
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_bbeb96;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_bbf175;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_bbf175;
L_bbeb96:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x30u);
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbeba4u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbeba4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(ebx, x0.u[0]);
    e.w32(ebx + 0x4u, x0.u[0]);
    e.w32(ebx + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x54u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_bbebc9:;
    ecx = e.r32(esi + 0x184u);
    { e.retslot(esp - 4, 0xbbebd4u); CallRet r = e.call(0xbc3030u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbebd4u, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedBCBD_ReadDword14_00bc3030
    ecx = eax;
    { e.retslot(esp - 4, 0xbbebdbu); CallRet r = e.call(0xbbce70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbebdbu, 0); edx = r.edx; eax = r.eax; }   // BSP_TaggedLeaf_ReadByte0099_00bbce70
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbed22;
    { u8 A = e.r8(esi + 0x1e8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbed22;
    ecx = e.r32(esi + 0x184u);
    { e.retslot(esp - 4, 0xbbebfbu); CallRet r = e.call(0xbc3030u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbebfbu, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeTaggedBCBD_ReadDword14_00bc3030
    ecx = eax;
    { e.retslot(esp - 4, 0xbbec02u); CallRet r = e.call(0xbbce50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbec02u, 0); edx = r.edx; eax = r.eax; }   // BSP_TaggedLeaf_ReadDword0008_00bbce50
    ebx = eax;
    ecx = ebx;
    { e.retslot(esp - 4, 0xbbec0bu); CallRet r = e.call(0xbbdd60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbec0bu, 0); edx = r.edx; eax = r.eax; }   // BSP_Atmosphere_GetWindDirection
    s0 = ld(e.rf(eax));
    s1 = ld(e.srf(ebp + 0x18u));
    ecx = ebx;
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0xbbec31u); CallRet r = e.call(0xbbdd70u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbbec31u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Atmosphere_GetWindSpeed
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = e.r64f(0xce7630u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x1b8u)));
    e.wf(esi + 0x1b8u, st32(s0));
    s0 = ld(e.rf(esi + 0x1bcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.wf(esi + 0x1bcu, st32(s0));
    s0 = ld(e.rf(esi + 0x1c0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.wf(esi + 0x1c0u, st32(s0));
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbecba;
    ecx = esi;
    { e.retslot(esp - 4, 0xbbecbau); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbecbau, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_bbecba:;
    s0 = ld(e.rf(esi + 0x120u));
    eax = e.r32(esi);
    e.swf(esp + 0x30u, st32(s0));
    edx = e.r32(eax + 0x30u);
    s0 = ld(e.rf(esi + 0x124u));
    ecx = esp + 0x40u;
    e.swf(esp + 0x34u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x128u));
    ecx = esi;
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x4cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbed22u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbed22u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_bbed22:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x5cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbed2cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbed2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbed37u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbed37u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbed3eu); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbed3eu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    edi = e.r32(eax + 0x20u);
    { u32 V = 0xd64608u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbed4fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbed4fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esi + 0x1c8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbed6au); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbed6au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x1cu);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbed90;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbed89u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbed89u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbed90u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbed90u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbed90:;
    { u32 V = 0xcf000cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbed9eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbed9eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esi + 0x1d8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbedb9u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbedb9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbeddc;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbedd5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbedd5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbeddcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbeddcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbeddc:;
    ecx = e.r32(0x1090980u);
    edx = e.r32(0x1090984u);
    eax = e.r32(0x1090988u);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0x1090924u, ecx);
    ecx = e.r32(0x109098cu);
    e.w32(0x1090928u, edx);
    e.w32(0x109092cu, eax);
    e.w32(0x1090930u, ecx);
    x0 = X{{e.r32(esi + 0xacu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_bbee22;
    x0 = x1;
L_bbee22:;
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bbee34;
    e.w32(0x1090930u, x0.u[0]);
    goto L_bbee3c;
L_bbee34:;
    e.w32(0x1090930u, x1.u[0]);
L_bbee3c:;
    { u32 V = 0xd645f4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbee4au); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbee4au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1090924u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbee63u); CallRet r = e.call(0xb18aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbee63u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat4Parameter
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbee86;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbee7fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbee7fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbee86u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbee86u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbee86:;
    { u32 V = 0xd645e0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbee94u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbee94u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1090990u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbeeadu); CallRet r = e.call(0xb18aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbeeadu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat4Parameter
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbeed0;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbeec9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbeec9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbeed0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbeed0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbeed0:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbeedbu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbeedbu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbeee2u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbeee2u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.r32(eax + 0x20u);
    { e.retslot(esp - 4, 0xbbeeeau); CallRet r = e.call(0xb17370u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbeeeau, 0); edx = r.edx; eax = r.eax; }   // 
    ecx = esp + 0x40u;
    esi = eax;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbeef8u); CallRet r = e.call(0xbbcdb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbeef8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CloudManager_GetColour80
    edx = e.r32(eax);
    e.w32(0x1090934u, edx);
    ecx = e.r32(eax + 0x4u);
    e.w32(0x1090938u, ecx);
    edx = e.r32(eax + 0x8u);
    ecx = esp + 0x40u;
    e.w32(0x109093cu, edx);
    eax = e.r32(eax + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0x1090940u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbef26u); CallRet r = e.call(0xbbcd30u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbef26u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CloudManager_GetColour60
    edx = e.r32(eax);
    e.w32(0x1090944u, edx);
    ecx = e.r32(eax + 0x4u);
    e.w32(0x1090948u, ecx);
    edx = e.r32(eax + 0x8u);
    e.w32(0x109094cu, edx);
    eax = e.r32(eax + 0xcu);
    ecx = esi;
    e.w32(0x1090950u, eax);
    { e.retslot(esp - 4, 0xbbef4fu); CallRet r = e.call(0xbbce40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbef4fu, 0); edx = r.edx; eax = r.eax; }   // BSP_TaggedLeaf_ReadDword0094_00bbce40
    x0 = X{{e.r32(eax + 0x1e0u), 0u, 0u, 0u}};
    e.w32(0x1090954u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1e4u), 0u, 0u, 0u}};
    e.w32(0x1090958u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1e8u), 0u, 0u, 0u}};
    { u32 V = 0xd645d4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.w32(0x109095cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbef8du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbef8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1090954u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbefa6u); CallRet r = e.call(0xb18ae0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbefa6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat3Parameter
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbefc9;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbefc2u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbefc2u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbefc9u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbefc9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbefc9:;
    { u32 V = 0xd645c8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbefd7u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbefd7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1090934u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbeff0u); CallRet r = e.call(0xb18aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbeff0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat4Parameter
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbf013;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf00cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf00cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf013u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf013u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbf013:;
    { u32 V = 0xd645bcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbf021u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbf021u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1090944u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbf03au); CallRet r = e.call(0xb18aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbf03au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat4Parameter
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbf05d;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf056u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf056u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf05du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf05du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbf05d:;
    ecx = e.r32(0x1090970u);
    edx = e.r32(0x1090974u);
    eax = e.r32(0x1090978u);
    e.sw32(esp + 0x40u, ecx);
    ecx = e.r32(0x109097cu);
    e.sw32(esp + 0x44u, edx);
    edx = esp + 0x30u;
    e.sw32(esp + 0x4cu, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x4cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbf090u); CallRet r = e.call(0xbbcd70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbf090u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CloudManager_GetColour70
    s0 = ld(e.rf(eax));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x40u)));
    { u32 V = 0xd645a8u; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x44u, st32(s0));
    eax = e.sr32(esp + 0x44u);
    s0 = ld(e.srf(esp + 0x18u));
    e.w32(0x1090960u, eax);
    e.swf(esp + 0x48u, st32(s0));
    ecx = e.sr32(esp + 0x48u);
    s0 = ld(e.srf(esp + 0x14u));
    e.w32(0x1090964u, ecx);
    e.swf(esp + 0x4cu, st32(s0));
    edx = e.sr32(esp + 0x4cu);
    s0 = ld(e.srf(esp + 0x10u));
    ecx = esp + 0x28u;
    e.swf(esp + 0x50u, st32(s0));
    eax = e.sr32(esp + 0x50u);
    e.w32(0x1090968u, edx);
    e.w32(0x109096cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbf10fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xbbf10fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1090960u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x64u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbf128u); CallRet r = e.call(0xb18aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbf128u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat4Parameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, ebx);
    if (zf) goto L_bbf14b;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf144u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf144u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf14bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf14bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbf14b:;
    ecx = e.r32(0xf8d39cu);
    { e.retslot(esp - 4, 0xbbf156u); CallRet r = e.call(0xb0d140u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbf156u, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeShadowTextureOwner_GetMapTexture
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbf160u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbf160u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = e.r32(0xf8d39cu);
    { e.retslot(esp - 4, 0xbbf16bu); CallRet r = e.call(0xb0d130u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbf16bu, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureOwner_GetTexture
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbf175u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbf175u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
L_bbf175:;
    ecx = e.sr32(esp + 0x54u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xbc1f30 BSP_Waterdrops_DestructBody: 59 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bc1f30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc50a6u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0x8u, edi);
    e.w32(edi, 0xd64760u);
    eax = e.r32(0x10909b8u);
    eax = (u32)(eax - e.r32(edi + 0x190u));
    ecx = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)(((zf||sf!=of)) ? 1 : 0);
    e.sw32(esp + 0x14u, 0x1u);
    ecx = (u32)(ecx - 0x1u);
    ecx = (u32)(ecx & eax);
    e.w32(0x10909b8u, ecx);
    esi = e.r32(edi + 0x1c8u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc1fa3;
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc1f8du); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc1f8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc1f99;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0xbc1f99u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc1f99u, 0); eax = r.eax; edx = r.edx; }   // 
L_bc1f99:;
    e.w32(edi + 0x1c8u, 0x0u);
L_bc1fa3:;
    { u32 A = e.r32(edi + 0x18cu), B = (u32)(0x0u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = edi + 0x184u;
    e.sw8(esp + 0x14u, 0x0u);
    if ((sf==of)) goto L_bc1fc0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc1fc0u); CallRet r = e.call(0xbc1860u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc1fc0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WaterdropVector_Reserve
L_bc1fc0:;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_bc1fd0;
L_bc1fc6:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0xffffffffu));
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_bc1fc6; }
L_bc1fd0:;
    e.w32(esi + 0x4u, 0x0u);
    esi = e.r32(esi);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc1fdfu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc1fdfu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ecx = edi;
    e.sw32(esp + 0x14u, 0xffffffffu);
    { e.retslot(esp - 4, 0xbc1ff1u); CallRet r = e.call(0xb750c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc1ff1u, 0); eax = r.eax; edx = r.edx; }   // BSP_Model_Destroy
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb83f30 BSP_Camera_RenderToFrameTargets_Provisional: 564 lenh exe, ret 0x10
template <int PC, class E> CallRet l_b83f30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc23e9u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1a8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(ebp + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    ecx = ebx;
    esi = edx;
    e.sw32(esp + 0xb0u, edi);
    { e.retslot(esp - 4, 0xb83f69u); CallRet r = e.call(0xb6fde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb83f69u, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { e.retslot(esp - 4, 0xb83f70u); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb83f70u, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    eax = e.r32(eax);
    ecx = ebx;
    e.sw32(esp + 0x40u, eax);
    { e.retslot(esp - 4, 0xb83f7du); CallRet r = e.call(0xb6fde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb83f7du, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { e.retslot(esp - 4, 0xb83f84u); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb83f84u, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    s0 = ld(e.rf(esi));
    s0 = xsub<PC>(s0, ld(e.rf(edi)));
    ecx = e.r32(eax + 0x4u);
    s1 = e.r64f(0xd5d410u);
    e.sw32(esp + 0x6cu, ecx);
    s0 = xdiv<PC>(s0, s1);
    ecx = ebx;
    s2 = ld(e.srf(ebp + 0x8u));
    e.sw16(esp + 0x1eu, cw);
    s3 = s2;
    eax = (u32)e.sr16(esp + 0x1eu);
    s0 = xmul<PC>(s0, s3);
    eax = (u32)(eax | 0xc00u);
    { double T = s2; s2 = s0; s0 = T; }
    e.sw32(esp + 0x2cu, eax);
    cw = e.sr16(esp + 0x2cu);
    e.sw64(esp + 0x88u, (u64)fist64rc(s2, cw));
    edx = e.sr32(esp + 0x88u);
    e.sw32(esp + 0x5cu, edx);
    cw = e.sr16(esp + 0x1eu);
    s2 = ld(e.rf(esi + 0x4u));
    s2 = xsub<PC>(s2, ld(e.rf(edi + 0x4u)));
    e.sw16(esp + 0x1eu, cw);
    s1 = xdiv<PC>(s2, s1);
    eax = (u32)e.sr16(esp + 0x1eu);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x2cu, eax);
    s0 = xmul<PC>(s0, s1);
    cw = e.sr16(esp + 0x2cu);
    e.sw64(esp + 0x88u, (u64)fist64rc(s0, cw));
    eax = e.sr32(esp + 0x88u);
    e.sw32(esp + 0x3cu, eax);
    cw = e.sr16(esp + 0x1eu);
    { e.retslot(esp - 4, 0xb84009u); CallRet r = e.call(0xb6db60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb84009u, 0); edx = r.edx; eax = r.eax; }   // BSP_Node_GetLocalMatrix
    x0 = X{{e.r32(ebx + 0x1c4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x9cu, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x1d4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x74u, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x1d8u), 0u, 0u, 0u}};
    esi = eax;
    ecx = 0x10u;
    edi = esp + 0x140u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.r32(ebx + 0x184u);
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x1c8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x98u, x0.u[0]);
    { e.retslot(esp - 4, 0xb84062u); CallRet r = e.call(0xb84ca0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb84062u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar68_X87
    e.swf(esp + 0x94u, st32(s0));
    ecx = e.r32(ebx + 0x184u);
    { e.retslot(esp - 4, 0xb84074u); CallRet r = e.call(0xb84ce0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xb84074u, 0); edx = r.edx; s0 = r.st0; }   // BSP_FogOwner_LoadScalar78_X87
    e.swf(esp + 0x88u, st32(s0));
    ecx = ebx;
    { e.retslot(esp - 4, 0xb84082u); CallRet r = e.call(0xb6fde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb84082u, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { e.retslot(esp - 4, 0xb84089u); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb84089u, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    ecx = e.r32(eax);
    e.sw32(esp + 0x30u, ecx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xb84096u); CallRet r = e.call(0xb6fde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb84096u, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { e.retslot(esp - 4, 0xb8409du); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8409du, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x28u, edx);
    ecx = e.r32(ebx + 0x184u);
    s0 = 0.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb840b5u); CallRet r = e.call(0xb84d00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb840b5u, 1); edx = r.edx; esp += 4; }   // BSP_SystemFogOwner_SetScalar68
    s0 = 0.0;
    ecx = e.r32(ebx + 0x184u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb840c6u); CallRet r = e.call(0xb84d40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb840c6u, 1); edx = r.edx; esp += 4; }   // BSP_SystemFogOwner_SetScalar78
    s0 = (double)(i32)e.sr32(esp + 0x40u);
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_b840d8;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b840d8:;
    esi = e.sr32(esp + 0x5cu);
    e.swf(esp + 0x60u, st32(s0));
    ecx = esi;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x48u, ecx);
    s0 = (double)(i32)e.sr32(esp + 0x48u);
    if ((sf==of)) goto L_b840f4;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b840f4:;
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x60u)));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb8410bu); CallRet r = e.call(0xbfa7b0u, ecx, A, 2, RET_ST0, edx); e.popchk(0xb8410bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // LIBCRT_unmatched_00bfa7b0
    e.sw16(esp + 0x26u, cw);
    e.swf(esp + 0x2cu, st32(s0));
    eax = (u32)e.sr16(esp + 0x26u);
    s0 = ld(e.srf(esp + 0x2cu));
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x2cu, eax);
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    cw = e.sr16(esp + 0x2cu);
    e.sw64(esp + 0x50u, (u64)fist64rc(s0, cw));
    edx = e.sr32(esp + 0x50u);
    e.sw32(esp + 0x2cu, edx);
    cw = e.sr16(esp + 0x26u);
    s0 = (double)(i32)e.sr32(esp + 0x44u);
    if ((sf==of)) goto L_b8414b;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b8414b:;
    ecx = e.sr32(esp + 0x74u);
    e.swf(esp + 0x84u, st32(s0));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    s0 = (double)(i32)e.sr32(esp + 0x74u);
    if ((sf==of)) goto L_b84164;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_b84164:;
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x84u));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb84183u); CallRet r = e.call(0xbfa7b0u, ecx, A, 2, RET_ST0, edx); e.popchk(0xb84183u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // LIBCRT_unmatched_00bfa7b0
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    esp = (u32)(esp + 0x8u);
    e.sw16(esp + 0x1eu, cw);
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    eax = (u32)e.sr16(esp + 0x22u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x24u, eax);
    cw = e.sr16(esp + 0x24u);
    e.sw64(esp + 0x4cu, (u64)fist64rc(s0, cw));
    edx = e.sr32(esp + 0x4cu);
    eax = e.r32(ebx + 0x188u);
    e.sw32(esp + 0x88u, edx);
    cw = e.sr16(esp + 0x22u);
    e.sw32(esp + 0x4cu, eax);
    s0 = ld(e.srf(ebp + 0x8u));
    s0 = xdiv<PC>(e.r64f(0xd5d410u), s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x7cu, st32(s0));
    e.swf(esp + 0x6cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb841e3u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb841e3u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x78u)));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = e.r64f(0xd7a308u);
    ecx = esp + 0xe8u;
    s2 = s1;
    e.sw32(esp + 0xecu, x0.u[0]);
    s0 = xdiv<PC>(s2, s0);
    e.sw32(esp + 0xf0u, x0.u[0]);
    e.sw32(esp + 0xf4u, x0.u[0]);
    e.sw32(esp + 0xf8u, x0.u[0]);
    e.sw32(esp + 0x100u, x0.u[0]);
    e.sw32(esp + 0x104u, x0.u[0]);
    e.sw32(esp + 0x108u, x0.u[0]);
    e.sw32(esp + 0x10cu, x0.u[0]);
    e.sw32(esp + 0x114u, x0.u[0]);
    e.sw32(esp + 0x118u, x0.u[0]);
    e.sw32(esp + 0x11cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x128u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x6cu)));
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0xecu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x100u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x78u));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    s3 = 1.0;
    s1 = xdiv<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x114u, st32(s2));
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x124u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb842cdu); CallRet r = e.call(0xb6fd60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb842cdu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetProjectionMatrix
    eax = e.sr32(ebp + 0x14u);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b842e6;
    e.sw32(esp + 0x54u, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb842e4u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb842e4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_b8434b;
L_b842e6:;
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb842edu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb842edu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x34u, eax);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1bcu, edi);
    if (zf) goto L_b84308;
    ecx = eax;
    { e.retslot(esp - 4, 0xb84306u); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb84306u, 0); edx = r.edx; eax = r.eax; }   // BSP_FrameTargets_Construct
    edi = eax;
L_b84308:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x128u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1c0u, 0xffffffffu);
    e.sw32(esp + 0x58u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb84329u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb84329u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb84333u); CallRet r = e.call(0xb1fab0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb84333u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrameTargets_SetColorSurface
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x12cu);
    { e.retslot(esp - 4, 0xb84343u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb84343u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8434bu); CallRet r = e.call(0xb1fb00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8434bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FrameTargets_SetDepthSurface
L_b8434b:;
    edi = e.r32(0xf8d394u);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x2cu);
    ecx = edi;
    { e.retslot(esp - 4, 0xb8435au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8435au, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x1eu, (u8)eax);
    if (zf) goto L_b8436b;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xb8436bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8436bu, 0); eax = r.eax; edx = r.edx; }   // 
L_b8436b:;
    ecx = e.sr32(esp + 0x3cu);
    eax = esi;
    edx = 0u;
L_b84373:;
    { u32 A = eax, B = (u32)(0x1000u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_b84382;
    { u32 A = ecx, B = (u32)(0x1000u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_b8438b;
L_b84382:;
    edx = (u32)(edx + 0x1u);
    { u32 A = eax; u32 R = A >> 1; eax = R; }
    { u32 A = ecx; u32 R = A >> 1; ecx = R; }
    e.tick(); goto L_b84373;
L_b8438b:;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = e.sr32(ebp + 0x10u); esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x88u, edx);
    edx = e.r32(edi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x84u);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb843a5u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xb843a5u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.sr32(esp + 0x28u);
    edx = e.r32(edi);
    edx = e.r32(edx + 0x84u);
    e.sw32(esp + 0x70u, eax);
    eax = e.sr32(ebp + 0x10u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0x38u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb843c5u); CallRet r = e.call(edx, ecx, A, 4, RET_EAX, edx); e.popchk(0xb843c5u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = 0u;
    { u32 A = e.sr32(esp + 0x70u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    e.sw32(esp + 0x20u, esi);
    if (!zf) goto L_b843ec;
    eax = 0u;
    ecx = e.sr32(esp + 0x1b4u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_b843ec:;
    { u32 A = e.sr32(esp + 0x24u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x58u, ecx);
    if ((cf||zf)) goto L_b846cb;
    s0 = e.r64f(0xd7a280u);
    e.sw32(esp + 0x30u, ecx);
L_b84404:;
    { u32 A = e.sr32(esp + 0x84u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x64u, ecx);
    if ((cf||zf)) goto L_b846ac;
    s1 = (double)(i32)e.sr32(esp + 0x58u);
    e.sw32(esp + 0x38u, ecx);
    s2 = ld(e.srf(esp + 0x60u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s2 = xmul<PC>(s2, s0);
    s1 = xadd<PC>(s1, s2);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x78u)));
    e.sw64f(esp + 0x128u, s1);
    s1 = ld(e.srf(esp + 0x7cu));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x68u)));
    e.sw64f(esp + 0x130u, s1);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.sw64f(esp + 0x138u, s0);
L_b8444e:;
    eax = e.sr32(esp + 0xb0u);
    s0 = ld(e.rf(eax));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, e.sr64f(esp + 0x128u));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0xc4u, x0.u[0]);
    e.sw32(esp + 0xc8u, x0.u[0]);
    e.swf(esp + 0x28u, st32(s0));
    e.sw32(esp + 0xd4u, x0.u[0]);
    s0 = (double)(i32)e.sr32(esp + 0x64u);
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    ecx = esp + 0xd0u;
    edx = esp + 0xdcu;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.sw32(esp + 0xdcu, x0.u[0]);
    x0 = X{{e.r32(0xce3d64u), 0u, 0u, 0u}};
    e.sw32(esp + 0xccu, x1.u[0]);
    s0 = xadd<PC>(s0, e.sr64f(esp + 0x138u));
    e.sw32(esp + 0xe0u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x68u)));
    s0 = xsub<PC>(e.sr64f(esp + 0x130u), s0);
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x4u)));
    eax = esp + 0xc4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x3cu, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x34u));
    ecx = ebx;
    e.swf(esp + 0xdcu, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0xe4u, st32(s0));
    e.swf(esp + 0xf0u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb8450eu); CallRet r = e.call(0xb70200u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb8450eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Camera_SetEyeAndTarget
    eax = e.r32(edi);
    edx = e.r32(eax + 0xcu);
    ecx = edi;
    { e.retslot(esp - 4, 0xb84517u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb84517u, 0); eax = r.eax; edx = r.edx; }   // 
    esp = (u32)(esp - 0x8u);
    esi = esp;
    e.sw32(esp + 0x3cu, esp);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(esi, 0x0u);
    e.w32(esi + 0x4u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb84538u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb84538u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b84553;
    esi = e.r32(esi);
    esi = (u32)(esi + 0x1u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9a38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb84550u); CallRet r = e.call(0xbf7680u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb84550u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_b84553:;
    esi = e.r32(ebx + 0xa4u);
    e.sw32(esp + 0x1c4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb84569u); CallRet r = e.call(0x4c11f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb84569u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = e.sr32(esp + 0x5cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x1d0u, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0xb84582u); CallRet r = e.call(0xb1f4d0u, ecx, A, 5, RET_EAX, edx); e.popchk(0xb84582u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_RenderCommandQueue_SubmitScene
    edx = e.r32(edi);
    eax = e.r32(edx + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xb8458bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8458bu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(ebp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_b8459b;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb84599u); CallRet r = e.call(0xb1f6d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb84599u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_FrameTargets_GetColorSurface
    goto L_b845ab;
L_b8459b:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x128u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb845abu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb845abu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b845ab:;
    edx = e.sr32(esp + 0x40u);
    ecx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x28u, eax);
    eax = ecx + edx;
    edx = e.sr32(esp + 0x5cu);
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0xa8u, eax);
    if (cf) goto L_b845d0;
    e.sw32(esp + 0xa8u, edx);
L_b845d0:;
    edx = e.sr32(esp + 0x38u);
    eax = e.sr32(esp + 0x6cu);
    esi = e.sr32(esp + 0x3cu);
    eax = (u32)(eax + edx);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, eax);
    if (!cf) goto L_b845e8;
    esi = eax;
L_b845e8:;
    eax = ecx;
    ecx = e.sr32(esp + 0x80u);
    { u32 A = e.sr32(esp + 0xa8u); e.sw32(esp + 0xa8u, A >> (ecx & 31)); }
    { u32 A = eax; eax = A >> (ecx & 31); }
    { u32 A = edx; edx = A >> (ecx & 31); }
    { u32 A = esi; esi = A >> (ecx & 31); }
    ecx = e.sr32(esp + 0x5cu);
    e.sw32(esp + 0xa0u, eax);
    eax = e.sr32(esp + 0x40u);
    e.sw32(esp + 0xa4u, edx);
    edx = 0u;
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0xacu, esi);
    e.sw32(esp + 0xb4u, edx);
    e.sw32(esp + 0xbcu, eax);
    if (cf) goto L_b84636;
    e.sw32(esp + 0xbcu, ecx);
L_b84636:;
    eax = e.sr32(esp + 0x6cu);
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0xb8u, edx);
    e.sw32(esp + 0xc0u, eax);
    if (cf) goto L_b84657;
    e.sw32(esp + 0xc0u, ecx);
L_b84657:;
    esi = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x28u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb84668u); CallRet r = e.call(0xb1ff70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb84668u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_D3D9Renderer_GetRenderTargetData
    ecx = e.sr32(esp + 0x70u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0xa0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xb8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb84684u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb84684u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.sr32(esp + 0x64u);
    ecx = e.sr32(esp + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x84u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x64u, eax);
    e.sw32(esp + 0x38u, ecx);
    if (cf) { e.tick(); goto L_b8444e; }
    s0 = e.r64f(0xd7a280u);
    ecx = 0u;
L_b846ac:;
    eax = e.sr32(esp + 0x58u);
    edx = e.sr32(esp + 0x40u);
    e.sw32(esp + 0x30u, (u32)(e.sr32(esp + 0x30u) + edx));
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x24u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x58u, eax);
    if (cf) { e.tick(); goto L_b84404; }
L_b846cb:;
    { u8 A = e.sr8(esp + 0x1eu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b846dd;
    eax = e.r32(edi);
    edx = e.r32(eax + 0xcu);
    ecx = edi;
    { e.retslot(esp - 4, 0xb846dbu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb846dbu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = 0u;
L_b846dd:;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b846ee;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb846ecu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb846ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = 0u;
L_b846ee:;
    edi = e.sr32(esp + 0x54u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b8470c;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb84700u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb84700u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b8470c;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xb8470cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8470cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b8470c:;
    edx = e.r32(ebx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x140u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8471du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8471du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.srf(esp + 0x9cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8472fu); CallRet r = e.call(0xb6fbb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8472fu, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetFieldOfView
    s0 = ld(e.srf(esp + 0x74u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8473eu); CallRet r = e.call(0xb6fbf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8473eu, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetNearPlane
    s0 = ld(e.srf(esp + 0x2cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8474du); CallRet r = e.call(0xb6fc10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8474du, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetFarPlane
    s0 = ld(e.srf(esp + 0x98u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8475fu); CallRet r = e.call(0xb6fbd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8475fu, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetAspectRatio
    eax = e.sr32(esp + 0x48u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb8476bu); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb8476bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    s0 = ld(e.srf(esp + 0x94u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebx + 0x184u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb84781u); CallRet r = e.call(0xb84d00u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb84781u, 1); edx = r.edx; esp += 4; }   // BSP_SystemFogOwner_SetScalar68
    s0 = ld(e.srf(esp + 0x88u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(ebx + 0x184u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb84797u); CallRet r = e.call(0xb84d40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb84797u, 1); edx = r.edx; esp += 4; }   // BSP_SystemFogOwner_SetScalar78
    ecx = e.sr32(esp + 0x1b4u);
    eax = e.sr32(esp + 0x70u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xbc0d40 BSP_LightningStorm_Construct: 328 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bc0d40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5078u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x44u);
    x0 = X{{e.r32(0xd7a2f0u), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.w32(edi, x0.u[0]);
    x0 = X{{e.r32(0xd64740u), 0u, 0u, 0u}};
    ebx = 0u;
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x1cu, edi);
    e.w32(edi + 0x4u, x0.u[0]);
    e.sw32(esp + 0x28u, ebx);
    e.sw32(esp + 0x2cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0d92u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0d92u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc0db0;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6472cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0dadu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0dadu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc0db0:;
    ecx = esp + 0x20u;
    e.sw32(esp + 0x5cu, ebx);
    { e.retslot(esp - 4, 0xbc0dbdu); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc0dbdu, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = eax;
    e.sw32(esp + 0x10u, ebp);
    e.sw32(esp + 0x5cu, 0xffffffffu);
    if (zf) goto L_bc0dea;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0de3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0de3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0deau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0deau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0dea:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0dffu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0dffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc0e1d;
    edx = e.sr32(esp + 0x18u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64718u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0e1au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0e1au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc0e1d:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x64u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x64u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0e38u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0e38u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = eax;
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0xffffffffu);
    if (zf) goto L_bc0e61;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0e5au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0e5au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0e61u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0e61u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0e61:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0e6au); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0e6au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc0e84;
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc0e78u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc0e78u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc0e84;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xbc0e84u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc0e84u, 0); eax = r.eax; edx = r.edx; }   // 
L_bc0e84:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0e99u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0e99u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc0eb7;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6470cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0eb4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0eb4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc0eb7:;
    { u32 V = 0x10909b4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x64u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0ed0u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0ed0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0xffffffffu);
    if (zf) goto L_bc0ef7;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0ef0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0ef0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0ef7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0ef7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0ef7:;
    esi = 0u;
    edi = (u32)(edi + 0x24u);
    goto L_bc0f02;
L_bc0f00:;
    ebx = 0u;
L_bc0f02:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x5u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x34u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0f17u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0f17u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc0f35;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64704u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0f32u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0f32u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc0f35:;
    ebx = esi + 0x1u;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw32(esp + 0x60u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc0f4au); CallRet r = e.call(0x4260b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc0f4au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_FromInt
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = 0xd646e8u;
    ecx = esp + 0x3cu;
    e.sw8(esp + 0x60u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc0f5eu); CallRet r = e.call(0x43c130u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc0f5eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_ConstructPrefixedHeader
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x64u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0f74u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0f74u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    esi = eax;
    e.sw8(esp + 0x5cu, 0x6u);
    { e.retslot(esp - 4, 0xbc0f80u); CallRet r = e.call(0x4c1400u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc0f80u, 0); eax = r.eax; edx = r.edx; }   // BSP_ResourceManager_GetSingleton
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc0f88u); CallRet r = e.call(0xb80d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc0f88u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeResourceManager_LoadDefaultFactory
    ebp = eax;
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x5u);
    if (zf) goto L_bc0fae;
    ecx = e.sr32(esp + 0x30u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0fa7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0fa7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0faeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0faeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0fae:;
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x4u);
    if (zf) goto L_bc0fd2;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0fcbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0fcbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0fd2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0fd2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0fd2:;
    ecx = e.sr32(esp + 0x44u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5cu, 0x3u);
    if (zf) goto L_bc0ff6;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0fefu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0fefu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0ff6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0ff6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0ff6:;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x5cu, 0xffffffffu);
    if (zf) goto L_bc101d;
    edx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc1016u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc1016u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc101du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc101du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc101d:;
    s0 = 1.0;
    eax = e.r32(ebp);
    edx = e.r32(eax + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc102fu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc102fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = eax;
    e.w32(edi - 0x1cu, esi);
    eax = e.r32(esi + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc1045;
    ecx = e.r32(esi + 0x18u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_bc104a;
L_bc1045:;
    { e.retslot(esp - 4, 0xbc104au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc104au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bc104a:;
    edx = e.r32(esi + 0x14u);
    ecx = e.r32(edx);
    eax = e.sr32(esp + 0x64u);
    e.w32(edi, ecx);
    edx = e.r32(eax + 0xa4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc1061u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc1061u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3930u), 0u, 0u, 0u}};
    ecx = e.r32(edi);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x1.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x30u);
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc108cu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc108cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc109cu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc109cu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc10a3u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc10a3u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc10aau); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc10aau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    s0 = 0.0;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc10b9u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc10b9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    edx = ebp + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc10c3u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc10c3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc10d0;
    eax = e.r32(ebp);
    edx = e.r32(eax);
    ecx = ebp;
    { e.retslot(esp - 4, 0xbc10d0u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc10d0u, 0); eax = r.eax; edx = r.edx; }   // 
L_bc10d0:;
    esi = ebx;
    edi = (u32)(edi + 0x4u);
    { u32 A = esi, B = (u32)(0x7u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bc0f00; }
    esi = e.sr32(esp + 0x10u);
    edi = 0u;
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc10fe;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc10f2u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc10f2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc10fe;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xbc10feu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc10feu, 0); eax = r.eax; edx = r.edx; }   // 
L_bc10fe:;
    esi = e.sr32(esp + 0x14u);
    s0 = ld(e.rf(esi + 0x4u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc1118u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc1118u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x40u, st32(s0));
    x0 = X{{e.r32(0xd7a240u), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x54u);
    e.w32(esi + 0x48u, edi);
    e.w32(esi + 0x4cu, edi);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x44u, x0.u[0]);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x50u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbc7fa0 BSP_LightningSegmentVector_Reserve: 68 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bc7fa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = ecx;
    if ((sf==of)) goto L_bc7fb2;
    edi = 0x1u;
L_bc7fb2:;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_bc804f;
    eax = edi + edi * 2;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7fc8u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7fc8u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebp = eax;
    if ((zf||sf!=of)) goto L_bc803e;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0xffffffe4u;
    ecx = ebp + 0x1cu;
    ebx = (u32)(ebx - ebp);
L_bc7fe0:;
    eax = ecx - 0x1cu;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc8032;
    eax = ebx + ecx;
    eax = (u32)(eax + e.r32(esi));
    s0 = ld(e.rf(eax));
    e.wf(ecx - 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ecx - 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx - 0x14u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.wf(ecx - 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.wf(ecx - 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(ecx - 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.wf(ecx - 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x1cu));
    e.wf(ecx, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x24u));
    e.wf(ecx + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(ecx + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(ecx + 0x10u, st32(s0));
L_bc8032:;
    edx = (u32)(edx + 0x1u);
    ecx = (u32)(ecx + 0x30u);
    { u32 A = edx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bc7fe0; }
    ebx = e.sr32(esp); esp += 4;
L_bc803e:;
    ecx = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc8046u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc8046u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi, ebp);
    e.w32(esi + 0x8u, edi);
    ebp = e.sr32(esp); esp += 4;
L_bc804f:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xba7530 BSP_OceanHeightGenerator_InitializePasses: 1903 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ba7530(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{}, x5{}, x6{}, x7{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc3caau; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba755bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba755bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebx);
    if (zf) goto L_ba7595;
    { u32 V = 0xd63f70u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba757au); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba757au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x48u, 0x1u);
    e.sw32(esp + 0x14u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7593u); CallRet r = e.call(0xb724e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7593u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeScene_Construct
    goto L_ba7597;
L_ba7595:;
    eax = 0u;
L_ba7597:;
    ebp = (u32)(ebp | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x30u, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba75cc;
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffeu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba75cc;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba75c5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba75c5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba75ccu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba75ccu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba75cc:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xba75d6u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba75d6u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x24u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x3u);
    if (zf) goto L_ba760e;
    { u32 V = 0xd63f5cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba75f6u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba75f6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x2u));
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x48u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba760cu); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba760cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_ba7610;
L_ba760e:;
    eax = 0u;
L_ba7610:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x34u, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7642;
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffdu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7642;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba763bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba763bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7642u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7642u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7642:;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba764bu); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba764bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    ecx = e.r32(esi + 0x34u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7654u); CallRet r = e.call(0xb6fdf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7654u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetRenderModeAndMask
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba765bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba765bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x6u);
    if (zf) goto L_ba7679;
    ecx = eax;
    { e.retslot(esp - 4, 0xba7675u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7675u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    edi = eax;
    goto L_ba767b;
L_ba7679:;
    edi = 0u;
L_ba767b:;
    eax = e.r32(0xe14454u);
    ecx = eax;
    eax = eax * e.sr32(esp + 0x4cu);
    ecx = ecx * e.sr32(esp + 0x50u);
    edx = esp + 0x2cu;
    e.sw32(esp + 0x30u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x48u, ebp);
    e.sw32(esp + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba76a4u); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba76a4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    ecx = e.r32(esi + 0x34u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba76adu); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba76adu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba76c7;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba76bbu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba76bbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba76c7;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba76c7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba76c7u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba76c7:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba76dcu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba76dcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba76fa;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5ef48u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba76f7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba76f7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba76fa:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x48u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7714u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7714u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebp = eax;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba773d;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7736u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7736u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba773du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba773du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba773d:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x5cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba774fu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xba774fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edi = eax;
    eax = ebp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba775bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba775bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7768;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xba7768u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7768u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7768:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7774u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7774u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    x2 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    x3 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x1.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax, ecx);
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0xcu, edx);
    e.sw32(esp + 0x2cu, x1.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x18u, ecx);
    e.sw32(esp + 0x30u, x0.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x1cu, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x20u, ecx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x24u, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x30u, ecx);
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x34u, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x38u, ecx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x3cu, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x48u, ecx);
    e.sw32(esp + 0x30u, x0.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x4cu, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x50u, ecx);
    e.w32(eax + 0x54u, edx);
    e.w32(eax + 0x10u, x3.u[0]);
    e.w32(eax + 0x14u, x0.u[0]);
    e.w32(eax + 0x28u, x3.u[0]);
    e.w32(eax + 0x2cu, x3.u[0]);
    e.w32(eax + 0x40u, x0.u[0]);
    e.w32(eax + 0x44u, x0.u[0]);
    e.w32(eax + 0x58u, x0.u[0]);
    e.w32(eax + 0x5cu, x3.u[0]);
    eax = e.r32(edi);
    edx = e.r32(eax + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xba788fu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba788fu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = 0xbcu;
    { e.retslot(esp - 4, 0xba7899u); CallRet r = e.call(0xb73b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7899u, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_AllocationContextEntry
    e.sw32(esp + 0x24u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x8u);
    if (zf) goto L_ba78b2;
    ecx = eax;
    { e.retslot(esp - 4, 0xba78b0u); CallRet r = e.call(0xb73d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba78b0u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_Construct
    goto L_ba78b4;
L_ba78b2:;
    eax = 0u;
L_ba78b4:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x4cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba78c8u); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba78c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba78d2u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba78d2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba78de;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba78deu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba78deu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba78de:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba78f3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba78f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7911;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63f44u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba790eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba790eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7911:;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x44u, 0x9u);
    { e.retslot(esp - 4, 0xba7922u); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7922u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x3cu, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7948;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7941u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7941u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7948u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7948u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7948:;
    ecx = e.r32(esi + 0x3cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7952u); CallRet r = e.call(0xb18a40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7952u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetParameterOwner
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7967u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7967u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7985;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7982u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7982u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7985:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xc0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.sw32(esp + 0x50u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba79a3u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba79a3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba79c6;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba79bfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba79bfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba79c6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba79c6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba79c6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba79dbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba79dbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba79f9;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba79f6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba79f6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba79f9:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xd0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.sw32(esp + 0x50u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7a17u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7a17u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7a3a;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7a33u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7a33u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7a3au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7a3au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7a3a:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7a4fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7a4fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7a6d;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd639fcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7a6au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7a6au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7a6d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xe0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.sw32(esp + 0x50u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7a8bu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7a8bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7aae;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7aa7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7aa7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7aaeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7aaeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7aae:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7ac3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7ac3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7ae1;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd639f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7adeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7adeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7ae1:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esi + 0xf0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.sw32(esp + 0x50u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7affu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7affu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7b22;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7b1bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7b1bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7b22u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7b22u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7b22:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7b37u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7b37u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7b55;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63f38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7b52u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7b52u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7b55:;
    eax = esi + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.sw32(esp + 0x4cu, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7b71u); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7b71u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7b94;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7b8du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7b8du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7b94u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7b94u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7b94:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7ba9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7ba9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7bc7;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd639e4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7bc4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7bc4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7bc7:;
    eax = esi + 0x100u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.sw32(esp + 0x4cu, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7be3u); CallRet r = e.call(0xb18ae0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7be3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat3Parameter
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7c06;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7bffu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7bffu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7c06u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7c06u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7c06:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7c1bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7c1bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7c39;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63f30u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7c36u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7c36u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7c39:;
    eax = esi + 0x10cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x3cu);
    e.sw32(esp + 0x4cu, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7c55u); CallRet r = e.call(0xb18ae0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7c55u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat3Parameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7c78;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7c71u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7c71u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7c78u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7c78u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7c78:;
    { e.retslot(esp - 4, 0xba7c7du); CallRet r = e.call(0x533fa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7c7du, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Create
    edi = eax;
    e.w32(edi + 0x8u, 0x5u);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, 0x4u);
    e.w32(edi + 0x14u, ebx);
    e.w32(edi + 0x18u, 0x2u);
    edx = e.r32(esi + 0x3cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7ca5u); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7ca5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    ebp = e.sr32(esp + 0x14u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7cb1u); CallRet r = e.call(0xb865a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7cb1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_RebuildVertexLayout
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7cb9u); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7cb9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    ecx = 0x184u;
    { e.retslot(esp - 4, 0xba7cc3u); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7cc3u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    ebp = eax;
    e.sw32(esp + 0x24u, ebp);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x11u);
    if (zf) goto L_ba7cfb;
    { u32 V = 0xd63f1cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7ce3u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba7ce3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x4u));
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x48u, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7cf9u); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7cf9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    goto L_ba7cfd;
L_ba7cfb:;
    eax = 0u;
L_ba7cfd:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x38u, eax);
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba7d33;
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffffbu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7d33;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7d2cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7d2cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7d33u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7d33u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7d33:;
    s0 = ld(e.rf(0xd7a260u));
    ebp = e.sr32(esp + 0x14u);
    ecx = e.r32(esi + 0x38u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.swf(esp, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xba7d51u); CallRet r = e.call(0xb75170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xba7d51u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GeneratedModel_SetGeometry
    ecx = e.r32(esi + 0x30u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x38u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7d5du); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7d5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7d67u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba7d67u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7d73;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7d73u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7d73u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7d73:;
    eax = ebp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7d7du); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba7d7du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7d8a;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xba7d8au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7d8au, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7d8a:;
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7d91u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7d91u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x14u);
    if (zf) goto L_ba7dcc;
    { u32 V = 0xd63f08u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7db4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba7db4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x8u));
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x48u, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7dcau); CallRet r = e.call(0xb724e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7dcau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeScene_Construct
    goto L_ba7dce;
L_ba7dcc:;
    eax = 0u;
L_ba7dce:;
    ebp = (u32)(ebp | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x1cu, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7e03;
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffff7u));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7e03;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7dfcu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7dfcu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7e03u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7e03u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7e03:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xba7e0du); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7e0du, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x24u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x17u);
    if (zf) goto L_ba7e45;
    { u32 V = 0xd63ef0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7e2du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba7e2du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x10u));
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x48u, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7e43u); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7e43u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_ba7e47;
L_ba7e45:;
    eax = 0u;
L_ba7e47:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x24u, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba7e79;
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffefu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7e79;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7e72u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7e72u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7e79u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7e79u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7e79:;
    ecx = e.r32(esi + 0x24u);
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7e83u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7e83u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7e8au); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7e8au, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x1au);
    if (zf) goto L_ba7ea8;
    ecx = eax;
    { e.retslot(esp - 4, 0xba7ea4u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7ea4u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    edi = eax;
    goto L_ba7eaa;
L_ba7ea8:;
    edi = 0u;
L_ba7eaa:;
    eax = e.r32(0xe14454u);
    ecx = eax;
    eax = eax * e.sr32(esp + 0x4cu);
    ecx = ecx * e.sr32(esp + 0x50u);
    e.sw32(esp + 0x2cu, eax);
    eax = esp + 0x2cu;
    e.sw32(esp + 0x30u, ecx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x48u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7ed3u); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7ed3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    ecx = e.r32(esi + 0x24u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7edcu); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7edcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7ef6;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7eeau); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba7eeau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7ef6;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7ef6u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7ef6u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7ef6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba7f0bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba7f0bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7f29;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5ef20u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7f26u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7f26u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba7f29:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x48u, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7f43u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7f43u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebp = eax;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba7f6c;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7f65u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7f65u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7f6cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7f6cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba7f6c:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x5cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7f7eu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7f7eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edi = eax;
    eax = ebp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7f8au); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba7f8au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7f97;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xba7f97u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7f97u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7f97:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba7fa3u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba7fa3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.r32(0xe14454u);
    edx = ecx;
    edx = edx * e.sr32(esp + 0x4cu);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x24u, edx);
    s0 = (double)(i32)e.sr32(esp + 0x24u);
    if ((sf==of)) goto L_ba7fc2;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_ba7fc2:;
    s1 = 1.0;
    ecx = ecx * e.sr32(esp + 0x50u);
    s2 = s1;
    s0 = xdiv<PC>(s2, s0);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x1cu, ecx);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x1cu);
    if ((sf==of)) goto L_ba7fe5;
    s1 = xadd<PC>(s1, ld(e.rf(0xce3978u)));
L_ba7fe5:;
    s1 = xdiv<PC>(s0, s1);
    x2 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    x3 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x2.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x30u, x2.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x34u, x3.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x2.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.wf(esi + 0xb8u, st32(s1));
    s2 = ld(e.srf(esp + 0x1cu));
    e.sw32(esp + 0x24u, x1.u[0]);
    e.wf(esi + 0xbcu, st32(s2));
    s3 = s1;
    s4 = 0.0;
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x34u);
    s5 = s4;
    e.w32(eax + 0x4u, edx);
    s3 = xsub<PC>(s5, s3);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x8u, ecx);
    { double T = s4; s4 = s3; s3 = T; }
    ecx = e.sr32(esp + 0x24u);
    e.w32(eax + 0x10u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = e.sr32(esp + 0x28u);
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.srf(esp + 0x14u));
    e.w32(eax + 0x14u, edx);
    e.swf(esp + 0x24u, st32(s4));
    ecx = e.sr32(esp + 0x24u);
    s4 = s1;
    e.w32(eax + 0x18u, ecx);
    s4 = xadd<PC>(s4, s3);
    e.sw32(esp + 0x28u, x0.u[0]);
    edx = e.sr32(esp + 0x28u);
    e.w32(eax + 0x1cu, edx);
    e.swf(esp + 0x1cu, st32(s4));
    e.sw32(esp + 0x28u, x0.u[0]);
    s4 = ld(e.srf(esp + 0x1cu));
    edx = e.sr32(esp + 0x28u);
    e.swf(esp + 0x24u, st32(s4));
    ecx = e.sr32(esp + 0x24u);
    s4 = s2;
    e.w32(eax + 0x20u, ecx);
    s4 = xsub<PC>(s0, s4);
    e.w32(eax + 0x24u, edx);
    e.sw32(esp + 0x34u, x3.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.swf(esp + 0x24u, st32(s4));
    x4 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    s4 = s2;
    e.sw32(esp + 0x24u, x1.u[0]);
    ecx = e.sr32(esp + 0x24u);
    s4 = xadd<PC>(s4, s0);
    e.sw32(esp + 0x28u, x4.u[0]);
    edx = e.sr32(esp + 0x28u);
    e.swf(esp + 0x24u, st32(s4));
    x5 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(eax + 0x28u, ecx);
    e.sw32(esp + 0x24u, x1.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.w32(eax + 0x2cu, edx);
    e.sw32(esp + 0x28u, x5.u[0]);
    edx = e.sr32(esp + 0x28u);
    e.w32(eax + 0x30u, ecx);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x38u, ecx);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x34u, edx);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x3cu, edx);
    e.w32(eax + 0x40u, ecx);
    x6 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s4 = s2;
    edx = e.sr32(esp + 0x38u);
    s4 = xsub<PC>(s3, s4);
    e.w32(eax + 0x44u, edx);
    e.sw32(esp + 0x24u, x1.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.w32(eax + 0x48u, ecx);
    e.sw32(esp + 0x24u, x6.u[0]);
    ecx = e.sr32(esp + 0x24u);
    x6 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(eax + 0x50u, ecx);
    e.sw32(esp + 0x28u, x1.u[0]);
    edx = e.sr32(esp + 0x28u);
    e.w32(eax + 0x4cu, edx);
    e.sw32(esp + 0x24u, x6.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.swf(esp + 0x24u, st32(s4));
    x6 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    s2 = xadd<PC>(s2, s3);
    e.w32(eax + 0x58u, ecx);
    e.sw32(esp + 0x28u, x1.u[0]);
    edx = e.sr32(esp + 0x28u);
    e.w32(eax + 0x54u, edx);
    e.sw32(esp + 0x28u, x1.u[0]);
    edx = e.sr32(esp + 0x28u);
    e.w32(eax + 0x5cu, edx);
    e.sw32(esp + 0x24u, x1.u[0]);
    ecx = e.sr32(esp + 0x24u);
    e.swf(esp + 0x24u, st32(s2));
    x7 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(eax + 0x60u, ecx);
    s2 = s1;
    e.sw32(esp + 0x28u, x6.u[0]);
    s2 = xsub<PC>(s0, s2);
    edx = e.sr32(esp + 0x28u);
    e.w32(eax + 0x64u, edx);
    e.sw32(esp + 0x1cu, x1.u[0]);
    ecx = e.sr32(esp + 0x1cu);
    e.w32(eax + 0x68u, ecx);
    e.sw32(esp + 0x20u, x7.u[0]);
    edx = e.sr32(esp + 0x20u);
    e.w32(eax + 0x6cu, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x70u, ecx);
    e.sw32(esp + 0x30u, x2.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x74u, edx);
    e.sw32(esp + 0x34u, x3.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x78u, ecx);
    e.sw32(esp + 0x1cu, x0.u[0]);
    ecx = e.sr32(esp + 0x1cu);
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.swf(esp + 0x14u, st32(s2));
    e.w32(eax + 0x7cu, edx);
    s0 = xadd<PC>(s0, s1);
    e.w32(eax + 0x80u, ecx);
    ecx = e.sr32(esp + 0x14u);
    e.sw32(esp + 0x20u, x0.u[0]);
    edx = e.sr32(esp + 0x20u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.w32(eax + 0x84u, edx);
    e.sw32(esp + 0x18u, x0.u[0]);
    e.swf(esp + 0x2cu, st32(s0));
    edx = e.sr32(esp + 0x18u);
    e.w32(eax + 0x88u, ecx);
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x30u, x0.u[0]);
    e.w32(eax + 0x8cu, edx);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x90u, ecx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x94u, edx);
    e.sw32(esp + 0x30u, x4.u[0]);
    edx = e.sr32(esp + 0x30u);
    x2 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(eax + 0x98u, ecx);
    e.w32(eax + 0x9cu, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0xa0u, ecx);
    e.sw32(esp + 0x30u, x5.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0xa4u, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0xa8u, ecx);
    e.sw32(esp + 0x30u, x0.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0xacu, edx);
    e.sw32(esp + 0x34u, x3.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0xb0u, ecx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0xb4u, edx);
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0xbcu, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0xb8u, ecx);
    e.sw32(esp + 0x2cu, x2.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    x2 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0xc0u, ecx);
    e.w32(eax + 0xc4u, edx);
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x2cu, x2.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0xc8u, ecx);
    e.w32(eax + 0xccu, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x30u, x6.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0xd0u, ecx);
    e.w32(eax + 0xd4u, edx);
    x1 = x7;
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0xd8u, ecx);
    e.w32(eax + 0xdcu, edx);
    eax = e.r32(edi);
    edx = e.r32(eax + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xba83bfu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba83bfu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = 0xbcu;
    { e.retslot(esp - 4, 0xba83c9u); CallRet r = e.call(0xb73b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba83c9u, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_AllocationContextEntry
    e.sw32(esp + 0x24u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x1cu);
    if (zf) goto L_ba83e2;
    ecx = eax;
    { e.retslot(esp - 4, 0xba83e0u); CallRet r = e.call(0xb73d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba83e0u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_Construct
    goto L_ba83e4;
L_ba83e2:;
    eax = 0u;
L_ba83e4:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x1cu, eax);
    e.sw32(esp + 0x4cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba83f8u); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba83f8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8402u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba8402u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba840e;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba840eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba840eu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba840e:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8423u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8423u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8441;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63edcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba843eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba843eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba8441:;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x44u, 0x1du);
    { e.retslot(esp - 4, 0xba8452u); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8452u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x28u, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba8478;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8471u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8471u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8478u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8478u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba8478:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8482u); CallRet r = e.call(0xb18a40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8482u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetParameterOwner
    edi = e.r32(esi + 0x88u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    edi = (u32)(edi + 0x134u);
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba84a3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba84a3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba84c1;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a14u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba84beu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba84beu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba84c1:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x50u, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba84d9u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba84d9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba84fc;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba84f5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba84f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba84fcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba84fcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba84fc:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8511u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8511u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba852f;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63a08u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba852cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba852cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba852f:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = edi + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x50u, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba854au); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba854au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba856d;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8566u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8566u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba856du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba856du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba856d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8582u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8582u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba85a0;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd639fcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba859du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba859du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba85a0:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = edi + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x50u, 0x20u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba85bbu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba85bbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba85de;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba85d7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba85d7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba85deu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba85deu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba85de:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba85f3u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba85f3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8611;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd639f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba860eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba860eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba8611:;
    ecx = e.r32(esi + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x30u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x50u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba862cu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba862cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba864f;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8648u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8648u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba864fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba864fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba864f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8664u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8664u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8682;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63ed0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba867fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba867fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba8682:;
    ecx = e.r32(esi + 0x28u);
    eax = esi + 0xb8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x4cu, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba869eu); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba869eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba86c1;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba86bau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba86bau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba86c1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba86c1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba86c1:;
    { e.retslot(esp - 4, 0xba86c6u); CallRet r = e.call(0x533fa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba86c6u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Create
    edi = eax;
    e.w32(edi + 0x8u, 0x5u);
    e.w32(edi + 0xcu, ebx);
    e.w32(edi + 0x10u, 0x4u);
    e.w32(edi + 0x14u, ebx);
    e.w32(edi + 0x18u, 0x2u);
    eax = e.r32(esi + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba86eeu); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba86eeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    ebp = e.sr32(esp + 0x14u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba86fau); CallRet r = e.call(0xb865a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba86fau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_RebuildVertexLayout
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8702u); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8702u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    ecx = 0x184u;
    { e.retslot(esp - 4, 0xba870cu); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba870cu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    ebp = eax;
    e.sw32(esp + 0x24u, ebp);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x23u);
    if (zf) goto L_ba8744;
    { u32 V = 0xd63ec0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba872cu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba872cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x20u));
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x48u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8742u); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8742u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    goto L_ba8746;
L_ba8744:;
    eax = 0u;
L_ba8746:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x20u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x20u, eax);
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba877c;
    ecx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffdfu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba877c;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8775u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8775u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba877cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba877cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba877c:;
    s0 = ld(e.rf(0xd7a260u));
    ebp = e.sr32(esp + 0x14u);
    ecx = e.r32(esi + 0x20u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.swf(esp, st32(s0));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xba879au); CallRet r = e.call(0xb75170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xba879au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GeneratedModel_SetGeometry
    edx = e.r32(esi + 0x1cu);
    ecx = e.r32(esi + 0x20u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba87a6u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba87a6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba87b0u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba87b0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba87bc;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba87bcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba87bcu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba87bc:;
    ecx = ebp + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba87c6u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba87c6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba87d3;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xba87d3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba87d3u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba87d3:;
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba87dau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba87dau, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x26u);
    if (zf) goto L_ba8815;
    { u32 V = 0xd63ea8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba87fdu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba87fdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x40u));
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x48u, 0x27u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8813u); CallRet r = e.call(0xb724e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8813u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeScene_Construct
    goto L_ba8817;
L_ba8815:;
    eax = 0u;
L_ba8817:;
    ebp = (u32)(ebp | 0xffffffffu);
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x40u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x4cu, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba884c;
    ecx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffffbfu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba884c;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8845u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8845u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba884cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba884cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba884c:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xba8856u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8856u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    edi = eax;
    e.sw32(esp + 0x24u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x29u);
    if (zf) goto L_ba8891;
    { u32 V = 0xd63e94u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8876u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba8876u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x80u));
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x48u, 0x2au);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba888fu); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba888fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_ba8893;
L_ba8891:;
    eax = 0u;
L_ba8893:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x80u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x54u, eax);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba88c8;
    ecx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xffffff7fu));
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba88c8;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba88c1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba88c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba88c8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba88c8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba88c8:;
    ecx = e.r32(esi + 0x54u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba88d1u); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba88d1u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba88d8u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba88d8u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x2cu);
    if (zf) goto L_ba88f6;
    ecx = eax;
    { e.retslot(esp - 4, 0xba88f2u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba88f2u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    edi = eax;
    goto L_ba88f8;
L_ba88f6:;
    edi = 0u;
L_ba88f8:;
    ecx = e.sr32(esp + 0x50u);
    eax = e.sr32(esp + 0x4cu);
    edx = esp + 0x2cu;
    e.sw32(esp + 0x30u, ecx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x48u, ebp);
    e.sw32(esp + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8918u); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8918u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    ecx = e.r32(esi + 0x54u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8921u); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8921u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba893b;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba892fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba892fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba893b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba893bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba893bu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba893b:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebx);
    e.sw32(esp + 0x30u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8950u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8950u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba896e;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd5ef48u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba896bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba896bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba896e:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x48u, 0x2du);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8988u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8988u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebp = eax;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba89b1;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba89aau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba89aau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba89b1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba89b1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba89b1:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x5cu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba89c3u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xba89c3u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edi = eax;
    eax = ebp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba89cfu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba89cfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba89dc;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xba89dcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba89dcu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba89dc:;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba89e8u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba89e8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    x2 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    x3 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x1.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax, ecx);
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0xcu, edx);
    e.sw32(esp + 0x2cu, x1.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x18u, ecx);
    e.sw32(esp + 0x30u, x0.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x1cu, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x20u, ecx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x24u, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x30u, ecx);
    e.sw32(esp + 0x30u, x1.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x34u, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x38u, ecx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x3cu, edx);
    e.sw32(esp + 0x2cu, x0.u[0]);
    ecx = e.sr32(esp + 0x2cu);
    e.w32(eax + 0x48u, ecx);
    e.sw32(esp + 0x30u, x0.u[0]);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + 0x4cu, edx);
    e.sw32(esp + 0x34u, x2.u[0]);
    ecx = e.sr32(esp + 0x34u);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x50u, ecx);
    e.w32(eax + 0x54u, edx);
    e.w32(eax + 0x10u, x3.u[0]);
    e.w32(eax + 0x14u, x0.u[0]);
    e.w32(eax + 0x28u, x3.u[0]);
    e.w32(eax + 0x2cu, x3.u[0]);
    e.w32(eax + 0x40u, x0.u[0]);
    e.w32(eax + 0x44u, x0.u[0]);
    e.w32(eax + 0x58u, x0.u[0]);
    e.w32(eax + 0x5cu, x3.u[0]);
    eax = e.r32(edi);
    edx = e.r32(eax + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xba8b03u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8b03u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = 0xbcu;
    { e.retslot(esp - 4, 0xba8b0du); CallRet r = e.call(0xb73b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8b0du, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_AllocationContextEntry
    e.sw32(esp + 0x4cu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x2eu);
    if (zf) goto L_ba8b28;
    ecx = eax;
    { e.retslot(esp - 4, 0xba8b24u); CallRet r = e.call(0xb73d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8b24u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_Construct
    ebx = eax;
    goto L_ba8b2a;
L_ba8b28:;
    ebx = 0u;
L_ba8b2a:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x4cu, 0xffffffffu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8b3du); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8b3du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8b47u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba8b47u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba8b53;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba8b53u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8b53u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba8b53:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x15u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8b68u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8b68u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8b86;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd63e7cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8b83u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8b83u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba8b86:;
    ecx = esp + 0x24u;
    e.sw32(esp + 0x44u, 0x2fu);
    { e.retslot(esp - 4, 0xba8b97u); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8b97u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x58u, eax);
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba8bc1;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8bbau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8bbau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8bc1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8bc1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba8bc1:;
    ecx = e.r32(esi + 0x58u);
    ebp = 0u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8bcdu); CallRet r = e.call(0xb18a40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8bcdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetParameterOwner
    { e.retslot(esp - 4, 0xba8bd2u); CallRet r = e.call(0x533fa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8bd2u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Create
    edi = eax;
    e.w32(edi + 0x8u, 0x5u);
    e.w32(edi + 0xcu, ebp);
    e.w32(edi + 0x10u, 0x4u);
    e.w32(edi + 0x14u, ebp);
    e.w32(edi + 0x18u, 0x2u);
    edx = e.r32(esi + 0x58u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8bfau); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8bfau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8c02u); CallRet r = e.call(0xb865a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8c02u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_RebuildVertexLayout
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8c0au); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8c0au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    ecx = 0x184u;
    { e.retslot(esp - 4, 0xba8c14u); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8c14u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    ebp = eax;
    e.sw32(esp + 0x4cu, ebp);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x30u);
    if (zf) goto L_ba8c51;
    { u32 V = 0xd63e68u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8c34u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba8c34u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) | 0x100u));
    eax = esp + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x48u, 0x31u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8c4du); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8c4du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    ebp = 0u;
    goto L_ba8c55;
L_ba8c51:;
    ebp = 0u;
    eax = 0u;
L_ba8c55:;
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(0x100u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x50u, eax);
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba8c91;
    ecx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) & 0xfffffeffu));
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8c91;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8c8au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8c8au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8c91u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8c91u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba8c91:;
    s0 = ld(e.rf(0xd7a260u));
    ecx = e.r32(esi + 0x50u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.swf(esp, st32(s0));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xba8cabu); CallRet r = e.call(0xb75170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xba8cabu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GeneratedModel_SetGeometry
    ecx = e.r32(esi + 0x4cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x50u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8cb7u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8cb7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8cc1u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba8cc1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba8ccd;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0xba8ccdu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8ccdu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba8ccd:;
    eax = ebx + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8cd7u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba8cd7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba8ce3;
    edx = e.r32(ebx);
    eax = e.r32(edx);
    ecx = ebx;
    { e.retslot(esp - 4, 0xba8ce3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8ce3u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba8ce3:;
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8ceau); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8ceau, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4cu, ebx);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x33u);
    if (zf) goto L_ba8d2e;
    { u32 V = 0xd63e58u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8d0du); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba8d0du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edi = e.sr32(esp + 0x10u);
    ecx = esp + 0x2cu;
    edi = (u32)(edi | 0x200u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x48u, 0x34u);
    e.sw32(esp + 0x14u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8d2cu); CallRet r = e.call(0xb724e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8d2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeScene_Construct
    goto L_ba8d34;
L_ba8d2e:;
    edi = e.sr32(esp + 0x10u);
    eax = 0u;
L_ba8d34:;
    { u32 A = edi, B = (u32)(0x200u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x8u, eax);
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba8d6c;
    ecx = e.sr32(esp + 0x30u);
    edi = (u32)(edi & 0xfffffdffu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8d6c;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8d65u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8d65u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8d6cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8d6cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba8d6c:;
    ecx = 0x458u;
    { e.retslot(esp - 4, 0xba8d76u); CallRet r = e.call(0xb71930u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8d76u, 0); eax = r.eax; edx = r.edx; }   // BSP_CameraPool_AllocateStaticRawSlot
    ebx = eax;
    e.sw32(esp + 0x4cu, ebx);
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x36u);
    if (zf) goto L_ba8db3;
    { u32 V = 0xd63e44u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8d96u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba8d96u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x2cu;
    edi = (u32)(edi | 0x400u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0x48u, 0x37u);
    e.sw32(esp + 0x14u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8db1u); CallRet r = e.call(0xb71a80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8db1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_Construct
    goto L_ba8db5;
L_ba8db3:;
    eax = 0u;
L_ba8db5:;
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = edi, B = (u32)(0x400u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0xcu, eax);
    e.sw32(esp + 0x44u, ebx);
    if (zf) goto L_ba8de6;
    ecx = e.sr32(esp + 0x30u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8de6;
    eax = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8ddfu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8ddfu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba8de6u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba8de6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba8de6:;
    ecx = e.r32(esi + 0xcu);
    eax = (eax & 0xFFFFFF00u) | (u8)(0xffu);
    e.sw8(esp + 0x4eu, (u8)eax);
    e.sw8(esp + 0x4du, (u8)eax);
    e.sw8(esp + 0x4cu, (u8)eax);
    e.sw8(esp + 0x4fu, (u8)eax);
    eax = e.sr32(esp + 0x4cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8e05u); CallRet r = e.call(0xb6fe50u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8e05u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearColorWord
    ecx = e.r32(esi + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8e0fu); CallRet r = e.call(0xb6fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8e0fu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Camera_SetClearFlags
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8e16u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8e16u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4cu, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x39u);
    if (zf) goto L_ba8e34;
    ecx = eax;
    { e.retslot(esp - 4, 0xba8e30u); CallRet r = e.call(0xb1f850u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8e30u, 0); eax = r.eax; edx = r.edx; }   // BSP_Viewport_Construct
    edi = eax;
    goto L_ba8e36;
L_ba8e34:;
    edi = 0u;
L_ba8e36:;
    ecx = esp + 0x2cu;
    eax = 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x48u, ebx);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8e53u); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8e53u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    ecx = e.r32(esi + 0xcu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8e5cu); CallRet r = e.call(0xb71990u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8e5cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewport
    { u32 V = 0x40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8e63u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba8e63u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x4cu, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x3au);
    if (zf) goto L_ba8e7f;
    ecx = eax;
    { e.retslot(esp - 4, 0xba8e7du); CallRet r = e.call(0xb1fbb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8e7du, 0); edx = r.edx; eax = r.eax; }   // BSP_FrameTargets_Construct
    goto L_ba8e81;
L_ba8e7f:;
    eax = 0u;
L_ba8e81:;
    edx = e.r32(esi + 0x14u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x4cu, ebx);
    e.w32(esi + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba8e94u); CallRet r = e.call(0xb1fab0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba8e94u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FrameTargets_SetColorSurface
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba8eae;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba8ea2u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba8ea2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba8eae;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba8eaeu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba8eaeu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba8eae:;
    ecx = e.sr32(esp + 0x3cu);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x80u, ebp);
    e.w32(esi + 0x84u, 0x1u);
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xbc3ef0 BSP_CloudClass_AddPuff: 169 lenh exe, ret 0xc
template <int PC, class E> CallRet l_bc3ef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x1cu);
    s0 = ld(e.srf(esp + 0x28u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x2cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x10u, st32(s0));
    edi = ecx;
    ebp = 0u;
    { u32 A = e.r32(edi + 0x20u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_bc3f76;
L_bc3f12:;
    eax = e.r32(edi + 0x1cu);
    ebx = e.r32(eax + ebp * 4);
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc3f24u); CallRet r = e.call(0xbc7a70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc3f24u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_CloudPuff_GetPosition
    s0 = ld(e.rf(esi));
    s0 = xsub<PC>(s0, ld(e.rf(eax)));
    ecx = ebx;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0xbc3f47u); CallRet r = e.call(0xbc7ab0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbc3f47u, 0); edx = r.edx; s0 = r.st0; }   // BSP_CloudPuff_GetSize
    s0 = xmul<PC>(s0, e.r64f(0xcf1748u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc3f66u); CallRet r = e.call(0xbc32f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc3f66u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_WithinRadius
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc40e6;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.r32(edi + 0x20u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bc3f12; }
L_bc3f76:;
    s0 = ld(e.srf(esp + 0x38u));
    ecx = e.r32(0x10909b0u);
    eax = e.r32(edi + 0x20u);
    edx = e.r32(ecx);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xbc3f9au); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xbc3f9au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc40e6;
    eax = e.r32(edi + 0x24u);
    { u32 A = e.r32(edi + 0x20u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = edi + 0x1cu;
    if (!zf) goto L_bc3fc3;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_bc3fbb;
    eax = 0x1u;
L_bc3fbb:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc3fc3u); CallRet r = e.call(0xbc3180u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc3fc3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CloudPuffPtrVector_Reserve
L_bc3fc3:;
    ecx = e.r32(ebx + 0x4u);
    edx = e.r32(ebx);
    eax = edx + ecx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc3fd1;
    e.w32(eax, ebp);
L_bc3fd1:;
    e.w32(ebx + 0x4u, (u32)(e.r32(ebx + 0x4u) + 0x1u));
    s0 = ld(e.rf(esi));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.srf(esp + 0x30u));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x30u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x38u));
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.rf(edi + 0x2cu));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = ld(e.srf(esp + 0x30u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bc405d;
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    goto L_bc4063;
L_bc405d:;
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
L_bc4063:;
    e.w32(edi + 0x2cu, x0.u[0]);
    s1 = ld(e.rf(esi));
    s1 = xsub<PC>(s1, s0);
    eax = esp + 0x14u;
    ebx = edi + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x18u, st32(s1));
    edx = ebx;
    s1 = ld(e.rf(esi + 0x4u));
    ecx = esp + 0x24u;
    s1 = xsub<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xsub<PC>(ld(e.rf(esi + 0x8u)), s0);
    e.swf(esp + 0x20u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc4093u); CallRet r = e.call(0x481c90u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc4093u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3_ComponentMin
    s0 = ld(e.rf(eax));
    ecx = esp + 0x14u;
    e.wf(ebx, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x4u));
    ecx = esp + 0x24u;
    e.wf(ebx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ebx + 0x8u, st32(s0));
    s0 = ld(e.rf(esi));
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(esi + 0x4u));
    s1 = xadd<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x8u)));
    esi = edi + 0x50u;
    edx = esi;
    e.swf(esp + 0x20u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc40d6u); CallRet r = e.call(0x481d40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc40d6u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3_ComponentMax
    s0 = ld(e.rf(eax));
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x8u, st32(s0));
L_bc40e6:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xbbf8a0 BSP_SkyBox_Construct: 771 lenh exe, ret 0xc
template <int PC, class E> CallRet l_bbf8a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc4f4au; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x98u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.w32(ebx, 0xceb130u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, ebx);
    e.w32(ebx + 0x4u, 0x1u);
    ecx = e.sr32(ebp + 0xcu);
    eax = 0u;
    e.w32(ebx, 0xd64618u);
    e.w32(ebx + 0x8u, eax);
    e.w32(ebx + 0xcu, ecx);
    e.w32(ebx + 0x10u, eax);
    e.sw32(esp + 0xacu, eax);
    e.w32(ebx + 0x18u, eax);
    e.w32(ebx + 0x1cu, eax);
    e.w32(ebx + 0x20u, eax);
    e.w32(ebx + 0x24u, eax);
    e.w32(ebx + 0x28u, eax);
    e.w32(ebx + 0x2cu, eax);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw8(esp + 0xacu, 0x2u);
    e.w32(ebx + 0x30u, x0.u[0]);
    esi = ebx + 0x34u;
    edi = eax + 0x2u;
    ebx = ebx;
L_bbf920:;
    { u32 V = 0x439750u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xbbf92fu); CallRet r = e.call(0x403560u, ecx, A, 4, RET_EAX, edx); e.popchk(0xbbf92fu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // `vector_constructor_iterator'
    e.w32(esi + 0x50u, 0x0u);
    esi = (u32)(esi + 0x54u);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; edi = R; (void)R; }
    if (!sf) { e.tick(); goto L_bbf920; }
    edi = e.r32(ebx + 0x8u);
    eax = e.sr32(ebp + 0x8u);
    esi = 0u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbf975;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(ebx + 0x8u, eax);
    if (zf) goto L_bbf95b;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbf95bu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xbbf95bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_bbf95b:;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbf975;
    edx = edi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbf969u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbbf969u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbf975;
    eax = e.r32(edi);
    edx = e.r32(eax);
    ecx = edi;
    { e.retslot(esp - 4, 0xbbf975u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbf975u, 0); eax = r.eax; edx = r.edx; }   // 
L_bbf975:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, esi);
    e.sw32(esp + 0x20u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbf98au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbf98au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbf9a8;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd646acu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf9a5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf9a5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bbf9a8:;
    e.sw8(esp + 0xacu, 0x3u);
    { e.retslot(esp - 4, 0xbbf9b5u); CallRet r = e.call(0x4c1400u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbf9b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_ResourceManager_GetSingleton
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbf9c1u); CallRet r = e.call(0xb80d70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbf9c1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeResourceManager_LoadDefaultFactory
    edi = eax;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x2u);
    if (zf) goto L_bbf9ea;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf9e3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf9e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbf9eau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbf9eau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbf9ea:;
    s0 = 1.0;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbf9fbu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbf9fbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(ebx + 0x10u, eax);
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbfa08u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbbfa08u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbfa14;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xbbfa14u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbfa14u, 0); eax = r.eax; edx = r.edx; }   // 
L_bbfa14:;
    ecx = e.r32(ebx + 0x10u);
    ecx = e.r32(ecx + 0xcu);
    eax = e.r32(ebx + 0x8u);
    e.w32(ebx + 0x14u, ecx);
    edx = e.r32(ecx + 0x34u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbfa2du); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbfa2du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    e.sw32(esp + 0xcu, esi);
    goto L_bbfa35;
L_bbfa33:;
    esi = 0u;
L_bbfa35:;
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_bbfbb6;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_bbfb00;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_bbfc76;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw32(esp + 0x64u, esi);
    e.sw32(esp + 0x68u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfa68u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfa68u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x60u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfa86;
    ecx = e.sr32(esp + 0x5cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcef0b0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfa83u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfa83u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bbfa86:;
    ecx = e.sr32(ebp + 0x10u);
    esi = e.r32(0xf8d394u);
    edx = esp + 0x5cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x7cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfaa6u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfaa6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x64u);
    ecx = esi;
    e.sw8(esp + 0xb4u, 0x9u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfabau); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfabau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(ebx + 0x12cu, eax);
    eax = e.sr32(esp + 0x7cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x8u);
    if (zf) goto L_bbfae7;
    ecx = e.sr32(esp + 0x78u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfae0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfae0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfae7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfae7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbfae7:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x2u);
    if (zf) goto L_bbfc76;
    eax = e.sr32(esp + 0x5cu);
    goto L_bbfc63;
L_bbfb00:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw32(esp + 0x6cu, esi);
    e.sw32(esp + 0x70u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfb15u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfb15u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x68u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfb33;
    ecx = e.sr32(esp + 0x64u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd646a4u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfb30u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfb30u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bbfb33:;
    ecx = e.sr32(ebp + 0x10u);
    esi = e.r32(0xf8d394u);
    edx = esp + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x8cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfb56u); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfb56u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x64u);
    ecx = esi;
    e.sw8(esp + 0xb4u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfb6au); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfb6au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(ebx + 0xd8u, eax);
    eax = e.sr32(esp + 0x8cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x6u);
    if (zf) goto L_bbfb9d;
    ecx = e.sr32(esp + 0x88u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfb96u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfb96u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfb9du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfb9du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbfb9d:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x2u);
    if (zf) goto L_bbfc76;
    eax = e.sr32(esp + 0x64u);
    goto L_bbfc63;
L_bbfbb6:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x74u;
    e.sw32(esp + 0x74u, esi);
    e.sw32(esp + 0x78u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfbcbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfbcbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x70u);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfbe9;
    ecx = e.sr32(esp + 0x6cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6469cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfbe6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfbe6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bbfbe9:;
    ecx = e.sr32(ebp + 0x10u);
    esi = e.r32(0xf8d394u);
    edx = esp + 0x6cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x84u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0xb4u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfc0cu); CallRet r = e.call(0x4261a0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfc0cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Concat
    edx = e.r32(esi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x64u);
    ecx = esi;
    e.sw8(esp + 0xb4u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfc20u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfc20u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    e.w32(ebx + 0x84u, eax);
    eax = e.sr32(esp + 0x84u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x4u);
    if (zf) goto L_bbfc53;
    ecx = e.sr32(esp + 0x80u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfc4cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfc4cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfc53u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfc53u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbfc53:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x2u);
    if (zf) goto L_bbfc76;
    eax = e.sr32(esp + 0x6cu);
L_bbfc63:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfc6fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfc6fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfc76u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfc76u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbfc76:;
    ecx = e.sr32(esp + 0xcu);
    ecx = ecx * 0x54u;
    esi = ecx + ebx;
    ecx = e.r32(esi + 0x84u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x3cu);
    { e.retslot(esp - 4, 0xbbfc8du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbfc8du, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x14u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    if ((sf==of)) goto L_bbfc9f;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_bbfc9f:;
    ecx = e.r32(esi + 0x84u);
    e.wf(esi + 0x74u, st32(s0));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x40u);
    { e.retslot(esp - 4, 0xbbfcafu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbfcafu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x14u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    if ((sf==of)) goto L_bbfcc1;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_bbfcc1:;
    e.swf(esp + 0x10u, st32(s0));
    eax = e.sr32(esp + 0xcu);
    s0 = ld(e.srf(esp + 0x10u));
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.wf(esi + 0x78u, st32(s0));
    s1 = ld(e.rf(esi + 0x74u));
    e.sw32(esp + 0xcu, eax);
    s2 = 1.0;
    s3 = s2;
    s1 = xdiv<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x74u, st32(s2));
    x3 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x74u));
    s1 = 0.0;
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    x0 = x1;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.w32(esi + 0x34u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x3cu, x0.u[0]);
    e.w32(esi + 0x40u, x0.u[0]);
    e.swf(esp + 0x14u, st32(s0));
    x2 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x2.u[0]);
    e.w32(esi + 0x44u, x3.u[0]);
    e.w32(esi + 0x48u, x2.u[0]);
    e.w32(esi + 0x4cu, x0.u[0]);
    e.w32(esi + 0x50u, x0.u[0]);
    e.w32(esi + 0x54u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x58u, x1.u[0]);
    e.w32(esi + 0x5cu, x0.u[0]);
    e.w32(esi + 0x60u, x0.u[0]);
    e.w32(esi + 0x64u, x3.u[0]);
    e.w32(esi + 0x68u, x1.u[0]);
    e.w32(esi + 0x6cu, x0.u[0]);
    e.w32(esi + 0x70u, x0.u[0]);
    if (cf) { e.tick(); goto L_bbfa33; }
    eax = e.r32(ebx + 0x14u);
    edi = e.sr32(esp + 0x38u);
    edx = 0xfffffffcu;
    e.w32(eax + 0x138u, (u32)(e.r32(eax + 0x138u) & edx));
    e.w32(edi + 0x138u, (u32)(e.r32(edi + 0x138u) & edx));
    ecx = e.r32(ebx + 0x14u);
    eax = e.r32(ecx + 0x34u);
    ecx = e.r32(eax + 0x3cu);
    e.w32(ecx + 0x138u, (u32)(e.r32(ecx + 0x138u) & edx));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbfda7u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbfda7u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { e.retslot(esp - 4, 0xbbfdaeu); CallRet r = e.call(0xb72b50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbfdaeu, 0); edx = r.edx; }   // BSP_RenderableBounds_Reset_Provisional
    esi = 0u;
    ecx = edi;
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0xbbfdbbu); CallRet r = e.call(0xb74650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbfdbbu, 0); edx = r.edx; eax = r.eax; }   // BSP_GeneratedModel_HasGeometry
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if (!(cf||zf)) goto L_bbfde4;
    eax = ebx;
    ecx = e.sr32(esp + 0xa4u);
    ;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_bbfde0:;
    edi = e.sr32(esp + 0x38u);
L_bbfde4:;
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x94u, x0.u[0]);
    e.sw32(esp + 0x98u, x0.u[0]);
    e.sw32(esp + 0x9cu, x0.u[0]);
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0xa4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbfe23u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbfe23u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbfe2au); CallRet r = e.call(0xb72650u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbfe2au, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_NativeParticleGeometry_SetBounds
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbfe32u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbfe32u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ebx = eax;
    ecx = ebx;
    edi = 0u;
    { e.retslot(esp - 4, 0xbbfe3du); CallRet r = e.call(0xb72b40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbfe3du, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_GetCount58
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_bc028d;
L_bbfe45:;
    esi = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw32(esp + 0x10u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbfe53u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbfe53u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    { u16 A = e.r16(eax + 0x34u), B = (u16)((u16)esi); u16 R = (u16)(A - B); zf = R == 0; sf = ((R >> 15) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 15) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_bbfe61;
    eax = e.r32(eax + 0x10u);
    goto L_bbfe63;
L_bbfe61:;
    eax = 0u;
L_bbfe63:;
    ecx = eax;
    { e.retslot(esp - 4, 0xbbfe6au); CallRet r = e.call(0xb33e40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbfe6au, 0); edx = r.edx; eax = r.eax; }   // BSP_LogicalTextureBase_GetNameAddress
    edx = esp + 0x1cu;
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, eax);
    e.sw32(esp + 0x1cu, esi);
    e.sw32(esp + 0x20u, esi);
    if (zf) goto L_bbfead;
    eax = e.r32(eax);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfe8au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfe8au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = e.r32(eax), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfea9;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.r32(eax + 0x4u);
    eax = e.sr32(esp + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbfea6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbfea6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bbfea9:;
    esi = e.sr32(esp + 0x20u);
L_bbfead:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_bbff20;
    { u32 V = 0xd6468cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfec4u); CallRet r = e.call(0xbf9440u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfec4u, 0); eax = r.eax; edx = r.edx; }   // _strstr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfedc;
    eax = (u32)(eax - esi);
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfedc;
    e.sw32(esp + 0xcu, 0x0u);
    goto L_bbff20;
L_bbfedc:;
    { u32 V = 0xd6467cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbfee7u); CallRet r = e.call(0xbf9440u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbfee7u, 0); eax = r.eax; edx = r.edx; }   // _strstr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfeff;
    eax = (u32)(eax - esi);
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbfeff;
    e.sw32(esp + 0xcu, 0x1u);
    goto L_bbff20;
L_bbfeff:;
    { u32 V = 0xd6466cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbff0au); CallRet r = e.call(0xbf9440u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbff0au, 0); eax = r.eax; edx = r.edx; }   // _strstr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbff20;
    eax = (u32)(eax - esi);
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbff20;
    e.sw32(esp + 0xcu, 0x2u);
L_bbff20:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    e.sw32(esp + 0x44u, eax);
    e.sw32(esp + 0x48u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbff37u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbff37u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x40u);
    esi = 0u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbff57;
    ecx = e.sr32(esp + 0x3cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64660u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbff54u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbff54u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bbff57:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0xb0u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbff67u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbff67u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.sr32(esp + 0x34u);
    eax = e.r32(eax + 0x20u);
    ecx = (u32)(ecx + 0x30u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbff7eu); CallRet r = e.call(0xb18b20u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbff7eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloatParameter
    eax = e.sr32(esp + 0x40u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_bbffa5;
    ecx = e.sr32(esp + 0x3cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbff9eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbff9eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbffa5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbffa5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bbffa5:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw32(esp + 0x54u, esi);
    e.sw32(esp + 0x58u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbbffbau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbbffbau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x50u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bbffd8;
    ecx = e.sr32(esp + 0x4cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64654u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbbffd5u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbbffd5u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bbffd8:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0xb0u, 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbffe8u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbffe8u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    esi = e.sr32(esp + 0xcu);
    edx = e.sr32(esp + 0x34u);
    esi = esi * 0x54u;
    eax = e.r32(eax + 0x20u);
    esi = (u32)(esi + edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x34u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x54u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc000au); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc000au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x50u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_bc0031;
    ecx = e.sr32(esp + 0x4cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc002au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc002au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0031u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0031u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0031:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x2cu, eax);
    e.sw32(esp + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0048u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0048u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc0066;
    ecx = e.sr32(esp + 0x24u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64648u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0063u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0063u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc0066:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0xb0u, 0xdu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc0076u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc0076u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc008bu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc008bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_bc00b2;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc00abu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc00abu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc00b2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc00b2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc00b2:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x4cu, eax);
    e.sw32(esp + 0x50u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc00c9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc00c9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc00e7;
    edx = e.sr32(esp + 0x44u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd6463cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc00e4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc00e4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc00e7:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0xb0u, 0xeu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc00f7u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc00f7u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc010cu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc010cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x48u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_bc0133;
    ecx = e.sr32(esp + 0x44u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc012cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc012cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0133u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0133u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0133:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    e.sw32(esp + 0x5cu, eax);
    e.sw32(esp + 0x60u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc014au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc014au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x58u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc0168;
    ecx = e.sr32(esp + 0x54u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64630u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0165u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0165u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc0168:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0xb0u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc0178u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc0178u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x64u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x5cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc018du); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc018du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x58u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_bc01b4;
    ecx = e.sr32(esp + 0x54u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc01adu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc01adu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc01b4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc01b4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc01b4:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, eax);
    e.sw32(esp + 0x38u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc01cbu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc01cbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc01e9;
    edx = e.sr32(esp + 0x2cu);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd64620u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc01e6u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc01e6u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_bc01e9:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    e.sw8(esp + 0xb0u, 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc01f9u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc01f9u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc020eu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc020eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x30u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0xau);
    if (zf) goto L_bc0235;
    ecx = e.sr32(esp + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc022eu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc022eu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0235u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0235u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0235:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc023du); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc023du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.r32(esi + 0x84u);
    eax = e.r32(eax + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc0250u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc0250u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xacu, 0x2u);
    if (zf) goto L_bc0277;
    edx = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0270u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0270u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc0277u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc0277u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_bc0277:;
    ecx = ebx;
    edi = (u32)(edi + 0x1u);
    { e.retslot(esp - 4, 0xbc0281u); CallRet r = e.call(0xb72b40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc0281u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_GetCount58
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bbfe45; }
    esi = e.sr32(esp + 0x10u);
L_bc028d:;
    ecx = e.sr32(esp + 0x38u);
    esi = (u32)(esi + 0x1u);
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0xbc029du); CallRet r = e.call(0xb74650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc029du, 0); edx = r.edx; eax = r.eax; }   // BSP_GeneratedModel_HasGeometry
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bbfde0; }
    ecx = e.sr32(esp + 0xa4u);
    eax = e.sr32(esp + 0x34u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb7af90 BSP_Light_SetDiffuseScale: 27 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b7af90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.w32(ecx + 0x1d8u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x1a4u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp, st32(s1));
    eax = e.sr32(esp);
    s1 = ld(e.rf(ecx + 0x1a8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4u, st32(s1));
    edx = e.sr32(esp + 0x4u);
    s1 = ld(e.rf(ecx + 0x1acu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0x1b0u)));
    e.w32(ecx + 0x184u, eax);
    eax = e.sr32(esp + 0x8u);
    e.w32(ecx + 0x188u, edx);
    e.swf(esp + 0xcu, st32(s0));
    edx = e.sr32(esp + 0xcu);
    e.w32(ecx + 0x18cu, eax);
    e.w32(ecx + 0x190u, edx);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbc84a0 BSP_LightningModel_UpdateBursts: 854 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bc84a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc53fbu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x1c0u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    esi = ecx;
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    e.sw32(esp + 0x3cu, edi);
    eax = e.r32(esi + 0x198u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x1d8u, edi);
    if ((cf||zf)) goto L_bc8541;
    ecx = edi;
    edx = edi;
    goto L_bc84f0;
L_bc84f0:;
    eax = e.r32(esi + 0x194u);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(eax + edi * 8)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_bc8536;
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc8522;
    eax = edx + edx;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_bc8510;
    eax = 0x1u;
L_bc8510:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc851au); CallRet r = e.call(0x86a220u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc851au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeDwordVector_Reserve_0086A220
    edx = e.sr32(esp + 0x3cu);
    ecx = e.sr32(esp + 0x38u);
L_bc8522:;
    eax = e.sr32(esp + 0x34u);
    eax = eax + ecx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc852f;
    e.w32(eax, edi);
L_bc852f:;
    ecx = (u32)(ecx + 0x1u);
    e.sw32(esp + 0x38u, ecx);
L_bc8536:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x198u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc84f0; }
L_bc8541:;
    ebx = e.sr32(esp + 0x38u);
    ebp = e.sr32(esp + 0x34u);
    edi = 0u;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_bc8612;
L_bc8553:;
    ecx = e.r32(ebp + edi * 4);
    { u32 A = ecx, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc8589;
    edx = e.r32(esi + 0x198u);
    eax = edx - 0x1u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc8582;
    eax = e.r32(esi + 0x194u);
    ebp = e.r32(eax + edx * 8 - 0x8u);
    e.w32(eax + ecx * 8, ebp);
    edx = e.r32(eax + edx * 8 - 0x4u);
    ebp = e.sr32(esp + 0x34u);
    e.w32(eax + ecx * 8 + 0x4u, edx);
L_bc8582:;
    e.w32(esi + 0x198u, (u32)(e.r32(esi + 0x198u) + 0xffffffffu));
L_bc8589:;
    eax = e.r32(ebp + edi * 4);
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc8607;
    ecx = e.r32(esi + 0x18cu);
    edx = ecx - 0x1u;
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc8600;
    edx = e.r32(esi + 0x188u);
    ecx = ecx + ecx * 2;
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    s0 = ld(e.rf(ecx + edx - 0x30u));
    ecx = ecx + edx - 0x30u;
    eax = eax + eax * 2;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    e.wf(eax + edx, st32(s0));
    eax = (u32)(eax + edx);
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
L_bc8600:;
    e.w32(esi + 0x18cu, (u32)(e.r32(esi + 0x18cu) + 0xffffffffu));
L_bc8607:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc8553; }
L_bc8612:;
    edi = e.r32(esi + 0x198u);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x1b8u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0xb0u, edi);
    if (cf) goto L_bc9065;
    edx = e.r32(esi + 0x184u);
    eax = e.r32(edx + 0x14u);
    s0 = (double)(i32)e.r32(edx + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_bc8645;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_bc8645:;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8658u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8658u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.sw16(esp + 0x1cu, cw);
    eax = (u32)e.sr16(esp + 0x1cu);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x30u, eax);
    cw = e.sr16(esp + 0x30u);
    e.sw64(esp + 0x54u, (u64)fist64rc(s0, cw));
    eax = e.sr32(esp + 0x54u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    cw = e.sr16(esp + 0x1cu);
    if ((cf||zf)) goto L_bc9043;
    e.sw32(esp + 0x30u, eax);
L_bc8686:;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc869fu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc869fu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(0xcf0a2cu));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = ld(e.rf(0xce9bacu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc86c0u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc86c0u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x20u, st32(s0));
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc86ddu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc86ddu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = ld(e.srf(esp + 0x18u));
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
    if ((cf||zf)) goto L_bc8742;
    s2 = 1.0;
    s1 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x5cu, st32(s1));
    goto L_bc874d;
L_bc8742:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x5cu, x0.u[0]);
L_bc874d:;
    s1 = ld(e.srf(esp + 0x5cu));
    esp = (u32)(esp - 0x8u);
    s2 = s1;
    ecx = 0u;
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x18u, st32(s2));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x28u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc879cu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc879cu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.sw16(esp + 0x1cu, cw);
    esp = (u32)(esp - 0x8u);
    eax = (u32)e.sr16(esp + 0x24u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x18u, eax);
    ecx = 0u;
    cw = e.sr16(esp + 0x18u);
    e.sw64(esp + 0x18u, (u64)fist64rc(s0, cw));
    edi = e.sr32(esp + 0x18u);
    cw = e.sr16(esp + 0x24u);
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc87d3u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc87d3u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.sw16(esp + 0x1cu, cw);
    eax = (u32)e.sr16(esp + 0x1cu);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x10u, eax);
    cw = e.sr16(esp + 0x10u);
    e.sw64(esp + 0x10u, (u64)fist64rc(s0, cw));
    ecx = e.sr32(esp + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    cw = e.sr16(esp + 0x1cu);
    if (!zf) goto L_bc8803;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    goto L_bc880b;
L_bc8803:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_bc880b:;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = 0.0;
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8826u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8826u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.sw16(esp + 0x1cu, cw);
    eax = (u32)e.sr16(esp + 0x1cu);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x10u, eax);
    cw = e.sr16(esp + 0x10u);
    e.sw64(esp + 0x10u, (u64)fist64rc(s0, cw));
    edx = e.sr32(esp + 0x10u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    cw = e.sr16(esp + 0x1cu);
    if (!zf) goto L_bc8856;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    goto L_bc885e;
L_bc8856:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_bc885e:;
    e.sw32(esp + 0x6cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    ebx = 0u;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    e.sw32(esp + 0x4cu, x0.u[0]);
    if ((cf||zf)) goto L_bc9029;
    ebp = edi;
L_bc8893:;
    eax = e.r32(esi + 0x18cu);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x32u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_bc8c19;
    eax = e.r32(esi + 0x184u);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    s0 = ld(e.rf(eax + 0xcu));
    esp = (u32)(esp - 0x8u);
    e.sw32(esp + 0x78u, x0.u[0]);
    e.swf(esp + 0x4u, st32(s0));
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    s0 = ld(e.rf(eax + 0x8u));
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.swf(esp, st32(s0));
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    ecx = 0u;
    ebx = (u32)(ebx + 0x1u);
    e.sw32(esp + 0x80u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc88ecu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc88ecu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x10u, st32(s0));
    eax = e.r32(esi + 0x184u);
    s0 = ld(e.rf(eax + 0x10u));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x10u));
    x1 = X{{0u, 0u, 0u, 0u}};
    s2 = s1;
    e.sw32(esp + 0x84u, x0.u[0]);
    s0 = xmul<PC>(s0, s2);
    e.sw32(esp + 0x90u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.sw32(esp + 0x94u, x0.u[0]);
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    ecx = esp + 0x70u;
    e.swf(esp + 0x7cu, st32(s1));
    e.sw32(esp + 0x98u, x0.u[0]);
    x0 = X{{e.r32(0xce69d0u), 0u, 0u, 0u}};
    e.swf(esp + 0x80u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x188u;
    e.sw32(esp + 0x8cu, x1.u[0]);
    e.sw32(esp + 0x90u, x1.u[0]);
    e.sw32(esp + 0xa0u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc8978u); CallRet r = e.call(0xbc8150u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc8978u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LightningSegmentVector_Append
    eax = e.r32(esi + 0x184u);
    s0 = ld(e.rf(eax + 0x4u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = ld(e.rf(eax));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8994u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8994u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_bc89b2;
    e.sw32(esp + 0x4cu, x0.u[0]);
L_bc89b2:;
    eax = e.r32(esi + 0x19cu);
    { u32 A = e.r32(esi + 0x198u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x194u;
    e.sw32(esp + 0xc0u, x0.u[0]);
    e.sw32(esp + 0xc4u, x0.u[0]);
    if (!zf) goto L_bc89ec;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_bc89e4;
    eax = 0x1u;
L_bc89e4:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc89ecu); CallRet r = e.call(0xbc8070u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc89ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LightningStrandVector_Reserve
L_bc89ec:;
    edx = e.r32(edi + 0x4u);
    eax = e.r32(edi);
    eax = eax + edx * 8;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc8a0b;
    ecx = e.sr32(esp + 0xc0u);
    edx = e.sr32(esp + 0xc4u);
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
L_bc8a0b:;
    s0 = ld(e.rf(0xd64ab8u));
    e.w32(edi + 0x4u, (u32)(e.r32(edi + 0x4u) + 0x1u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = ld(e.rf(0xd64ab4u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8a2cu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8a2cu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x6cu)));
    esp = (u32)(esp - 0x8u);
    ecx = 0u;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(0xd64ab0u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd64ab4u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8a51u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8a51u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x64u)));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0xb4u, x0.u[0]);
    edx = esp + 0xb4u;
    e.swf(esp + 0x18u, st32(s0));
    ecx = esp + 0xd0u;
    s0 = ld(e.srf(esp + 0x40u));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.sw32(esp + 0xb8u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0xbcu, x0.u[0]);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x2cu, st32(s0));
    { e.retslot(esp - 4, 0xbc8abau); CallRet r = e.call(0xb646e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc8abau, 0); edx = r.edx; eax = r.eax; }   // BSP_Matrix_BuildRotationY
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x74u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc0u;
    ecx = esp + 0x158u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8ad3u); CallRet r = e.call(0xb64640u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc8ad3u, 0); edx = r.edx; eax = r.eax; }   // BSP_Matrix_BuildRotationX
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x11cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xccu;
    ecx = esp + 0x1a0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xbc8aefu); CallRet r = e.call(0xb64780u, ecx, A, 4, RET_EAX, edx); e.popchk(0xbc8aefu, 0); edx = r.edx; eax = r.eax; }   // BSP_Matrix_BuildRotationZ
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8af6u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc8af6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8afdu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc8afdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    s0 = ld(e.srf(esp + 0x80u));
    s1 = ld(e.srf(esp + 0x44u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x70u));
    s3 = ld(e.srf(esp + 0x40u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x90u));
    s4 = ld(e.srf(esp + 0x48u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x84u));
    s3 = xmul<PC>(s3, s1);
    s4 = ld(e.srf(esp + 0x74u));
    s4 = xmul<PC>(s4, s0);
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.srf(esp + 0x94u));
    s4 = xmul<PC>(s4, s2);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.srf(esp + 0x88u));
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x78u));
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x98u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = ld(e.srf(esp + 0x1cu));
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
    if ((cf||zf)) goto L_bc8bd6;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x60u, st32(s0));
    goto L_bc8be1;
L_bc8bd6:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x60u, x0.u[0]);
L_bc8be1:;
    s0 = ld(e.srf(esp + 0x60u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x18u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x48u, st32(s0));
L_bc8c19:;
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    if (!zf) { e.tick(); goto L_bc8893; }
    { u32 A = ebx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bc9029;
    eax = e.r32(esi + 0x1a4u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x32u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_bc9029;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, ebx);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_bc8c4f;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_bc8c4f:;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x2cu)), s0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = ld(e.srf(esp + 0x2cu));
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
    if ((cf||zf)) goto L_bc8cdc;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s0));
    goto L_bc8ce7;
L_bc8cdc:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x50u, x0.u[0]);
L_bc8ce7:;
    s0 = ld(e.srf(esp + 0x50u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x18u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = xmul<PC>(s0, e.r64f(0xd63408u));
    e.sw64f(esp + 0xc8u, s0);
    s1 = e.r64f(0xce4d70u);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_bc9029;
    edx = e.r32(esi + 0x184u);
    s0 = 1.0;
    x0.u[0] = bitsf((float)(i32)(e.r32(edx + 0x28u)));
    esp = (u32)(esp - 0x8u);
    e.sw32(esp + 0x4u, x0.u[0]);
    e.swf(esp, st32(s0));
    ecx = 0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8d4eu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8d4eu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s0 = xsub<PC>(s0, e.r64f(0xd7a210u));
    eax = (u32)ftol_sse(s0);
    ecx = e.r32(esi + 0x184u);
    s0 = ld(e.rf(ecx + 0xcu));
    edx = e.r32(ecx + 0x24u);
    s1 = e.r64f(0xd7a348u);
    esp = (u32)(esp - 0x8u);
    s0 = xmul<PC>(s0, s1);
    eax = eax + eax * 4;
    { double T = s1; s1 = s0; s0 = T; }
    edi = edx + eax * 4;
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x4u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0x8u)));
    ecx = 0u;
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8d99u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8d99u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a210u));
    s1 = s0;
    s1 = xadd<PC>(s1, s0);
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = e.sr64f(esp + 0xc8u);
    { double T = s3; s3 = s1; s1 = T; }
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_bc8dd3;
    s0 = xmul<PC>(s0, s1);
    s0 = xdiv<PC>(s0, e.r64f(0xd63408u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x28u, st32(s0));
    goto L_bc8dd7;
L_bc8dd3:;
    s0 = s1;
L_bc8dd7:;
    s0 = ld(e.srf(esp + 0x28u));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    e.swf(esp + 0x18u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_bc8e38;
    s2 = 1.0;
    s1 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x68u, st32(s1));
    goto L_bc8e43;
L_bc8e38:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x68u, x0.u[0]);
L_bc8e43:;
    s1 = ld(e.srf(esp + 0x68u));
    eax = e.r32(edi + 0x10u);
    s2 = s1;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x20u)));
    esp = (u32)(esp - 0x8u);
    e.sw32(esp + 0x8cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.swf(esp + 0x20u, st32(s2));
    ecx = 0u;
    e.sw32(esp + 0x88u, x0.u[0]);
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x28u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x78u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x7cu, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x80u, st32(s1));
    s1 = ld(e.rf(eax + 0x1cu));
    s1 = xsub<PC>(s1, ld(e.rf(eax + 0x14u)));
    s2 = ld(e.rf(eax + 0x20u));
    s2 = xsub<PC>(s2, ld(e.rf(eax + 0x18u)));
    s1 = xdiv<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x84u, st32(s1));
    s1 = ld(e.rf(0xce3804u));
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc8ed9u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc8ed9u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.sw16(esp + 0x1cu, cw);
    eax = (u32)e.sr16(esp + 0x1cu);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x10u, eax);
    cw = e.sr16(esp + 0x10u);
    e.sw64(esp + 0xc8u, (u64)fist64rc(s0, cw));
    eax = e.sr32(esp + 0xc8u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A & B); zf = R == 0; eax = R; (void)R; }
    eax = e.r32(edi + 0x10u);
    cw = e.sr16(esp + 0x1cu);
    if (zf) goto L_bc8f5e;
    s0 = ld(e.rf(edi));
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.swf(esp + 0x98u, st32(s0));
    e.sw32(esp + 0x88u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x98u));
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    s1 = 1.0;
    e.sw32(esp + 0x8cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    s0 = xsub<PC>(s1, s0);
    e.sw32(esp + 0x90u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x94u, x0.u[0]);
    e.swf(esp + 0x98u, st32(s0));
    goto L_bc8fa3;
L_bc8f5e:;
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x88u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x90u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x94u, x0.u[0]);
    x0 = X{{e.r32(edi), 0u, 0u, 0u}};
    e.sw32(esp + 0x98u, x0.u[0]);
L_bc8fa3:;
    x0 = X{{e.r32(edi + 0x4u), 0u, 0u, 0u}};
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x1a0u;
    e.sw32(esp + 0xa0u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc8fc1u); CallRet r = e.call(0xbc8150u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc8fc1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LightningSegmentVector_Append
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = xmul<PC>(s0, e.r64f(0xd7a270u));
    eax = e.r32(esi + 0x1b4u);
    { u32 A = e.r32(esi + 0x1b0u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = esi + 0x1acu;
    e.swf(esp + 0x10u, st32(s0));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    x1 = x0;
    e.sw32(esp + 0x54u, x1.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    if (!zf) goto L_bc900c;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_bc9004;
    eax = 0x1u;
L_bc9004:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc900cu); CallRet r = e.call(0xbc8070u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc900cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LightningStrandVector_Reserve
L_bc900c:;
    edx = e.r32(edi + 0x4u);
    eax = e.r32(edi);
    eax = eax + edx * 8;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc9025;
    ecx = e.sr32(esp + 0x54u);
    edx = e.sr32(esp + 0x58u);
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edx);
L_bc9025:;
    e.w32(edi + 0x4u, (u32)(e.r32(edi + 0x4u) + 0x1u));
L_bc9029:;
    { u32 A = e.sr32(esp + 0x30u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x30u, R); (void)R; }
    if (!zf) { e.tick(); goto L_bc8686; }
    ebx = e.sr32(esp + 0x38u);
    ebp = e.sr32(esp + 0x34u);
    edi = e.sr32(esp + 0xb0u);
L_bc9043:;
    eax = e.r32(esi + 0x184u);
    s0 = ld(e.rf(eax + 0x18u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0u;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc905fu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0xbc905fu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.wf(esi + 0x1b8u, st32(s0));
L_bc9065:;
    s0 = ld(e.srf(esp + 0x1e0u));
    eax = 0u;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_bc90b0;
    edx = 0u;
L_bc9074:;
    ecx = e.r32(esi + 0x194u);
    s1 = ld(e.rf(ecx + eax * 8));
    ecx = ecx + eax * 8;
    s1 = xsub<PC>(s1, s0);
    eax = (u32)(eax + 0x1u);
    e.wf(ecx, st32(s1));
    ecx = e.r32(esi + 0x188u);
    s1 = ld(e.rf(ecx + edx + 0x14u));
    ebp = e.r32(esi + 0x194u);
    s2 = ld(e.rf(ebp + eax * 8 - 0x4u));
    ecx = ecx + edx + 0x14u;
    s2 = xmul<PC>(s2, s0);
    edx = (u32)(edx + 0x30u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    s1 = xsub<PC>(s1, s2);
    e.wf(ecx, st32(s1));
    if (cf) { e.tick(); goto L_bc9074; }
    ebp = e.sr32(esp + 0x34u);
L_bc90b0:;
    s0 = xsub<PC>(ld(e.rf(esi + 0x1b8u)), s0);
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x1d8u, 0xffffffffu);
    e.wf(esi + 0x1b8u, st32(s0));
    if ((sf==of)) goto L_bc910c;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_bc910c;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc90dbu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc90dbu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    esi = eax;
    if ((zf||sf!=of)) goto L_bc9101;
    edx = ebp;
    edx = (u32)(edx - esi);
    ecx = ebx;
    ebx = ebx;
L_bc90f0:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc90f9;
    edi = e.r32(edx + eax);
    e.w32(eax, edi);
L_bc90f9:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_bc90f0; }
L_bc9101:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc9107u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc9107u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    ebp = esi;
L_bc910c:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_bc912c;
    ecx = ebx;
    eax = ebp + ebx * 4;
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
L_bc9118:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc9122;
    e.w32(eax, 0x0u);
L_bc9122:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_bc9118; }
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
L_bc912c:;
    if ((zf||sf!=of)) goto L_bc9137;
    edi = edi;
L_bc9130:;
    ebx = (u32)(ebx - 0x1u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_bc9130; }
L_bc9137:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc913du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc913du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ecx = e.sr32(esp + 0x1d4u);
    esp = (u32)(esp + 0x4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x1ccu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbc6fa0 BSP_LightningModel_FillSegmentVertices: 162 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bc6fa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    esi = ecx;
    { u32 A = e.r32(esi + 0x18cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_bc7061;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc6fbbu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc6fbbu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc6fc2u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc6fc2u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.r32(eax + 0x3cu);
    eax = e.r32(esi + 0x18cu);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc6fd9u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc6fd9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 A = e.r32(esi + 0x18cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bc7009;
    ebp = 0u;
    ebx = eax;
L_bc6fe5:;
    eax = e.r32(esi + 0x188u);
    eax = (u32)(eax + ebp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc6ff6u); CallRet r = e.call(0xbc66b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc6ff6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LightningSegment_WriteQuadVertices
    edi = (u32)(edi + 0x1u);
    ebp = (u32)(ebp + 0x30u);
    ebx = (u32)(ebx + 0x60u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x18cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc6fe5; }
    edi = 0u;
L_bc7009:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7012u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7012u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7019u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7019u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.r32(eax + 0x3cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x14u);
    { e.retslot(esp - 4, 0xbc7023u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc7023u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi + 0x18cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax + eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7035u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7035u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc703cu); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc703cu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    e.w32(eax + 0x18u, ebx);
    eax = e.r32(esi + 0x18cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax * 4;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7055u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7055u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc705cu); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc705cu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    e.w32(eax + 0x10u, ebx);
    goto L_bc7083;
L_bc7061:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7066u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7066u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc706du); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc706du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(eax + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7079u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7079u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7080u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7080u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    e.w32(eax + 0x10u, edi);
L_bc7083:;
    { u32 A = e.r32(esi + 0x1a4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_bc7145;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7099u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7099u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc70a0u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc70a0u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.r32(eax + 0x3cu);
    eax = e.r32(esi + 0x1a4u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbc70b7u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xbc70b7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 A = e.r32(esi + 0x1a4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bc70e7;
    ebx = 0u;
    ebp = eax;
L_bc70c3:;
    eax = e.r32(esi + 0x1a0u);
    eax = (u32)(eax + ebx);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xbc70d4u); CallRet r = e.call(0xbc66b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xbc70d4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LightningSegment_WriteQuadVertices
    edi = (u32)(edi + 0x1u);
    ebx = (u32)(ebx + 0x30u);
    ebp = (u32)(ebp + 0x60u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x1a4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc70c3; }
    edi = 0u;
L_bc70e7:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc70f1u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc70f1u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc70f8u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc70f8u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.r32(eax + 0x3cu);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x14u);
    { e.retslot(esp - 4, 0xbc7102u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbc7102u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(esi + 0x1a4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax + eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7115u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7115u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc711cu); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc711cu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    e.w32(eax + 0x18u, ebx);
    eax = e.r32(esi + 0x1a4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    ebx = eax * 4;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7136u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7136u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc713du); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc713du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.w32(eax + 0x10u, ebx);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bc7145:;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc714au); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc714au, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7151u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7151u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(eax + 0x18u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc715eu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc715eu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7165u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7165u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    e.w32(eax + 0x10u, edi);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbbd470 BSP_CloudManager_RegisterNode: 45 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bbd470(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0xa4u);
    { u32 A = e.r32(esi + 0xa0u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bbd4de;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0xa4u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbd496u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbd496u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0xa0u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bbd4c4;
    ecx = edi;
L_bbd4a7:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbd4b6;
    edx = e.r32(esi + 0x9cu);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_bbd4b6:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0xa0u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bbd4a7; }
L_bbd4c4:;
    eax = e.r32(esi + 0x9cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbd4d7;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbd4d4u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbd4d4u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_bbd4d7:;
    e.w32(esi + 0x9cu, edi);
    edi = e.sr32(esp); esp += 4;
L_bbd4de:;
    eax = e.r32(esi + 0xa0u);
    ecx = e.r32(esi + 0x9cu);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbd4f7;
    edx = e.sr32(esp + 0x8u);
    e.w32(eax, edx);
L_bbd4f7:;
    e.w32(esi + 0xa0u, (u32)(e.r32(esi + 0xa0u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb9fff0 BSP_OceanCoverageRegionVector_PushBack: 34 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b9fff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc322cu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x4u, esi);
    if (!zf) goto L_ba0029;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_ba0023;
    eax = 0x1u;
L_ba0023:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0029u); CallRet r = e.call(0xb9eda0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0029u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanCoverageRegionVector_Reserve
L_ba0029:;
    eax = e.r32(esi + 0x4u);
    ecx = eax + eax * 2;
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    { u32 A = ecx, B = (u32)(e.r32(esi)); u32 R = (u32)(A + B); zf = R == 0; ecx = R; (void)R; }
    e.sw32(esp + 0x8u, ecx);
    e.sw32(esp + 0x14u, 0x0u);
    if (zf) goto L_ba004c;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba004cu); CallRet r = e.call(0xb9ed40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba004cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanCoverageRegion_CopyConstruct
L_ba004c:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ecx = e.sr32(esp + 0xcu);
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbc2fe0 BSP_CloudPuff_CompareSortKeyDescending: 14 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bc2fe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    eax = e.sr32(esp + 0xcu);
    ecx = e.sr32(esp + 0x10u);
    ecx = e.r32(ecx);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax);
    { e.retslot(esp - 4, 0xbc2ff5u); CallRet r = e.call(0xbc7aa0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbc2ff5u, 0); edx = r.edx; s0 = r.st0; }   // BSP_CloudPuff_GetSortKey
    e.sw64f(esp + 0x4u, s0);
    ecx = esi;
    { e.retslot(esp - 4, 0xbc3000u); CallRet r = e.call(0xbc7aa0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0xbc3000u, 0); edx = r.edx; s0 = r.st0; }   // BSP_CloudPuff_GetSortKey
    s0 = xsub<PC>(e.sr64f(esp + 0x4u), s0);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    eax = (u32)ftol_sse(s0);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb9dfd0 BSP_OceanPtrVector_PushBack_0073eac0: 22 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b9dfd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b9dfed;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_b9dfe7;
    eax = 0x1u;
L_b9dfe7:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb9dfedu); CallRet r = e.call(0x73eac0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb9dfedu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeDwordVector_Reserve_0073eac0
L_b9dfed:;
    eax = e.r32(esi + 0x4u);
    ecx = e.r32(esi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b9e001;
    edx = e.sr32(esp + 0x8u);
    ecx = e.r32(edx);
    e.w32(eax, ecx);
L_b9e001:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc32d20 DYN_ConvexHull_VertexCount_00C32D20: 3 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c32d20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x4u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb94e90 BSP_OceanFft32_Rows: 167 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b94e90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x28u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = esi + 0x4u;
    edx = esi;
    ecx = 0u;
    ebx = 0u;
    edx = (u32)(edx - eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, esi);
    e.sw32(esp + 0x18u, edx);
L_b94eb0:;
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b94ed6;
    x0 = X{{e.r32(edx + eax), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + ecx * 8));
    e.wf(edx + eax, st32(s0));
    e.w32(esi + ecx * 8, x0.u[0]);
    s0 = ld(e.rf(esi + ecx * 8 + 0x4u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    edi = esi + 0x4u;
    e.wf(eax, st32(s0));
    e.w32(edi + ecx * 8, x0.u[0]);
L_b94ed6:;
    edi = 0x10u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_b94ee8;
L_b94ee0:;
    ecx = (u32)(ecx - edi);
    { u32 A = edi; u32 R = (u32)((i32)A >> 1); edi = R; }
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_b94ee0; }
L_b94ee8:;
    ebx = (u32)(ebx + 0x1u);
    ecx = (u32)(ecx + edi);
    eax = (u32)(eax + 0x8u);
    { u32 A = ebx, B = (u32)(0x1fu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b94eb0; }
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = esi + 0x100u;
    e.sw32(esp + 0x10u, x0.u[0]);
    ecx = 0x1u;
    e.sw32(esp + 0x20u, eax);
    e.sw32(esp + 0x30u, 0x5u);
    goto L_b94f38;
L_b94f30:;
    edx = e.sr32(esp + 0x18u);
    ecx = e.sr32(esp + 0x1cu);
L_b94f38:;
    x0 = X{{e.r32(0xd638e4u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x14u));
    eax = ecx;
    ecx = (u32)(ecx + ecx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, ecx);
    e.sw32(esp + 0x24u, x0.u[0]);
    if ((zf||sf!=of)) goto L_b95042;
    s1 = ld(e.srf(esp + 0x10u));
    edi = esi + 0x4u;
    ebp = edi + eax * 8;
    ebx = esi;
    edi = (u32)(edi - esi);
    e.sw32(esp + 0x2cu, eax);
    goto L_b94f7b;
L_b94f77:;
    edx = e.sr32(esp + 0x18u);
L_b94f7b:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    s2 = ld(e.srf(esp + 0x28u));
    s3 = ld(e.srf(esp + 0x24u));
    ecx = edx + ebp;
    eax = ebx;
    edx = ebp;
    if (!cf) goto L_b9500d;
    esi = e.sr32(esp + 0x1cu);
    s1 = s3;
    esi = (u32)(esi + esi);
    esi = (u32)(esi + esi);
    esi = (u32)(esi + esi);
L_b94f9c:;
    s3 = ld(e.rf(ecx));
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.rf(edx));
    e.swf(esp + 0x24u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    s4 = s3;
    s4 = xmul<PC>(s4, s2);
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s6 = xmul<PC>(s6, s1);
    s4 = xsub<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x28u, st32(s5));
    s4 = xmul<PC>(s4, s2);
    s5 = s1;
    s3 = xmul<PC>(s3, s5);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x24u, st32(s3));
    s3 = ld(e.rf(eax));
    s4 = ld(e.srf(esp + 0x28u));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.wf(ecx, st32(s4));
    ecx = (u32)(ecx + esi);
    s4 = ld(e.rf(edi + eax));
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s4 = xsub<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.wf(edx, st32(s5));
    edx = (u32)(edx + esi);
    s5 = ld(e.rf(eax));
    s3 = xadd<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.wf(eax, st32(s4));
    s3 = xadd<PC>(s3, ld(e.rf(edi + eax)));
    e.wf(edi + eax, st32(s3));
    eax = (u32)(eax + esi);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_b94f9c; }
    s3 = ld(e.srf(esp + 0x10u));
    esi = e.sr32(esp + 0x34u);
    { double T = s3; s3 = s1; s1 = T; }
L_b9500d:;
    s4 = s2;
    ebx = (u32)(ebx + 0x8u);
    s4 = xmul<PC>(s4, s0);
    ebp = (u32)(ebp + 0x8u);
    { u32 A = e.sr32(esp + 0x2cu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x2cu, R); (void)R; }
    s5 = s3;
    s5 = xmul<PC>(s5, s1);
    s4 = xsub<PC>(s4, s5);
    e.swf(esp + 0x28u, st32(s4));
    s4 = s1;
    s2 = xmul<PC>(s2, s4);
    s3 = xmul<PC>(s3, s0);
    s2 = xadd<PC>(s2, s3);
    e.swf(esp + 0x24u, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x28u, st32(s2));
    if (!zf) { e.tick(); goto L_b94f77; }
L_b95042:;
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a210u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x2cu, st32(s0));
    { u32 A = e.sr32(esp + 0x30u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x30u, R); (void)R; }
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x14u, st32(s0));
    if (!zf) { e.tick(); goto L_b94f30; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb95d30 BSP_OceanSpectrum_Advance: 290 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b95d30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x58u);
    { u8 A = e.r8(0xe130b4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    if (zf) goto L_b960af;
    eax = e.r32(ebx + 0x50u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b95d54;
    ecx = e.r32(ebx + 0x54u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_b95d59;
L_b95d54:;
    { e.retslot(esp - 4, 0xb95d59u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95d59u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95d59:;
    eax = e.r32(ebx + 0x60u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(ebx + 0x50u);
    e.sw32(esp + 0x1cu, edx);
    if (zf) goto L_b95d71;
    ecx = e.r32(ebx + 0x64u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_b95d76;
L_b95d71:;
    { e.retslot(esp - 4, 0xb95d76u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95d76u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95d76:;
    edx = e.r32(ebx + 0x60u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0xfffff7e0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x2cu, edx);
    e.sw32(esp + 0x1cu, 0xffffffe0u);
    e.sw32(esp + 0x34u, ecx);
    goto L_b95d97;
L_b95d93:;
    ecx = e.sr32(esp + 0x34u);
L_b95d97:;
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    eax = e.sr32(esp + 0x1cu);
    esi = 0x840u;
    esi = (u32)(esi - ecx);
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    eax = (u32)(eax & 0x3fu);
    ebp = 0xffffffe0u;
    { u32 A = eax; u32 R = A << 6; eax = R; }
    edi = ecx + 0x820u;
    e.swf(esp + 0x4cu, st32(s0));
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x3cu, esi);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x30u, edi);
    goto L_b95ddf;
L_b95dd3:;
    ebp = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x3cu);
    edi = e.sr32(esp + 0x30u);
L_b95ddf:;
    eax = e.sr32(esp + 0x28u);
    s0 = ld(e.rf(eax));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    ecx = e.r32(ebx + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b95e14;
    eax = e.r32(ebx + 0x14u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95e19;
L_b95e14:;
    { e.retslot(esp - 4, 0xb95e19u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95e19u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95e19:;
    ecx = e.r32(ebx + 0x10u);
    esi = (u32)(esi - ebp);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = ecx + edi * 8;
    if (zf) goto L_b95e31;
    eax = e.r32(ebx + 0x14u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95e36;
L_b95e31:;
    { e.retslot(esp - 4, 0xb95e36u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95e36u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95e36:;
    edx = e.r32(ebx + 0x10u);
    s0 = ld(e.rf(edx + esi * 8));
    eax = edx + esi * 8;
    e.swf(esp + 0x10u, st32(s0));
    esi = ebp;
    s0 = ld(e.rf(edi));
    esi = (u32)(esi & 0x3fu);
    e.swf(esp + 0x24u, st32(s0));
    esi = (u32)(esi + e.sr32(esp + 0x40u));
    s0 = ld(e.rf(eax + 0x4u));
    eax = e.r32(ebx + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = xadd<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x38u));
    s4 = s3;
    s1 = xmul<PC>(s1, s4);
    s4 = ld(e.srf(esp + 0x44u));
    s5 = s4;
    s6 = ld(e.srf(esp + 0x48u));
    s7 = s6;
    s5 = xadd<PC>(s5, s7);
    s7 = ld(e.srf(esp + 0x20u));
    s5 = xmul<PC>(s5, s7);
    { double T = s6; s6 = s1; s1 = T; }
    s5 = xsub<PC>(s6, s5);
    e.swf(esp + 0x50u, st32(s5));
    s1 = xsub<PC>(s4, s1);
    s1 = xmul<PC>(s1, s3);
    s0 = xsub<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x20u));
    s0 = xmul<PC>(s0, s2);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x54u, st32(s0));
    if (zf) goto L_b95eb7;
    ecx = e.r32(ebx + 0x24u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 3); ecx = R; }
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95ebc;
L_b95eb7:;
    { e.retslot(esp - 4, 0xb95ebcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95ebcu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95ebc:;
    eax = e.r32(ebx + 0x20u);
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    ebp = esi * 8;
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    eax = (u32)(eax + ebp);
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s0));
    ecx = e.r32(ebx + 0x20u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    if (zf) goto L_b95f0a;
    eax = e.r32(ebx + 0x24u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95f0f;
L_b95f0a:;
    { e.retslot(esp - 4, 0xb95f0fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95f0fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95f0f:;
    edi = e.r32(ebx + 0x20u);
    s0 = ld(e.rf(edi + ebp + 0x4u));
    edi = (u32)(edi + ebp);
    e.swf(esp + 0x48u, st32(s0));
    ecx = e.r32(ebx + 0x40u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(edi));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s1 = s0;
    s1 = -s1;
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xsub<PC>(s5, s4);
    e.swf(esp + 0x58u, st32(s4));
    s3 = xmul<PC>(s3, s2);
    s4 = s1;
    s0 = xmul<PC>(s0, s4);
    s0 = xsub<PC>(s3, s0);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x5cu, st32(s2));
    if (zf) goto L_b95f69;
    eax = e.r32(ebx + 0x44u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95f7a;
L_b95f69:;
    s0 = s1;
    { e.retslot(esp - 4, 0xb95f72u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95f72u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x14u));
L_b95f7a:;
    eax = e.r32(ebx + 0x40u);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    eax = (u32)(eax + ebp);
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    eax = e.sr32(esp + 0x2cu);
    s2 = ld(e.rf(eax));
    ecx = e.r32(ebx + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x48u, st32(s2));
    s2 = ld(e.srf(esp + 0x48u));
    s3 = s2;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edi));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    e.swf(esp + 0x60u, st32(s4));
    { double T = s3; s3 = s0; s0 = T; }
    s1 = xmul<PC>(s1, s3);
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x64u, st32(s0));
    if (zf) goto L_b96002;
    eax = e.r32(ebx + 0x34u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b96007;
L_b96002:;
    { e.retslot(esp - 4, 0xb96007u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb96007u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b96007:;
    eax = e.r32(ebx + 0x30u);
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    eax = (u32)(eax + ebp);
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    ecx = e.r32(ebx + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b96034;
    eax = e.r32(ebx + 0x34u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b96039;
L_b96034:;
    { e.retslot(esp - 4, 0xb96039u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb96039u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b96039:;
    ecx = e.r32(ebx + 0x30u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b9604c;
    eax = e.r32(ebx + 0x34u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b96051;
L_b9604c:;
    { e.retslot(esp - 4, 0xb96051u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb96051u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b96051:;
    e.sw32(esp + 0x30u, (u32)(e.sr32(esp + 0x30u) + 0x1u));
    eax = 0x4u;
    e.sw32(esp + 0x28u, (u32)(e.sr32(esp + 0x28u) + eax));
    e.sw32(esp + 0x2cu, (u32)(e.sr32(esp + 0x2cu) + eax));
    eax = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x20u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if ((sf!=of)) { e.tick(); goto L_b95dd3; }
    eax = e.sr32(esp + 0x34u);
    e.sw32(esp + 0x1cu, (u32)(e.sr32(esp + 0x1cu) + 0x1u));
    eax = (u32)(eax + 0x41u);
    { u32 A = eax, B = (u32)(0x820u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x34u, eax);
    if ((sf!=of)) { e.tick(); goto L_b95d93; }
    eax = ebx + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb9609fu); CallRet r = e.call(0xb95aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb9609fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_OceanSpectrum_InverseFft
    eax = ebx + 0x2cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb960acu); CallRet r = e.call(0xb95aa0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb960acu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_OceanSpectrum_InverseFft
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
L_b960af:;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb9efa0 BSP_OceanCoverageRegionVector_Resize: 95 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b9efa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x10u);
    ebp = ecx;
    { u32 A = edi, B = (u32)(e.r32(ebp + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b9efb4;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb9efb4u); CallRet r = e.call(0xb9eda0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb9efb4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanCoverageRegionVector_Reserve
L_b9efb4:;
    eax = e.r32(ebp + 0x4u);
    ebx = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b9efe1;
    ecx = eax + eax * 2;
    edx = edi;
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    edx = (u32)(edx - eax);
L_b9efc7:;
    eax = e.r32(ebp);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b9efd9;
    e.w32(eax, ebx);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebx);
    e.w32(eax + 0xcu, ebx);
L_b9efd9:;
    ecx = (u32)(ecx + 0x30u);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (!zf) { e.tick(); goto L_b9efc7; }
L_b9efe1:;
    { u32 A = edi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b9f092;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    goto L_b9eff0;
L_b9eff0:;
    ecx = e.r32(ebp);
    edx = (u32)(edx | 0xffffffffu);
    e.w32(ebp + 0x4u, (u32)(e.r32(ebp + 0x4u) + edx));
    eax = e.r32(ebp + 0x4u);
    eax = eax + eax * 2;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    esi = eax + ecx + 0x4u;
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b9f056;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b9f056;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb9f019u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb9f019u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b9f03b;
L_b9f025:;
    ecx = eax + edi;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b9f033;
    edx = e.r32(esi);
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(eax + edx));
    e.w8(ecx, (u8)edx);
L_b9f033:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b9f025; }
L_b9f03b:;
    eax = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb9f043u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb9f043u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi, edi);
    edi = e.sr32(esp + 0x14u);
    e.w32(esi + 0x8u, 0x1u);
    edx = (u32)(edx | 0xffffffffu);
L_b9f056:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_b9f06d;
    ecx = ecx;
L_b9f060:;
    eax = e.r32(esi);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_b9f068;
    e.w8(eax, (u8)ebx);
L_b9f068:;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (sf) { e.tick(); goto L_b9f060; }
L_b9f06d:;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_b9f07a;
L_b9f072:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + edx));
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_b9f072; }
L_b9f07a:;
    ecx = e.r32(esi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x4u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb9f085u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb9f085u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(ebp + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b9eff0; }
    esi = e.sr32(esp); esp += 4;
L_b9f092:;
    e.w32(ebp + 0x4u, edi);
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xba3bd0 BSP_OceanBeams_Initialize: 395 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ba3bd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc36c9u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.sw32(esp + 0x8u, ebx);
    eax = e.r32(esi + 0x2cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ba40d9;
    edx = eax + eax * 2;
    ecx = eax * 4;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + edx);
    e.w32(esi + 0xf8u, edx);
    e.w32(esi + 0xf4u, ecx);
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x64u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x34u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3c29u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0xba3c29u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 V = 0xd63ba8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    edi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3c39u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba3c39u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x18u;
    e.sw32(esp + 0x44u, ebx);
    { e.retslot(esp - 4, 0xba3c46u); CallRet r = e.call(0x535320u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3c46u, 0); eax = r.eax; edx = r.edx; }   // BSP_Material_CreateForEffectName
    ebx = eax;
    eax = e.sr32(esp + 0x1cu);
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, ebx);
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba3c72;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3c6bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3c6bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3c72u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3c72u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba3c72:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3c7cu); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba3c7cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba3c96;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3c8au); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba3c8au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3c96;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba3c96u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3c96u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba3c96:;
    { u32 V = 0xd5ec40u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3ca4u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba3ca4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    eax = esp + 0x20u;
    ebx = 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x48u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3cbfu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3cbfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = eax;
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, ebp);
    if (zf) goto L_ba3ce2;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + ebx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3cdbu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3cdbu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3ce2u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3ce2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba3ce2:;
    ecx = e.r32(0xf8d394u);
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x38u, ebx);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x40u);
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3cfcu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3cfcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x28u, eax);
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(esi + 0xf4u);
    edx = e.r32(edx + 0x5cu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3d15u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3d15u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebp = e.r32(esi + 0x24u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = eax;
    if (zf) goto L_ba3d3c;
    eax = ebp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3d28u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba3d28u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3d35;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0xba3d35u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3d35u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba3d35:;
    e.w32(esi + 0x24u, 0x0u);
L_ba3d3c:;
    ecx = edi + 0x4u;
    e.w32(esi + 0x24u, ebx);
    ebx = e.r32(0xce2220u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3d4bu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3d4bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3d57;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba3d57u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3d57u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba3d57:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(esi + 0xf8u);
    edx = e.r32(edx + 0x60u);
    { u32 V = 0x65u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3d6fu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3d6fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edi = e.r32(esi + 0x20u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = eax;
    if (zf) goto L_ba3d91;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3d7eu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3d7eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3d8a;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba3d8au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3d8au, 0); eax = r.eax; edx = r.edx; }   // 
L_ba3d8a:;
    e.w32(esi + 0x20u, 0x0u);
L_ba3d91:;
    e.w32(esi + 0x20u, ebp);
    { e.retslot(esp - 4, 0xba3d99u); CallRet r = e.call(0x533fa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3d99u, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_Create
    edi = e.sr32(esp + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.w32(esi + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3da8u); CallRet r = e.call(0xb864c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3da8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetMaterial
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3daeu); CallRet r = e.call(ebx, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3daeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3dba;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba3dbau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3dbau, 0); eax = r.eax; edx = r.edx; }   // 
L_ba3dba:;
    eax = e.r32(esi + 0x1cu);
    e.w32(eax + 0x8u, 0x4u);
    eax = e.r32(esi + 0x1cu);
    ebx = 0u;
    e.w32(eax + 0xcu, ebx);
    eax = e.r32(esi + 0xf4u);
    ecx = e.r32(esi + 0x1cu);
    e.w32(ecx + 0x10u, eax);
    eax = e.r32(esi + 0x1cu);
    e.w32(eax + 0x14u, ebx);
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x1cu);
    eax = (u32)(eax + eax);
    e.w32(ecx + 0x18u, eax);
    ecx = 0x184u;
    { e.retslot(esp - 4, 0xba3df3u); CallRet r = e.call(0xb74eb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3df3u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeModelPool_AllocateCanonicalSlot
    edi = eax;
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x2u);
    if (zf) goto L_ba3e2e;
    { u32 V = 0xd63b98u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3e13u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xba3e13u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x48u, 0x3u);
    e.sw32(esp + 0x14u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3e2cu); CallRet r = e.call(0xb75030u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3e2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GeneratedModel_Construct
    goto L_ba3e30;
L_ba3e2e:;
    eax = 0u;
L_ba3e30:;
    { u8 A = e.sr8(esp + 0x10u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x14u, eax);
    e.sw32(esp + 0x44u, 0xffffffffu);
    if (zf) goto L_ba3e61;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba3e61;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3e5au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3e5au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3e61u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3e61u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba3e61:;
    eax = e.r32(esi + 0xcu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba3e6c;
    eax = 0u;
    goto L_ba3e6f;
L_ba3e6c:;
    eax = e.r32(eax + 0x8u);
L_ba3e6f:;
    ecx = e.r32(esi + 0x14u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3e78u); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3e78u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    eax = e.r32(esi + 0x14u);
    e.w32(eax + 0x138u, (u32)(e.r32(eax + 0x138u) & 0xfffffffcu));
    ecx = e.r32(esi + 0x20u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba3e8fu); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba3e8fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edx = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ba3edc;
    goto L_ba3ea0;
L_ba3ea0:;
    ecx = edx * 4;
    e.w16(eax, (u16)ecx);
    eax = (u32)(eax + 0x2u);
    edi = ecx + 0x1u;
    e.w16(eax, (u16)edi);
    eax = (u32)(eax + 0x2u);
    ebp = ecx + 0x2u;
    e.w16(eax, (u16)ebp);
    eax = (u32)(eax + 0x2u);
    e.w16(eax, (u16)edi);
    eax = (u32)(eax + 0x2u);
    ecx = (u32)(ecx + 0x3u);
    e.w16(eax, (u16)ecx);
    eax = (u32)(eax + 0x2u);
    e.w16(eax, (u16)ebp);
    edx = (u32)(edx + 0x1u);
    eax = (u32)(eax + 0x2u);
    { u32 A = edx, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba3ea0; }
L_ba3edc:;
    ecx = e.r32(esi + 0x20u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x10u);
    { e.retslot(esp - 4, 0xba3ee6u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3ee6u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = 0xbcu;
    { e.retslot(esp - 4, 0xba3ef0u); CallRet r = e.call(0xb73b60u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3ef0u, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_AllocationContextEntry
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, 0x5u);
    if (zf) goto L_ba3f09;
    ecx = eax;
    { e.retslot(esp - 4, 0xba3f07u); CallRet r = e.call(0xb73d70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba3f07u, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_Construct
    goto L_ba3f0b;
L_ba3f09:;
    eax = 0u;
L_ba3f0b:;
    ecx = e.r32(esi + 0x24u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x4cu, 0xffffffffu);
    e.w32(esi + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3f22u); CallRet r = e.call(0xb73bb0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba3f22u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Geometry_SetVertexStream
    edx = e.r32(esi + 0x20u);
    ecx = e.r32(esi + 0x18u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3f2eu); CallRet r = e.call(0xb73b70u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3f2eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_SetIndexStream
    eax = e.r32(esi + 0x24u);
    ecx = e.r32(esi + 0x1cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3f3au); CallRet r = e.call(0xb85b80u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3f3au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_AppendVertexStream
    ecx = e.r32(esi + 0x28u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x1cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3f46u); CallRet r = e.call(0xb86650u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3f46u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_SetVertexLayout
    edx = e.r32(esi + 0x18u);
    ecx = e.r32(esi + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3f52u); CallRet r = e.call(0xb865a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3f52u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_RebuildVertexLayout
    eax = e.r32(esi + 0x1cu);
    ecx = e.r32(esi + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3f5eu); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3f5eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    s0 = ld(e.rf(0xd7a260u));
    ecx = e.r32(esi + 0x18u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xba3f7bu); CallRet r = e.call(0xb75170u, ecx, A, 4, RET_EAX, edx); e.popchk(0xba3f7bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_GeneratedModel_SetGeometry
    eax = e.r32(esi + 0x2cu);
    ecx = 0u;
    e.w32(esi + 0xe0u, eax);
    edx = 0x14u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    e.w32(esi + 0xdcu, ebx);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba3fa0u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba3fa0u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0xe4u, eax);
    eax = e.r32(esi + 0xe0u);
    ecx = 0u;
    edx = 0x4u;
    { u64 P = (u64)eax * (u32)(edx); eax = (u32)P; edx = (u32)(P >> 32); cf = of = edx != 0; }
    ecx = (ecx & 0xFFFFFF00u) | (u8)((of) ? 1 : 0);
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = (u32)(ecx | eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba3fc2u); CallRet r = e.call(0xbf55beu, ecx, A, 2, RET_EAX, edx); e.popchk(0xba3fc2u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    e.w32(esi + 0xe8u, eax);
    esp = (u32)(esp + 0x8u);
    eax = 0u;
    { u32 A = e.r32(esi + 0xe0u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_ba3fff;
    ecx = 0u;
    goto L_ba3fe0;
L_ba3fe0:;
    edx = e.r32(esi + 0xe4u);
    edi = e.r32(esi + 0xe8u);
    edx = (u32)(edx + ecx);
    e.w32(edi + eax * 4, edx);
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x14u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0xe0u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba3fe0; }
L_ba3fff:;
    x3 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    ecx = 0u;
    { u32 A = e.r32(esi + 0xe0u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    if ((cf||zf)) goto L_ba4046;
    eax = 0u;
    goto L_ba4020;
L_ba4020:;
    edx = e.r32(esi + 0xe4u);
    e.w32(edx + eax + 0xcu, x3.u[0]);
    edx = e.r32(esi + 0xe4u);
    e.w32(edx + eax + 0x10u, x3.u[0]);
    ecx = (u32)(ecx + 0x1u);
    eax = (u32)(eax + 0x14u);
    { u32 A = ecx, B = (u32)(e.r32(esi + 0xe0u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba4020; }
L_ba4046:;
    x0 = X{{e.r32(esi + 0x7cu), 0u, 0u, 0u}};
    s0 = 1.0;
    eax = e.r32(esi + 0xe0u);
    x2 = X{{e.r32(esi + 0x80u), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.w32(esi + 0xdcu, eax);
    e.sw32(esp + 0xcu, x0.u[0]);
    e.w32(esi + 0xccu, x0.u[0]);
    e.sw32(esp + 0x8u, x2.u[0]);
    e.w32(esi + 0xd0u, x2.u[0]);
    if ((cf||zf)) goto L_ba4093;
    s1 = ld(e.srf(esp + 0xcu));
    s1 = xdiv<PC>(s0, s1);
    e.wf(esi + 0xd4u, st32(s1));
    goto L_ba409b;
L_ba4093:;
    e.w32(esi + 0xd4u, x1.u[0]);
L_ba409b:;
    { float A = fbits(x2.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba40ac;
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.wf(esi + 0xd8u, st32(s0));
    goto L_ba40b6;
L_ba40ac:;
    e.w32(esi + 0xd8u, x1.u[0]);
L_ba40b6:;
    { float A = fbits(x1.u[0]), B = fbits(e.r32(esi + 0x50u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba40c9;
    x0 = X{{e.r32(0xd7a238u), 0u, 0u, 0u}};
    e.w32(esi + 0x50u, x0.u[0]);
L_ba40c9:;
    e.w32(esi + 0xf0u, x3.u[0]);
    e.w32(esi + 0xecu, x3.u[0]);
L_ba40d9:;
    ecx = e.sr32(esp + 0x34u);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb95750 BSP_OceanSpectrum_BuildInitial: 225 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b95750(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x9e0u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = ld(e.rf(esi + 0x74u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, s0);
    { u32 V = 0x1105u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x28u, 0x0u);
    s0 = xdiv<PC>(s0, e.r64f(0xcf9058u));
    e.sw8(esp + 0x9ecu, 0x1u);
    e.sw8(esp + 0x9edu, 0x0u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi + 0x78u, st32(s0));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x8cu)));
    e.wf(esi + 0x7cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb957a0u); CallRet r = e.call(0xbf0cf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb957a0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RandomState_Seed
    e.sw32(esp + 0x14u, 0xffffffe0u);
    edi = 0u;
    ebx = ebx;
L_b957b0:;
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    ebp = 0xffffffe0u;
    e.sw32(esp + 0x10u, ebp);
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    e.swf(esp + 0x18u, st32(s0));
L_b957c7:;
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x2cu;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb957deu); CallRet r = e.call(0xbf0df0u, ecx, A, 2, RET_ST0, edx); e.popchk(0xb957deu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_RandomState_NormalFloat_00bf0df0
    e.swf(esp + 0xcu, st32(s0));
    s0 = 1.0;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x2cu;
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb957f9u); CallRet r = e.call(0xbf0df0u, ecx, A, 2, RET_ST0, edx); e.popchk(0xb957f9u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_RandomState_NormalFloat_00bf0df0
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi;
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb95824u); CallRet r = e.call(0xb94ca0u, ecx, A, 2, RET_ST0, edx); e.popchk(0xb95824u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_OceanSpectrum_PhillipsTerm
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    ecx = e.r32(esi + 0x10u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0x109048cu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0x20u, st32(s0));
    if (zf) goto L_b95870;
    eax = e.r32(esi + 0x14u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 3); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95875;
L_b95870:;
    { e.retslot(esp - 4, 0xb95875u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95875u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95875:;
    eax = e.r32(esi + 0x10u);
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    eax = eax + edi * 8;
    ebp = (u32)(ebp + 0x1u);
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    edi = (u32)(edi + 0x1u);
    { u32 A = ebp, B = (u32)(0x20u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.w32(eax + 0x4u, x0.u[0]);
    e.sw32(esp + 0x10u, ebp);
    if ((zf||sf!=of)) { e.tick(); goto L_b957c7; }
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x1u));
    { u32 A = edi, B = (u32)(0x1040u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) { e.tick(); goto L_b957b0; }
    e.sw32(esp + 0x10u, 0xffffffe0u);
    edi = 0u;
    edi = edi;
L_b958c0:;
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    ebp = 0xffffffe0u;
    e.sw32(esp + 0x14u, ebp);
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0x18u, st32(s0));
L_b958e1:;
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.rf(0xcf7fe8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_b95938;
    x0 = X{{e.r32(0xcf7fe8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
L_b95938:;
    ecx = e.r32(esi + 0x60u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b9594b;
    eax = e.r32(esi + 0x64u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95950;
L_b9594b:;
    { e.retslot(esp - 4, 0xb95950u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95950u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95950:;
    s0 = ld(e.srf(esp + 0x14u));
    ecx = e.r32(esi + 0x60u);
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(ecx + edi * 4, st32(s0));
    ecx = e.r32(esi + 0x60u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b95979;
    eax = e.r32(esi + 0x64u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b9597e;
L_b95979:;
    { e.retslot(esp - 4, 0xb9597eu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb9597eu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b9597e:;
    ebp = (u32)(ebp + 0x1u);
    edi = (u32)(edi + 0x1u);
    { u32 A = ebp, B = (u32)(0x20u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ebp);
    if ((sf!=of)) { e.tick(); goto L_b958e1; }
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    { u32 A = edi, B = (u32)(0x1000u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b958c0; }
    e.sw32(esp + 0x10u, 0xffffffe0u);
    edi = 0u;
L_b959b0:;
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    ebp = 0xffffffe0u;
    e.sw32(esp + 0x14u, ebp);
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0x18u, st32(s0));
L_b959d1:;
    s0 = (double)(i32)e.sr32(esp + 0x14u);
    s0 = xmul<PC>(s0, e.r64f(0xd638e8u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = xmul<PC>(s0, e.r64f(0xcf9058u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0xcu, st32(s0));
    ecx = e.r32(esi + 0x50u);
    s0 = ld(e.srf(esp + 0xcu));
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0xcu, st32(s0));
    if (zf) goto L_b95a38;
    eax = e.r32(esi + 0x54u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95a3d;
L_b95a38:;
    { e.retslot(esp - 4, 0xb95a3du); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95a3du, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95a3d:;
    edx = e.r32(esi + 0x50u);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(edx + edi * 4, x0.u[0]);
    ecx = e.r32(esi + 0x50u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b95a5e;
    eax = e.r32(esi + 0x54u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_b95a63;
L_b95a5e:;
    { e.retslot(esp - 4, 0xb95a63u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95a63u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_b95a63:;
    ebp = (u32)(ebp + 0x1u);
    edi = (u32)(edi + 0x1u);
    { u32 A = ebp, B = (u32)(0x20u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, ebp);
    if ((sf!=of)) { e.tick(); goto L_b959d1; }
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0x1u));
    { u32 A = edi, B = (u32)(0x1000u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_b959b0; }
    eax = e.r32(esi);
    edx = e.r32(eax + 0x10u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb95a90u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb95a90u, 0); eax = r.eax; edx = r.edx; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x9e0u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb7bfd0 BSP_TypeInfo_InitializeLight: 19 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b7bfd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u8 A = e.r8(0x109010du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_b7c015;
    e.w8(0x109010du, 0x1u);
    ecx = 0x108ff90u;
    e.w32(esi + 0xcu, 0xd62f14u);
    { e.retslot(esp - 4, 0xb7bff4u); CallRet r = e.call(0xb6f110u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb7bff4u, 0); eax = r.eax; edx = r.edx; }   // BSP_TypeInfo_Initialize3dNode
    eax = e.r32(0x108ff90u);
    e.w32(esi + 0x4u, eax);
    ecx = e.r32(0x108ff94u);
    e.w32(esi + 0x8u, ecx);
    { e.retslot(esp - 4, 0xb7c00au); CallRet r = e.call(0x6fac20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb7c00au, 0); eax = r.eax; edx = r.edx; }   // BSP_TypeId_GetCounterSingleton
    ecx = e.r32(eax + 0x4u);
    edx = ecx + 0x1u;
    e.w32(eax + 0x4u, edx);
    e.w32(esi, ecx);
L_b7c015:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb7c1a0 BSP_PointLight_RemoveModelBacklink: 5 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b7c1a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = esp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1e0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7c1b0u); CallRet r = e.call(0xb7bed0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb7c1b0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ModelPointers_EraseFirstSwapLast
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb99fc0 BSP_OceanWaveField_SetUnderwaterGlow: 8 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b99fc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    s0 = ld(e.rf(eax));
    e.wf(ecx + 0x360u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ecx + 0x364u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx + 0x368u, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xba0c00 BSP_OceanWaveField_AddCoverageRegion: 566 lenh exe, ret 0x8
template <int PC, class E> CallRet l_ba0c00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc32d5u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xa8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(ebp + 0xcu);
    esi = e.r32(edi);
    e.sw32(esp + 0x28u, ecx);
    esi = (u32)(esi + 0xcu);
    { e.retslot(esp - 4, 0xba0c35u); CallRet r = e.call(0xb74310u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0c35u, 0); edx = r.edx; eax = r.eax; }   // BSP_GeneratedModel_GetCurrentType
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0c3cu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0c3cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1331;
    ecx = edi;
    e.sw32(esp + 0x5cu, 0x0u);
    { e.retslot(esp - 4, 0xba0c53u); CallRet r = e.call(0xb74650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0c53u, 0); edx = r.edx; eax = r.eax; }   // BSP_GeneratedModel_HasGeometry
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_ba1331;
    goto L_ba0c60;
L_ba0c60:;
    ecx = e.sr32(esp + 0x5cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(ebp + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0c6du); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0c6du, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ebx = 0u;
    e.sw32(esp + 0x24u, eax);
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    e.sw32(esp + 0x18u, ebx);
    ecx = eax;
    e.sw32(esp + 0xbcu, ebx);
    { e.retslot(esp - 4, 0xba0c8du); CallRet r = e.call(0xb72b40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0c8du, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_GetCount58
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_ba129a;
L_ba0c95:;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0c9fu); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0c9fu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = e.r32(eax + 0x20u);
    ecx = e.r32(eax + 0x7cu);
    { e.retslot(esp - 4, 0xba0caau); CallRet r = e.call(0xb172d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0caau, 0); edx = r.edx; eax = r.eax; }   // BSP_Effect_GetName
    edi = 0u;
    esi = eax;
    edx = esp + 0x1cu;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, edi);
    if (zf) goto L_ba0ce5;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba0ccau); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba0ccau, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x20u);
    if (zf) goto L_ba0ce5;
    eax = e.sr32(esp + 0x1cu);
    ecx = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0ce2u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0ce2u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba0ce5:;
    { u32 V = 0x7fffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce7898u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw8(esp + 0xc4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba0d00u); CallRet r = e.call(0x4bcb80u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba0d00u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_ReverseFindAnyByte
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba0d7a;
    edx = e.sr32(esp + 0x1cu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x78u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0d1cu); CallRet r = e.call(0x469840u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0d1cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeString_Substring
    esi = eax;
    ecx = esp + 0x1cu;
    { u32 A = ecx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0x2u);
    if (zf) goto L_ba0d53;
    eax = e.r32(esi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba0d38u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba0d38u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp + 0x20u);
    if (zf) goto L_ba0d53;
    edx = e.sr32(esp + 0x1cu);
    eax = e.r32(esi + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0d50u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0d50u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_ba0d53:;
    ecx = e.sr32(esp + 0x74u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0x1u);
    if (zf) goto L_ba0d7a;
    eax = e.sr32(esp + 0x70u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0d73u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0d73u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0d7au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0d7au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba0d7a:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba0def;
    { u32 V = 0xd0e65cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba0d89u); CallRet r = e.call(0xbf9440u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba0d89u, 0); eax = r.eax; edx = r.edx; }   // _strstr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba0def;
    eax = (u32)(eax - edi);
    { u32 A = eax, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba0def;
    ecx = e.sr32(esp + 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0da1u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0da1u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    ecx = e.sr32(esp + 0x18u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = eax;
    if (!zf) goto L_ba0dc5;
    eax = ecx;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_ba0dbb;
    eax = 0x1u;
L_ba0dbb:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0dc5u); CallRet r = e.call(0x73eac0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0dc5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeDwordVector_Reserve_0073eac0
L_ba0dc5:;
    edx = e.sr32(esp + 0x10u);
    eax = e.sr32(esp + 0x14u);
    eax = edx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba0dd6;
    e.w32(eax, esi);
L_ba0dd6:;
    ecx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x1u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0de5u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0de5u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0defu); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xba0defu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_ba0def:;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xbcu, 0x0u);
    if (zf) goto L_ba0e12;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0e0bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0e0bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0e12u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0e12u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_ba0e12:;
    ecx = e.sr32(esp + 0x24u);
    ebx = (u32)(ebx + 0x1u);
    { e.retslot(esp - 4, 0xba0e1eu); CallRet r = e.call(0xb72b40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0e1eu, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_GetCount58
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba0c95; }
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1247;
    ecx = e.sr32(esp + 0x24u);
    { e.retslot(esp - 4, 0xba0e3au); CallRet r = e.call(0xb73c10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0e3au, 0); eax = r.eax; edx = r.edx; }   // BSP_MeshObject_ClearDrawSectionOwners
    edi = e.sr32(ebp + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0e46u); CallRet r = e.call(0xb6e680u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0e46u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_SetParent
    esi = e.sr32(esp + 0x28u);
    ecx = e.r32(esi + 0x2bcu);
    { e.retslot(esp - 4, 0xba0e55u); CallRet r = e.call(0xba7170u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0e55u, 0); edx = r.edx; eax = r.eax; }   // BSP_TaggedLeaf_ReadDword0008_00ba7170
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0e5du); CallRet r = e.call(0xb6d890u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0e5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_PropagateRootRegistration
    eax = e.r32(esi + 0x61cu);
    esi = (u32)(esi + 0x614u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba0e82;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_ba0e7a;
    eax = 0x1u;
L_ba0e7a:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba0e82u); CallRet r = e.call(0xb9d240u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba0e82u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanPairVector_Reserve
L_ba0e82:;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(esi);
    eax = edx + ecx * 8;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba0e96;
    ecx = e.sr32(ebp + 0x8u);
    e.w32(eax, ecx);
    e.w32(eax + 0x4u, edi);
L_ba0e96:;
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ebx = 0u;
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x60u, ebx);
    if ((cf||zf)) goto L_ba1247;
    ebx = ebx;
L_ba0eb0:;
    edi = 0u;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x38u, edi);
    eax = e.sr32(esp + 0x10u);
    eax = e.r32(eax + ebx * 4);
    esi = e.r32(eax + 0x3cu);
    edx = e.sr32(ebp + 0x8u);
    x0 = X{{e.r32(0xce4970u), 0u, 0u, 0u}};
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, edx);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.r32(0xce4adcu), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xc8u, 0x3u);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xba0f0cu); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xba0f0cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    ecx = esi;
    { e.retslot(esp - 4, 0xba0f15u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0f15u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_ba0fbc;
    ecx = ecx;
L_ba0f20:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x68u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba0f2du); CallRet r = e.call(0x4768d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba0f2du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LogicalVertexStream_ReadPosition
    s0 = ld(e.srf(esp + 0x40u));
    s1 = ld(e.srf(esp + 0x6cu));
    x3 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_ba0f49;
    x2 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    goto L_ba0f4c;
L_ba0f49:;
    x2 = x3;
L_ba0f4c:;
    s1 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x64u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_ba0f68;
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    goto L_ba0f6b;
L_ba0f68:;
    x1 = x0;
L_ba0f6b:;
    s2 = ld(e.srf(esp + 0x48u));
    e.sw32(esp + 0x3cu, x1.u[0]);
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    e.sw32(esp + 0x40u, x2.u[0]);
    if ((cf||zf)) goto L_ba0f89;
    x1 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    goto L_ba0f8c;
L_ba0f89:;
    x1 = x3;
L_ba0f8c:;
    s1 = ld(e.srf(esp + 0x44u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_ba0f9c;
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
L_ba0f9c:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    ecx = esi;
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x1.u[0]);
    edi = (u32)(edi + 0x1u);
    { e.retslot(esp - 4, 0xba0fb4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0fb4u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba0f20; }
L_ba0fbc:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0xba0fc5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0fc5u, 0); eax = r.eax; edx = r.edx; }   // 
    esi = e.sr32(ebp + 0x8u);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba0fd5;
    ecx = esi;
    { e.retslot(esp - 4, 0xba0fd5u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0fd5u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ba0fd5:;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(esi + 0x120u));
    e.swf(esp + 0xa4u, st32(s0));
    s0 = ld(e.srf(esp + 0xa4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x44u, st32(s0));
    if (!zf) goto L_ba0ffe;
    ecx = esi;
    { e.retslot(esp - 4, 0xba0ffeu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba0ffeu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ba0ffe:;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(esi + 0x128u));
    e.swf(esp + 0x88u, st32(s0));
    s0 = ld(e.srf(esp + 0x88u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x48u, st32(s0));
    if (!zf) goto L_ba1027;
    ecx = esi;
    { e.retslot(esp - 4, 0xba1027u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1027u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ba1027:;
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(esi + 0x120u));
    e.swf(esp + 0x98u, st32(s0));
    s0 = ld(e.srf(esp + 0x98u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x3cu, st32(s0));
    if (!zf) goto L_ba1050;
    ecx = esi;
    { e.retslot(esp - 4, 0xba1050u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1050u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_ba1050:;
    s0 = ld(e.rf(esi + 0x128u));
    esi = e.sr32(esp + 0x10u);
    e.swf(esp + 0x94u, st32(s0));
    ecx = e.r32(esi + ebx * 4);
    s0 = ld(e.srf(esp + 0x94u));
    eax = e.r32(ecx + 0x20u);
    { u16 A = e.r16(eax + 0x34u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; sf = ((R >> 15) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 15) & 1) != 0; (void)R; }
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x3cu)));
    s1 = 1.0;
    s2 = s1;
    s0 = xdiv<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x40u)));
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x50u, st32(s0));
    if ((zf||sf!=of)) goto L_ba10a4;
    eax = e.r32(eax + 0x10u);
    goto L_ba10a6;
L_ba10a4:;
    eax = 0u;
L_ba10a6:;
    ecx = e.sr32(esp + 0x28u);
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba10b5u); CallRet r = e.call(0xb9e170u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba10b5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_OceanCoverageRegion_ReadMaskTexture
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1188;
    edi = e.sr32(esp + 0x28u);
    eax = e.r32(edi + 0x628u);
    edi = (u32)(edi + 0x620u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x78u, edi);
    if (!zf) goto L_ba10ea;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_ba10e2;
    eax = 0x1u;
L_ba10e2:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba10eau); CallRet r = e.call(0xb9eda0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba10eau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanCoverageRegionVector_Reserve
L_ba10ea:;
    eax = e.r32(edi + 0x4u);
    esi = eax + eax * 2;
    { u32 A = esi; u32 R = A << 4; esi = R; }
    { u32 A = esi, B = (u32)(e.r32(edi)); u32 R = (u32)(A + B); zf = R == 0; esi = R; (void)R; }
    e.sw32(esp + 0x7cu, esi);
    e.sw8(esp + 0xbcu, 0x4u);
    if (zf) goto L_ba1178;
    eax = e.sr32(esp + 0x2cu);
    e.w32(esi, eax);
    ecx = esi + 0x4u;
    eax = 0u;
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(ecx, eax);
    e.w32(ecx + 0x4u, eax);
    e.w32(ecx + 0x8u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1120u); CallRet r = e.call(0xb9e5d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1120u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanByteVector_Assign
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.w32(esi + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.w32(esi + 0x14u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    e.w32(esi + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    e.w32(esi + 0x1cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.w32(esi + 0x20u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.w32(esi + 0x24u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.w32(esi + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.w32(esi + 0x2cu, x0.u[0]);
L_ba1178:;
    e.w32(edi + 0x4u, (u32)(e.r32(edi + 0x4u) + 0x1u));
    esi = e.sr32(esp + 0x10u);
    e.sw8(esp + 0xbcu, 0x3u);
L_ba1188:;
    eax = e.r32(esi + ebx * 4);
    ecx = e.sr32(esp + 0x24u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1195u); CallRet r = e.call(0xb73c60u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1195u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Geometry_AppendDrawSection
    esi = e.r32(esi + ebx * 4);
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba11a2u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xba11a2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba11ae;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xba11aeu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba11aeu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba11ae:;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    esi = e.sr32(esp + 0x34u);
    e.sw8(esp + 0xbcu, 0x0u);
    if ((sf==of)) goto L_ba1204;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_ba1204;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba11ceu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba11ceu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    edi = eax;
    if ((zf||sf!=of)) goto L_ba11f5;
    ecx = e.sr32(esp + 0x30u);
    ecx = (u32)(ecx - edi);
    edx = esi;
L_ba11e0:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba11ed;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.r8(ecx + eax));
    e.w8(eax, (u8)ebx);
    ebx = e.sr32(esp + 0x60u);
L_ba11ed:;
    eax = (u32)(eax + 0x1u);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (!zf) { e.tick(); goto L_ba11e0; }
L_ba11f5:;
    ecx = e.sr32(esp + 0x30u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba11ffu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba11ffu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    goto L_ba1208;
L_ba1204:;
    edi = e.sr32(esp + 0x30u);
L_ba1208:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_ba1224;
    ecx = esi;
    eax = esi + edi;
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
L_ba1213:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba121a;
    e.w8(eax, 0x0u);
L_ba121a:;
    eax = (u32)(eax + 0x1u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_ba1213; }
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
L_ba1224:;
    if ((zf||sf!=of)) goto L_ba122d;
L_ba1226:;
    esi = (u32)(esi - 0x1u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_ba1226; }
L_ba122d:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1233u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1233u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ebx = (u32)(ebx + 0x1u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x14u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x60u, ebx);
    if (cf) { e.tick(); goto L_ba0eb0; }
L_ba1247:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_ba129a;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_ba129a;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba125bu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba125bu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ecx = e.sr32(esp + 0x18u);
    esp = (u32)(esp + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    esi = eax;
    if ((zf||sf!=of)) goto L_ba1281;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx - esi);
    edi = edi;
L_ba1270:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1279;
    edi = e.r32(edx + eax);
    e.w32(eax, edi);
L_ba1279:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_ba1270; }
L_ba1281:;
    edx = e.sr32(esp + 0x10u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba128bu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba128bu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x18u, 0x1u);
L_ba129a:;
    edx = e.sr32(esp + 0x14u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    edi = e.sr32(esp + 0x10u);
    if ((sf==of)) goto L_ba12c4;
    ecx = edx;
    eax = edi + edx * 4;
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
    ecx = ecx;
L_ba12b0:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba12ba;
    e.w32(eax, 0x0u);
L_ba12ba:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_ba12b0; }
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
L_ba12c4:;
    if ((zf||sf!=of)) goto L_ba12d1;
L_ba12c6:;
    edx = (u32)(edx - 0x1u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_ba12c6; }
    e.sw32(esp + 0x14u, edx);
L_ba12d1:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0xbcu, 0xffffffffu);
    if ((sf==of)) goto L_ba1305;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_ba1305;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba12f0u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba12f0u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba12f8u); CallRet r = e.call(0xbf6989u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba12f8u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x8u);
    edi = esi;
    e.sw32(esp + 0x18u, 0x1u);
L_ba1305:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba1313u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xba1313u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esi = e.sr32(esp + 0x60u);
    ecx = e.sr32(ebp + 0xcu);
    esi = (u32)(esi + 0x1u);
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x5cu, esi);
    { e.retslot(esp - 4, 0xba1329u); CallRet r = e.call(0xb74650u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba1329u, 0); edx = r.edx; eax = r.eax; }   // BSP_GeneratedModel_HasGeometry
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_ba0c60; }
L_ba1331:;
    eax = e.sr32(ebp + 0xcu);
    eax = e.r32(eax + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ba1354;
    ebx = e.sr32(ebp + 0x8u);
    edi = e.sr32(esp + 0x28u);
L_ba1342:;
    esi = e.r32(eax + 0x3cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba134eu); CallRet r = e.call(0xba0c00u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba134eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_OceanWaveField_AddCoverageRegion
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = esi;
    if (!zf) { e.tick(); goto L_ba1342; }
L_ba1354:;
    ecx = e.sr32(esp + 0xb4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb9e4a0 BSP_OceanWaveField_RemoveWaterRing: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b9e4a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = esp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x4f8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb9e4b0u); CallRet r = e.call(0xb9ded0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb9e4b0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanPtrVector_EraseValueSwapLast
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b9e4bf;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb9e4beu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb9e4beu, 0); eax = r.eax; edx = r.edx; }   // _free
    ecx = e.sr32(esp); esp += 4;
L_b9e4bf:;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb72a70 BSP_D3D9LogicalVertexStream_Clone: 80 lenh exe, ret 0x0
template <int PC, class E> CallRet l_b72a70(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x24u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(0xf8d394u);
    ebx = e.r32(edi);
    { e.retslot(esp - 4, 0xb72a86u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72a86u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi);
    edx = e.r32(eax + 0x1cu);
    ecx = esi;
    { e.retslot(esp - 4, 0xb72a90u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72a90u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi);
    edx = e.r32(eax + 0x20u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb72a9au); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72a9au, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebx + 0x5cu);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb72aa2u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb72aa2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebx = e.r32(esi);
    edx = e.r32(ebx + 0x20u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    edi = eax;
    { e.retslot(esp - 4, 0xb72ab1u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72ab1u, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebx + 0x10u);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb72ab9u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xb72ab9u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edx = e.r32(esi);
    ebp = e.r32(edi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebx = eax;
    eax = e.r32(edx + 0x20u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0xb72acau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72acau, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(ebp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb72ad2u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb72ad2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebp = eax;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x24u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb72addu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72addu, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(eax + 0xccu);
    edx = e.r32(esi);
    e.sw32(esp + 0x10u, eax);
    eax = e.r32(edx + 0x20u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb72af0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72af0u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = eax * e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb72afdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0xb72afdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    esp = (u32)(esp + 0xcu);
    ecx = esi;
    { e.retslot(esp - 4, 0xb72b09u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72b09u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(edi);
    eax = e.r32(edx + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0xb72b12u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb72b12u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xb83d50 BSP_Scene_RegisterLightNodeIfType: 26 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b83d50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x18u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi);
    ebx = ecx;
    { e.retslot(esp - 4, 0xb83d63u); CallRet r = e.call(0xb7aa70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb83d63u, 0); edx = r.edx; eax = r.eax; }   // BSP_Light_GetRuntimeTypeToken
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0xcu);
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb83d6bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0xb83d6bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b83d85;
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx + 0x14u;
    e.sw32(esp + 0x24u, esi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb83d85u); CallRet r = e.call(0xb83700u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb83d85u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneRegistry_InsertUnique
L_b83d85:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb7c4c0 BSP_Light_Construct: 31 lenh exe, ret 0x4
template <int PC, class E> CallRet l_b7c4c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb7c4cdu); CallRet r = e.call(0xb6f5a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xb7c4cdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Node_Construct
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi, 0xd62f58u);
    eax = 0u;
    e.w32(esi + 0x174u, eax);
    e.w32(esi + 0x178u, eax);
    e.w32(esi + 0x17cu, eax);
    e.w32(esi + 0x180u, eax);
    e.w32(esi + 0x184u, x0.u[0]);
    e.w32(esi + 0x188u, x0.u[0]);
    e.w32(esi + 0x18cu, x0.u[0]);
    e.w32(esi + 0x190u, x0.u[0]);
    e.w32(esi + 0x1a4u, x0.u[0]);
    e.w32(esi + 0x1a8u, x0.u[0]);
    e.w32(esi + 0x1acu, x0.u[0]);
    e.w32(esi + 0x1b0u, x0.u[0]);
    e.w32(esi + 0x1c4u, x1.u[0]);
    e.w32(esi + 0x1c8u, x1.u[0]);
    e.w32(esi + 0x1ccu, x1.u[0]);
    x1 = X{{e.r32(0xce7820u), 0u, 0u, 0u}};
    e.w32(esi + 0x1d0u, x0.u[0]);
    e.w32(esi + 0x1d4u, x1.u[0]);
    e.w32(esi + 0x1d8u, x0.u[0]);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xba6fb0 BSP_OceanWaveField_Create: 34 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ba6fb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc3a0bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6bcu; esp -= 4; e.sw32(esp, V); }
    esi = edx;
    edi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba6fd6u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xba6fd6u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x8u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0x0u);
    if (zf) goto L_ba7003;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xba6ff2u); CallRet r = e.call(0xba6c40u, ecx, A, 2, RET_EAX, edx); e.popchk(0xba6ff2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_OceanWaveField_Construct
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x4u);
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_ba7003:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    eax = 0u;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbbd510 BSP_CloudManager_EnsureInstanceLighting: 16 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bbd510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esi = 0u;
    { u32 A = e.r32(edi + 0x1cu), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_bbd533;
    goto L_bbd520;
L_bbd520:;
    eax = e.r32(edi + 0x18u);
    ecx = e.r32(eax + esi * 4);
    { e.retslot(esp - 4, 0xbbd52bu); CallRet r = e.call(0xbbe640u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbbd52bu, 0); eax = r.eax; edx = r.edx; }   // BSP_CloudInstance_EnsureLighting
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x1cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bbd520; }
L_bbd533:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbc9160 BSP_LightningModel_AgeAndRemoveExpired: 182 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bc9160(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc5418u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edx = 0u;
    ebx = 0u;
    ecx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, edx);
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ecx);
    eax = e.r32(esi + 0x1b0u);
    edi = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    e.sw32(esp + 0x20u, ecx);
    if ((cf||zf)) goto L_bc91f1;
L_bc91a0:;
    eax = e.r32(esi + 0x1acu);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(eax + edi * 8)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_bc91e6;
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc91d6;
    eax = ecx + ecx;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_bc91c0;
    eax = 0x1u;
L_bc91c0:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc91cau); CallRet r = e.call(0x86a220u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc91cau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeDwordVector_Reserve_0086A220
    ebx = e.sr32(esp + 0x10u);
    edx = e.sr32(esp + 0xcu);
    ecx = e.sr32(esp + 0x14u);
L_bc91d6:;
    eax = edx + ebx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc91df;
    e.w32(eax, edi);
L_bc91df:;
    ebx = (u32)(ebx + 0x1u);
    e.sw32(esp + 0x10u, ebx);
L_bc91e6:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x1b0u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc91a0; }
L_bc91f1:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    edi = 0u;
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_bc92c4;
L_bc9200:;
    ecx = e.r32(edx + edi * 4);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc9236;
    edx = e.r32(esi + 0x1b0u);
    eax = edx - 0x1u;
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc922c;
    eax = e.r32(esi + 0x1acu);
    ebp = e.r32(eax + edx * 8 - 0x8u);
    e.w32(eax + ecx * 8, ebp);
    edx = e.r32(eax + edx * 8 - 0x4u);
    e.w32(eax + ecx * 8 + 0x4u, edx);
    ebp = (u32)(ebp | 0xffffffffu);
L_bc922c:;
    e.w32(esi + 0x1b0u, (u32)(e.r32(esi + 0x1b0u) + ebp));
    edx = e.sr32(esp + 0x10u);
L_bc9236:;
    eax = e.r32(edx + edi * 4);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc92b5;
    ecx = e.r32(esi + 0x1a4u);
    edx = ecx - 0x1u;
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc92ab;
    edx = e.r32(esi + 0x1a0u);
    ecx = ecx + ecx * 2;
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    s0 = ld(e.rf(ecx + edx - 0x30u));
    ecx = ecx + edx - 0x30u;
    eax = eax + eax * 2;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    e.wf(eax + edx, st32(s0));
    eax = (u32)(eax + edx);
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
L_bc92ab:;
    e.w32(esi + 0x1a4u, (u32)(e.r32(esi + 0x1a4u) + ebp));
    edx = e.sr32(esp + 0x10u);
L_bc92b5:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc9200; }
    ecx = e.sr32(esp + 0x18u);
L_bc92c4:;
    eax = 0u;
    { u32 A = e.r32(esi + 0x1b0u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bc92f3;
    s0 = ld(e.srf(esp + 0x2cu));
L_bc92d2:;
    ecx = e.r32(esi + 0x1acu);
    s1 = ld(e.rf(ecx + eax * 8));
    ecx = ecx + eax * 8;
    s1 = xsub<PC>(s1, s0);
    eax = (u32)(eax + 0x1u);
    e.wf(ecx, st32(s1));
    { u32 A = eax, B = (u32)(e.r32(esi + 0x1b0u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc92d2; }
    ecx = e.sr32(esp + 0x18u);
L_bc92f3:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x24u, ebp);
    ebp = e.sr32(esp); esp += 4;
    if ((sf==of)) goto L_bc9344;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_bc9344;
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc9308u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc9308u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    esi = eax;
    if ((zf||sf!=of)) goto L_bc9331;
    edx = e.sr32(esp + 0xcu);
    edx = (u32)(edx - esi);
    ecx = ebx;
L_bc9320:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc9329;
    edi = e.r32(edx + eax);
    e.w32(eax, edi);
L_bc9329:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_bc9320; }
L_bc9331:;
    edx = e.sr32(esp + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc933bu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc933bu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, esi);
    edx = esi;
L_bc9344:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_bc9364;
    ecx = ebx;
    eax = edx + ebx * 4;
    { u32 A = ecx; u32 R = (u32)(0u - A); ecx = R; }
L_bc9350:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc935a;
    e.w32(eax, 0x0u);
L_bc935a:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_bc9350; }
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
L_bc9364:;
    if ((zf||sf!=of)) goto L_bc936d;
L_bc9366:;
    ebx = (u32)(ebx - 0x1u);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_bc9366; }
L_bc936d:;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc9373u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc9373u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    ecx = e.sr32(esp + 0x1cu);
    esp = (u32)(esp + 0x4u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbf02f0 BSP_StructuredReader_ReadRawBytesDebitActual: 14 lenh exe, ret 0xc
template <int PC, class E> CallRet l_bf02f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    ecx = e.r32(ecx);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x24u);
    edx = esp + 0x8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xbf0308u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xbf0308u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.sr32(esp + 0xcu);
    ecx = e.sr32(esp + 0x8u);
    e.w32(eax, (u32)(e.r32(eax) - ecx));
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xb708e0 BSP_Camera_RenderHiresTiles: 309 lenh exe, ret 0x14
template <int PC, class E> CallRet l_b708e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{}, x5{}, x6{}, x7{};
    double s0 = 0.0, s1 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc1a88u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xb4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(0xf8d394u);
    eax = e.r32(ebp);
    edx = e.r32(eax + 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw8(esp + 0x12u, 0x0u);
    e.sw32(esp + 0x34u, ebp);
    { e.retslot(esp - 4, 0xb7091au); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb7091au, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x13u, (u8)eax);
    if (zf) goto L_b7092c;
    eax = e.r32(ebp);
    edx = e.r32(eax + 0x14u);
    ecx = ebp;
    { e.retslot(esp - 4, 0xb7092cu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb7092cu, 0); eax = r.eax; edx = r.edx; }   // 
L_b7092c:;
    ecx = e.r32(ebx + 0x180u);
    { e.retslot(esp - 4, 0xb70937u); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70937u, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    esi = e.r32(eax);
    ecx = e.r32(ebx + 0x180u);
    e.sw32(esp + 0x2cu, esi);
    { e.retslot(esp - 4, 0xb70948u); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70948u, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    edi = e.r32(eax + 0x4u);
    eax = e.sr32(esp + 0xd8u);
    edx = (u32)((i32)eax >> 31);
    if (!idiv32(eax, edx, esi)) return e.trap(0xb70953u);
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x16u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, edi);
    ecx = eax;
    eax = e.sr32(esp + 0xe4u);
    edx = (u32)((i32)eax >> 31);
    if (!idiv32(eax, edx, edi)) return e.trap(0xb70967u);
    edx = e.r32(ebp);
    e.sw32(esp + 0x2cu, ecx);
    ecx = ecx * esi;
    e.sw32(esp + 0x24u, eax);
    eax = eax * edi;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x84u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb70986u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xb70986u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ebp = ebx + 0x1e0u;
    s0 = (double)(i32)e.sr32(esp + 0x24u);
    ecx = 0x10u;
    esi = ebp;
    edi = esp + 0x40u;
    s0 = xmul<PC>(s0, ld(e.rf(ebp)));
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    e.wf(ebp, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    s0 = xmul<PC>(s0, ld(e.rf(ebx + 0x1f4u)));
    e.wf(ebx + 0x1f4u, st32(s0));
    edx = eax;
    eax = e.sr32(esp + 0x24u);
    edi = 0u;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, edx);
    e.sw32(esp + 0x18u, edi);
    if ((zf||sf!=of)) goto L_b70c1c;
    ecx = eax - 0x1u;
    x0.u[0] = bitsf((float)(i32)(ecx));
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x20u, edi);
L_b709e0:;
    s0 = ld(e.srf(esp + 0x3cu));
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    s1 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x28u, edi);
    s1 = xadd<PC>(s1, s1);
    s0 = xsub<PC>(s0, s1);
    e.wf(ebx + 0x200u, st32(s0));
    if ((zf||sf!=of)) goto L_b70bfd;
    ecx = (u32)(ecx + 0xffffffffu);
    x0.u[0] = bitsf((float)(i32)(ecx));
    e.sw32(esp + 0x38u, x0.u[0]);
L_b70a10:;
    s0 = ld(e.srf(esp + 0x38u));
    esi = e.sr32(esp + 0x34u);
    s1 = (double)(i32)e.sr32(esp + 0x28u);
    ecx = esi;
    s1 = xadd<PC>(s1, s1);
    s0 = xsub<PC>(s0, s1);
    s0 = -s0;
    e.wf(ebx + 0x204u, st32(s0));
    s0 = ld(e.rf(ebp));
    e.wf(ebp, st32(s0));
    s0 = ld(e.rf(ebp + 0x4u));
    e.wf(ebp + 0x4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x8u));
    e.wf(ebp + 0x8u, st32(s0));
    s0 = ld(e.rf(ebp + 0xcu));
    e.wf(ebp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebp + 0x10u));
    e.wf(ebp + 0x10u, st32(s0));
    s0 = ld(e.rf(ebp + 0x14u));
    e.wf(ebp + 0x14u, st32(s0));
    s0 = ld(e.rf(ebp + 0x18u));
    e.wf(ebp + 0x18u, st32(s0));
    s0 = ld(e.rf(ebp + 0x1cu));
    e.wf(ebp + 0x1cu, st32(s0));
    s0 = ld(e.rf(ebp + 0x20u));
    e.wf(ebp + 0x20u, st32(s0));
    s0 = ld(e.rf(ebp + 0x24u));
    e.wf(ebp + 0x24u, st32(s0));
    s0 = ld(e.rf(ebp + 0x28u));
    e.wf(ebp + 0x28u, st32(s0));
    s0 = ld(e.rf(ebp + 0x2cu));
    e.wf(ebp + 0x2cu, st32(s0));
    s0 = ld(e.rf(ebp + 0x30u));
    e.wf(ebp + 0x30u, st32(s0));
    s0 = ld(e.rf(ebp + 0x34u));
    e.wf(ebp + 0x34u, st32(s0));
    s0 = ld(e.rf(ebp + 0x38u));
    e.wf(ebp + 0x38u, st32(s0));
    s0 = ld(e.rf(ebp + 0x3cu));
    e.wf(ebp + 0x3cu, st32(s0));
    s0 = ld(e.rf(ebp));
    e.wf(ebx + 0x2a0u, st32(s0));
    s0 = ld(e.rf(ebp + 0x4u));
    e.wf(ebx + 0x2a4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x8u));
    e.wf(ebx + 0x2a8u, st32(s0));
    s0 = ld(e.rf(ebp + 0xcu));
    e.wf(ebx + 0x2acu, st32(s0));
    s0 = ld(e.rf(ebp + 0x10u));
    e.wf(ebx + 0x2b0u, st32(s0));
    s0 = ld(e.rf(ebp + 0x14u));
    e.wf(ebx + 0x2b4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x18u));
    e.wf(ebx + 0x2b8u, st32(s0));
    s0 = ld(e.rf(ebp + 0x1cu));
    e.wf(ebx + 0x2bcu, st32(s0));
    s0 = ld(e.rf(ebp + 0x20u));
    e.wf(ebx + 0x2c0u, st32(s0));
    s0 = ld(e.rf(ebp + 0x24u));
    e.wf(ebx + 0x2c4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x28u));
    e.wf(ebx + 0x2c8u, st32(s0));
    s0 = ld(e.rf(ebp + 0x2cu));
    e.wf(ebx + 0x2ccu, st32(s0));
    s0 = ld(e.rf(ebp + 0x30u));
    e.wf(ebx + 0x2d0u, st32(s0));
    s0 = ld(e.rf(ebp + 0x34u));
    e.wf(ebx + 0x2d4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x38u));
    e.wf(ebx + 0x2d8u, st32(s0));
    s0 = ld(e.rf(ebp + 0x3cu));
    e.wf(ebx + 0x2dcu, st32(s0));
    edx = e.r32(ebx + 0x2f0u);
    edx = (u32)(edx & 0xffffff4bu);
    edx = (u32)(edx | 0x8u);
    e.w32(ebx + 0x2f0u, edx);
    eax = e.r32(esi);
    edx = e.r32(eax + 0xcu);
    { e.retslot(esp - 4, 0xb70b36u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70b36u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.sr32(esp + 0xe4u);
    { e.retslot(esp - 4, 0xb70b44u); CallRet r = e.call(e.sr32(esp + 0xe0u), ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70b44u, 0); eax = r.eax; edx = r.edx; }   // 
    e.sw8(esp + 0x12u, (u8)eax);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0xb70b51u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70b51u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = esp + 0x90u;
    { e.retslot(esp - 4, 0xb70b5du); CallRet r = e.call(0xb3f450u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70b5du, 0); edx = r.edx; eax = r.eax; }   // BSP_D3D9Surface_ConstructDefault
    eax = e.r32(esi);
    edx = e.r32(eax + 0x7cu);
    ecx = esp + 0x90u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xd0u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb70b79u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb70b79u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b70bc7;
    eax = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x2cu);
    edx = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x80u, eax);
    eax = (u32)(eax + ecx);
    ecx = e.sr32(esp + 0x14u);
    e.sw32(esp + 0x88u, eax);
    eax = edi + edx;
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x38u);
    e.sw32(esp + 0x8cu, eax);
    eax = esp + 0x80u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x98u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x90u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb70bc7u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xb70bc7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
L_b70bc7:;
    ecx = esp + 0x90u;
    e.sw32(esp + 0xccu, 0xffffffffu);
    { e.retslot(esp - 4, 0xb70bdeu); CallRet r = e.call(0xb3f4e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70bdeu, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeSurfaceOwner_Destroy
    eax = e.sr32(esp + 0x28u);
    edi = (u32)(edi + e.sr32(esp + 0x30u));
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x28u, eax);
    if ((sf!=of)) { e.tick(); goto L_b70a10; }
    eax = e.sr32(esp + 0x24u);
    edi = 0u;
L_b70bfd:;
    ecx = e.sr32(esp + 0x18u);
    edx = e.sr32(esp + 0x2cu);
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + edx));
    ecx = (u32)(ecx + 0x1u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    if ((sf!=of)) { e.tick(); goto L_b709e0; }
    edx = e.sr32(esp + 0x14u);
L_b70c1c:;
    x7 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    e.w32(ebp + 0x1cu, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.w32(ebp + 0x20u, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.w32(ebp + 0x24u, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    x2 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    x3 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    x4 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    x5 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    x6 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.w32(ebp + 0x28u, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    e.w32(ebp + 0x2cu, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x70u), 0u, 0u, 0u}};
    e.w32(ebp + 0x30u, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    e.w32(ebp, x0.u[0]);
    e.w32(ebp + 0x34u, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    e.w32(ebp + 0x38u, x7.u[0]);
    x7 = X{{e.sr32(esp + 0x7cu), 0u, 0u, 0u}};
    e.w32(ebp + 0x4u, x1.u[0]);
    e.w32(ebp + 0x8u, x2.u[0]);
    e.w32(ebp + 0xcu, x3.u[0]);
    e.w32(ebp + 0x10u, x4.u[0]);
    e.w32(ebp + 0x14u, x5.u[0]);
    e.w32(ebp + 0x18u, x6.u[0]);
    e.w32(ebp + 0x3cu, x7.u[0]);
    ecx = e.sr32(esp + 0xd4u);
    e.w32(ebx + 0x2a0u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    e.w32(ebx + 0x2bcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.w32(ebx + 0x2c0u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    e.w32(ebx + 0x2c4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.w32(ebx + 0x2c8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    e.w32(ebx + 0x2ccu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x70u), 0u, 0u, 0u}};
    e.w32(ebx + 0x2d0u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x74u), 0u, 0u, 0u}};
    e.w32(ebx + 0x2d4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x78u), 0u, 0u, 0u}};
    e.w32(ebx + 0x2a4u, x1.u[0]);
    e.w32(ebx + 0x2a8u, x2.u[0]);
    e.w32(ebx + 0x2acu, x3.u[0]);
    e.w32(ebx + 0x2b0u, x4.u[0]);
    e.w32(ebx + 0x2b4u, x5.u[0]);
    e.w32(ebx + 0x2b8u, x6.u[0]);
    e.w32(ebx + 0x2d8u, x0.u[0]);
    e.w32(ebx + 0x2dcu, x7.u[0]);
    eax = e.r32(ebx + 0x2f0u);
    eax = (u32)(eax & 0xffffff4bu);
    eax = (u32)(eax | 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(ebx + 0x2f0u, eax);
    eax = e.r32(edx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = edx;
    edx = e.r32(eax + 0x34u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb70da2u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0xb70da2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x14u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb70dafu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xb70dafu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_b70dc5;
    ecx = e.sr32(esp + 0x24u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0xcu);
    { e.retslot(esp - 4, 0xb70dc5u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb70dc5u, 0); eax = r.eax; edx = r.edx; }   // 
L_b70dc5:;
    ecx = e.sr32(esp + 0xb4u);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x2u));
    ;
    esp = (u32)(esp + 0xc0u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xbb5080 BSP_MpakProvider_MaterializeEntry: 142 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bb5080(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc436bu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x2cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = ecx;
    if ((sf==of)) goto L_bb50b9;
    esi = e.sr32(esp); esp += 4;
    eax = 0u;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x14u);
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_bb50b9:;
    eax = e.r32(ebx + 0x20u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bb50da;
    ecx = e.r32(ebx + 0x24u);
    ecx = (u32)(ecx - eax);
    eax = 0x38e38e39u;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 3); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_bb50df;
L_bb50da:;
    { e.retslot(esp - 4, 0xbb50dfu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb50dfu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb50df:;
    ecx = e.r32(ebx + 0x20u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esi + esi * 8;
    ebp = ecx + eax * 4;
    ecx = e.r32(ebx + 0x14u);
    e.w32(ebx + 0x40u, esi);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x20u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xbb50f7u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb50f7u, 0); eax = r.eax; edx = r.edx; }   // 
    esi = ebp + 0x14u;
    e.sw32(esp + 0x10u, eax);
    eax = e.r32(esi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bb510f;
    ecx = e.r32(esi + 0x8u);
    ecx = (u32)(ecx - eax);
    { u32 A = ecx; u32 R = (u32)((i32)A >> 2); zf = R == 0; ecx = R; }
    if (!zf) goto L_bb5114;
L_bb510f:;
    { e.retslot(esp - 4, 0xbb5114u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb5114u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb5114:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx);
    edi = edx;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if ((cf||zf)) goto L_bb5130;
    { e.retslot(esp - 4, 0xbb5129u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb5129u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb5130:;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, eax);
    if ((cf||zf)) goto L_bb5141;
    { e.retslot(esp - 4, 0xbb5141u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb5141u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb5141:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bb514a;
    { e.retslot(esp - 4, 0xbb514au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb514au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb514a:;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x34u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bb517f;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_bb515a;
    { e.retslot(esp - 4, 0xbb515au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb515au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb515a:;
    ecx = e.sr32(esp + 0x10u);
    { u32 A = e.r32(edi), B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_bb5171;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_bb516c;
    { e.retslot(esp - 4, 0xbb516cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb516cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb516c:;
    edi = (u32)(edi + 0x4u);
    e.tick(); goto L_bb5130;
L_bb5171:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_bb517b;
    { e.retslot(esp - 4, 0xbb517bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb517bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_bb517b:;
    edi = e.r32(edi);
    goto L_bb5183;
L_bb517f:;
    edi = e.sr32(esp + 0x14u);
L_bb5183:;
    { u8 A = e.r8(ebp + 0x10u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(ebp + 0x8u);
    if (zf) goto L_bb51f8;
    ebp = e.r32(ebp + 0xcu);
    { u32 V = 0x34u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, edi);
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbb51a2u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbb51a2u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x34u, eax);
    esi = 0u;
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    if (zf) goto L_bb51cf;
    ecx = e.r32(ebx + 0x14u);
    { u32 V = 0x10000u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4000u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xbb51cdu); CallRet r = e.call(0xbbc1d0u, ecx, A, 4, RET_EAX, edx); e.popchk(0xbb51cdu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_RawInflateStream_Construct
    esi = eax;
L_bb51cf:;
    ecx = esi;
    e.sw32(esp + 0x2cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xbb51deu); CallRet r = e.call(0xbef750u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb51deu, 0); eax = r.eax; edx = r.edx; }   // BSP_Stream_ConvertToMemory
    edx = esi + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbb51eau); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbb51eau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bb5208;
    eax = e.r32(esi);
    edx = e.r32(eax);
    ecx = esi;
    { e.retslot(esp - 4, 0xbb51f6u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xbb51f6u, 0); eax = r.eax; edx = r.edx; }   // 
    goto L_bb5208;
L_bb51f8:;
    ecx = e.r32(ebx + 0x14u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xbb5206u); CallRet r = e.call(0xbef840u, ecx, A, 4, RET_EAX, edx); e.popchk(0xbb5206u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Stream_CopyRangeToMemory
    edi = eax;
L_bb5208:;
    ecx = e.sr32(esp + 0x24u);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb86500 BSP_DrawSection_SetVertexStream: 25 lenh exe, ret 0x8
template <int PC, class E> CallRet l_b86500(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    eax = e.sr32(esp + 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + edx * 4 + 0x3cu);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b8653d;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(ecx + edx * 4 + 0x3cu, eax);
    if (zf) goto L_b86523;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86523u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb86523u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_b86523:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b8653d;
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb86531u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0xb86531u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_b8653d;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0xb8653du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb8653du, 0); eax = r.eax; edx = r.edx; }   // 
L_b8653d:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xba71c0 BSP_OceanHeightGenerator_Destruct: 361 lenh exe, ret 0x0
template <int PC, class E> CallRet l_ba71c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc3a28u; esp -= 4; e.sw32(esp, V); }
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
    e.w32(esi, 0xd63e34u);
    edi = e.r32(esi + 0x40u);
    ebp = e.r32(0xce2220u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, ebx);
    if (zf) goto L_ba720e;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba71ffu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba71ffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba720b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba720bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba720bu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba720b:;
    e.w32(esi + 0x40u, ebx);
L_ba720e:;
    edi = e.r32(esi + 0x5cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba722a;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba721bu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba721bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7227;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7227u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7227u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7227:;
    e.w32(esi + 0x5cu, ebx);
L_ba722a:;
    edi = e.r32(esi + 0x2cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7246;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7237u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7237u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7243;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7243u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7243u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7243:;
    e.w32(esi + 0x2cu, ebx);
L_ba7246:;
    edi = e.r32(esi + 0x18u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7262;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7253u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7253u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba725f;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba725fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba725fu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba725f:;
    e.w32(esi + 0x18u, ebx);
L_ba7262:;
    ecx = e.r32(esi + 0x20u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7271;
    { e.retslot(esp - 4, 0xba726eu); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba726eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x20u, ebx);
L_ba7271:;
    edi = e.r32(esi + 0x1cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba728d;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba727eu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba727eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba728a;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba728au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba728au, 0); eax = r.eax; edx = r.edx; }   // 
L_ba728a:;
    e.w32(esi + 0x1cu, ebx);
L_ba728d:;
    ecx = e.r32(esi + 0x24u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba729c;
    { e.retslot(esp - 4, 0xba7299u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7299u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x24u, ebx);
L_ba729c:;
    edi = e.r32(esi + 0x58u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba72b8;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba72a9u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba72a9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba72b5;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba72b5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba72b5u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba72b5:;
    e.w32(esi + 0x58u, ebx);
L_ba72b8:;
    ecx = e.r32(esi + 0x50u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba72c7;
    { e.retslot(esp - 4, 0xba72c4u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba72c4u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x50u, ebx);
L_ba72c7:;
    edi = e.r32(esi + 0x4cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba72e3;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba72d4u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba72d4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba72e0;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba72e0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba72e0u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba72e0:;
    e.w32(esi + 0x4cu, ebx);
L_ba72e3:;
    ecx = e.r32(esi + 0x54u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba72f2;
    { e.retslot(esp - 4, 0xba72efu); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba72efu, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x54u, ebx);
L_ba72f2:;
    edi = e.r32(esi + 0x28u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba730e;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba72ffu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba72ffu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba730b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba730bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba730bu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba730b:;
    e.w32(esi + 0x28u, ebx);
L_ba730e:;
    edi = e.r32(esi + 0x3cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba732a;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba731bu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba731bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7327;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7327u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7327u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7327:;
    e.w32(esi + 0x3cu, ebx);
L_ba732a:;
    edi = e.r32(esi + 0x64u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7346;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7337u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7337u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7343;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7343u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7343u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7343:;
    e.w32(esi + 0x64u, ebx);
L_ba7346:;
    edi = e.r32(esi + 0x60u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7362;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7353u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7353u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba735f;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba735fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba735fu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba735f:;
    e.w32(esi + 0x60u, ebx);
L_ba7362:;
    ecx = e.r32(esi + 0x38u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7371;
    { e.retslot(esp - 4, 0xba736eu); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba736eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x38u, ebx);
L_ba7371:;
    edi = e.r32(esi + 0x30u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba738d;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba737eu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba737eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba738a;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba738au); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba738au, 0); eax = r.eax; edx = r.edx; }   // 
L_ba738a:;
    e.w32(esi + 0x30u, ebx);
L_ba738d:;
    ecx = e.r32(esi + 0x34u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba739c;
    { e.retslot(esp - 4, 0xba7399u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7399u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0x34u, ebx);
L_ba739c:;
    edi = e.r32(esi + 0x78u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba73b8;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba73a9u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba73a9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba73b5;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba73b5u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba73b5u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba73b5:;
    e.w32(esi + 0x78u, ebx);
L_ba73b8:;
    edi = e.r32(esi + 0x7cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba73d4;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba73c5u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba73c5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba73d1;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba73d1u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba73d1u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba73d1:;
    e.w32(esi + 0x7cu, ebx);
L_ba73d4:;
    edi = e.r32(esi + 0x70u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba73f0;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba73e1u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba73e1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba73ed;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba73edu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba73edu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba73ed:;
    e.w32(esi + 0x70u, ebx);
L_ba73f0:;
    edi = e.r32(esi + 0x74u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba740c;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba73fdu); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba73fdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7409;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7409u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7409u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7409:;
    e.w32(esi + 0x74u, ebx);
L_ba740c:;
    edi = e.r32(esi + 0x48u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7428;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7419u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7419u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7425;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7425u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7425u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7425:;
    e.w32(esi + 0x48u, ebx);
L_ba7428:;
    edi = e.r32(esi + 0x44u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7444;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7435u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7435u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7441;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7441u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7441u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7441:;
    e.w32(esi + 0x44u, ebx);
L_ba7444:;
    edi = e.r32(esi + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba7460;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7451u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7451u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba745d;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba745du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba745du, 0); eax = r.eax; edx = r.edx; }   // 
L_ba745d:;
    e.w32(esi + 0x14u, ebx);
L_ba7460:;
    edi = e.r32(esi + 0x10u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba747c;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba746du); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba746du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba7479;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba7479u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7479u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba7479:;
    e.w32(esi + 0x10u, ebx);
L_ba747c:;
    ecx = e.r32(esi + 0xcu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba748b;
    { e.retslot(esp - 4, 0xba7488u); CallRet r = e.call(0xb6dfa0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba7488u, 0); eax = r.eax; edx = r.edx; }   // BSP_Node_UnlinkAndRelease
    e.w32(esi + 0xcu, ebx);
L_ba748b:;
    edi = e.r32(esi + 0x8u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba74a7;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba7498u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba7498u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba74a4;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba74a4u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba74a4u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba74a4:;
    e.w32(esi + 0x8u, ebx);
L_ba74a7:;
    edi = e.r32(esi + 0x68u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba74c3;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba74b4u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba74b4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba74c0;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba74c0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba74c0u, 0); eax = r.eax; edx = r.edx; }   // 
L_ba74c0:;
    e.w32(esi + 0x68u, ebx);
L_ba74c3:;
    edi = e.r32(esi + 0x6cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_ba74df;
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xba74d0u); CallRet r = e.call(ebp, ecx, A, 1, RET_EAX, edx); e.popchk(0xba74d0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_ba74dc;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0xba74dcu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba74dcu, 0); eax = r.eax; edx = r.edx; }   // 
L_ba74dc:;
    e.w32(esi + 0x6cu, ebx);
L_ba74df:;
    ecx = esi;
    e.sw32(esp + 0x1cu, 0xffffffffu);
    { e.retslot(esp - 4, 0xba74eeu); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xba74eeu, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0x14u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbbd110 BSP_CloudInstanceVector_Reserve: 38 lenh exe, ret 0x4
template <int PC, class E> CallRet l_bbd110(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0xcu);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = ecx;
    if ((sf==of)) goto L_bbd122;
    edi = 0x1u;
L_bbd122:;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_bbd16a;
    eax = edi * 4;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbd135u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbd135u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_bbd159;
    ecx = ebx;
L_bbd143:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bbd14e;
    edx = e.r32(esi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_bbd14e:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_bbd143; }
L_bbd159:;
    eax = e.r32(esi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbbd161u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbbd161u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
    e.w32(esi, ebx);
    e.w32(esi + 0x8u, edi);
    ebx = e.sr32(esp); esp += 4;
L_bbd16a:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xbc5220 BSP_CloudRenderModelPool_Construct: 68 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bc5220(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc526eu; esp -= 4; e.sw32(esp, V); }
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
    if (zf) goto L_bc525e;
    e.w32(eax + 0x4u, esi);
L_bc525e:;
    e.w32(0xe188b4u, esi);
    edi = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ebx);
    e.w32(esi, 0xd648d8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc5278u); CallRet r = e.call(e.r32(0xce220cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc5278u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, ebx);
    e.w32(esi + 0x28u, ebx);
    e.w32(esi + 0x2cu, ebx);
    e.w32(esi + 0x30u, ebx);
    eax = 0x20u;
    e.w32(esi + 0x34u, 0xffffffffu);
    { u32 A = e.r32(esi + 0x30u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw8(esp + 0x18u, 0x2u);
    if (!cf) goto L_bc52df;
    { u32 V = 0x80u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc52a7u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc52a7u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bc52cc;
    ecx = edi;
L_bc52b5:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc52c1;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_bc52c1:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc52b5; }
L_bc52cc:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_bc52dc;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc52d9u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc52d9u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_bc52dc:;
    e.w32(esi + 0x28u, edi);
L_bc52df:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xbc7310 BSP_LightningModelPool_Allocate: 109 lenh exe, ret 0x0
template <int PC, class E> CallRet l_bc7310(E& e, u32 ecx, u32 edx, u32 esp) {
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7320u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7320u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
    { u32 A = e.r32(esi + 0x34u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc73c2;
    eax = e.r32(esi + 0x2cu);
    { u32 V = 0xe14u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7340u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7340u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc7356;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7352u); CallRet r = e.call(0xbc6b40u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7352u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LightningModelPool_InitBlock
    ebp = eax;
    goto L_bc7358;
L_bc7356:;
    ebp = 0u;
L_bc7358:;
    eax = e.r32(esi + 0x30u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc73ac;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7374u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7374u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_bc7399;
    ecx = edi;
L_bc7382:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc738e;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_bc738e:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc7382; }
L_bc7399:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc73a9;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc73a6u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xbc73a6u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_bc73a9:;
    e.w32(esi + 0x28u, edi);
L_bc73ac:;
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x28u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_bc73bb;
    e.w32(eax, ebp);
L_bc73bb:;
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
L_bc73c2:;
    ecx = e.r32(esi + 0x28u);
    eax = e.r32(esi + 0x34u);
    eax = e.r32(ecx + eax * 4);
    e.w16(eax + 0xe10u, (u16)(e.r16(eax + 0xe10u) + 0xffffu));
    ecx = (u32)e.r16(eax + 0xe10u);
    edi = (u32)(u16)ecx;
    edi = (u32)e.r16(eax + edi * 2 + 0xe00u);
    edi = edi * 0x1c0u;
    edi = (u32)(edi + eax);
    { u16 A = (u16)ecx, B = (u16)((u16)ecx); u16 R = (u16)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc743b;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(esi + 0x34u, edx);
    if (!cf) goto L_bc743b;
    ecx = e.r32(esi + 0x28u);
    ecx = ecx + eax * 4;
    goto L_bc7410;
L_bc7410:;
    ebp = e.r32(ecx);
    { u16 A = e.r16(ebp + 0xe10u), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_bc7438;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_bc7410; }
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7431u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7431u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_bc7438:;
    e.w32(esi + 0x34u, eax);
L_bc743b:;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xbc7445u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0xbc7445u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace rr
