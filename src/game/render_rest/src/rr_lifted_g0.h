#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "rr_lift.h"
namespace rr {

// 0x70a710 BSP_FlagCloth_LockVertexBuffer: 276 lenh exe, ret 0x0
template <int PC, class E> CallRet l_70a710(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc846e0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    eax = e.r32(0xf8c274u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax + 0x30u);
    ebp = 0u;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    esi = ecx;
    e.sw32(esp + 0x1cu, 0xce37fcu);
    e.sw32(esp + 0x20u, edi);
    if (zf) goto L_70a752;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70a74eu); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x70a74eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
L_70a752:;
    ecx = e.r32(esi + 0x78u);
    eax = e.r32(esi + 0x4u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x10u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70a768u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x70a768u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_70a777;
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0xffffffffu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70a777u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x70a777u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_70a777:;
    edi = e.r32(esi + 0x8u);
    ecx = 0u;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_70aa16;
    s0 = 1.0;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s1 = 0.0;
    eax = (eax & 0xFFFFFF00u) | (u8)(0xffu);
    s0 = xsub<PC>(s0, s1);
    e.sw8(esp + 0xeu, (u8)eax);
    s2 = e.r64f(0xd7a280u);
    e.sw8(esp + 0xdu, (u8)eax);
    e.sw8(esp + 0xcu, (u8)eax);
    e.sw8(esp + 0xfu, (u8)eax);
    e.sw8(esp + 0x12u, (u8)eax);
    e.sw8(esp + 0x11u, (u8)eax);
    e.sw8(esp + 0x10u, (u8)eax);
    e.sw8(esp + 0x13u, (u8)eax);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
L_70a7bc:;
    edx = e.r32(esi + 0x78u);
    s3 = ld(e.rf(edi));
    eax = e.r32(edx + 0xcu);
    eax = eax * ecx;
    eax = (u32)(eax + e.r32(edx + 0x10u));
    eax = (u32)(eax + e.r32(edx + 0x8u));
    e.wf(eax, st32(s3));
    s3 = ld(e.rf(edi + 0x4u));
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.rf(edi + 0x8u));
    e.wf(eax + 0x8u, st32(s3));
    eax = e.r32(esi + 0x1cu);
    s3 = ld(e.rf(eax + ebp));
    edx = e.r32(esi + 0x78u);
    s3 = -s3;
    eax = (u32)(eax + ebp);
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.rf(eax + 0x4u));
    s3 = -s3;
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.rf(eax + 0x8u));
    eax = e.r32(edx + 0xcu);
    s3 = -s3;
    eax = eax * ecx;
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.srf(esp + 0x1cu));
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    eax = (u32)(eax + e.r32(edx + 0x1cu));
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x18u, st32(s3));
    eax = (u32)(eax + e.r32(edx + 0x8u));
    s3 = ld(e.srf(esp + 0x20u));
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.srf(esp + 0x1cu));
    e.wf(eax, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.srf(esp + 0x20u));
    e.wf(eax + 0x8u, st32(s3));
    ebx = e.r32(esi + 0x78u);
    edx = e.r32(esi + 0x4u);
    s3 = ld(e.rf(edi));
    eax = e.r32(ebx + 0xcu);
    edx = (u32)(edx + ecx);
    eax = eax * edx;
    eax = (u32)(eax + e.r32(ebx + 0x10u));
    eax = (u32)(eax + e.r32(ebx + 0x8u));
    e.wf(eax, st32(s3));
    s3 = ld(e.rf(edi + 0x4u));
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.rf(edi + 0x8u));
    e.wf(eax + 0x8u, st32(s3));
    eax = e.r32(esi + 0x1cu);
    s3 = ld(e.rf(eax + ebp));
    ebx = e.r32(esi + 0x78u);
    edx = e.r32(esi + 0x4u);
    s3 = xmul<PC>(s3, s2);
    eax = (u32)(eax + ebp);
    edx = (u32)(edx + ecx);
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.rf(eax + 0x4u));
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.rf(eax + 0x8u));
    eax = e.r32(ebx + 0xcu);
    eax = eax * edx;
    s3 = xmul<PC>(s3, s2);
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x20u));
    eax = (u32)(eax + e.r32(ebx + 0x1cu));
    eax = (u32)(eax + e.r32(ebx + 0x8u));
    e.wf(eax, st32(s3));
    s3 = ld(e.srf(esp + 0x1cu));
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    e.wf(eax + 0x8u, st32(s3));
    ebx = e.r32(esi + 0x3cu);
    eax = ecx;
    edx = (u32)((i32)eax >> 31);
    if (!idiv32(eax, edx, ebx)) return e.trap(0x70a8aeu);
    ebx = (u32)(ebx + 0xffffffffu);
    e.sw32(esp + 0x20u, edx);
    s3 = (double)(i32)e.sr32(esp + 0x20u);
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x1cu, eax);
    s3 = xdiv<PC>(s3, (double)(i32)e.sr32(esp + 0x20u));
    eax = e.r32(esi + 0x40u);
    eax = (u32)(eax - 0x1u);
    e.sw32(esp + 0x20u, eax);
    edx = e.r32(esi + 0x78u);
    eax = e.r32(edx + 0xcu);
    e.swf(esp + 0x18u, st32(s3));
    eax = eax * ecx;
    s3 = (double)(i32)e.sr32(esp + 0x1cu);
    s3 = xdiv<PC>(s3, (double)(i32)e.sr32(esp + 0x20u));
    eax = (u32)(eax + e.r32(edx + 0x28u));
    eax = (u32)(eax + e.r32(edx + 0x8u));
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.rf(esi + 0x64u));
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.rf(esi + 0x6cu));
    s4 = ld(e.srf(esp + 0x20u));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xdiv<PC>(s4, s0);
    s5 = ld(e.srf(esp + 0x18u));
    s5 = xsub<PC>(s5, s1);
    s4 = xmul<PC>(s4, s5);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.rf(esi + 0x68u));
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.rf(esi + 0x70u));
    s4 = ld(e.srf(esp + 0x20u));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    s4 = xdiv<PC>(s4, s0);
    s5 = ld(e.srf(esp + 0x1cu));
    s5 = xsub<PC>(s5, s1);
    s4 = xmul<PC>(s4, s5);
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    e.wf(eax, st32(s3));
    s3 = ld(e.srf(esp + 0x1cu));
    e.wf(eax + 0x4u, st32(s3));
    eax = e.r32(esi + 0x78u);
    edx = e.r32(eax + 0x34u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_70a961;
    ebx = e.r32(eax + 0xcu);
    ebx = ebx * ecx;
    ebx = (u32)(ebx + e.r32(eax + 0x8u));
    eax = e.sr32(esp + 0x10u);
    e.w32(ebx + edx, eax);
    goto L_70a98a;
L_70a961:;
    edx = e.r32(eax + 0xcu);
    ebx = e.r32(eax + 0x38u);
    edx = edx * ecx;
    edx = (u32)(edx + e.r32(eax + 0x8u));
    e.w32(edx + ebx, x0.u[0]);
    ebx = e.r32(eax + 0x3cu);
    e.w32(edx + ebx, x0.u[0]);
    ebx = e.r32(eax + 0x40u);
    e.w32(edx + ebx, x0.u[0]);
    eax = e.r32(eax + 0x44u);
    e.w32(edx + eax, x0.u[0]);
L_70a98a:;
    ebx = e.r32(esi + 0x78u);
    edx = e.r32(esi + 0x4u);
    eax = e.r32(ebx + 0xcu);
    x1 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    edx = (u32)(edx + ecx);
    eax = eax * edx;
    eax = (u32)(eax + e.r32(ebx + 0x28u));
    eax = (u32)(eax + e.r32(ebx + 0x8u));
    e.w32(eax, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x1.u[0]);
    eax = e.r32(esi + 0x78u);
    edx = e.r32(esi + 0x4u);
    ebx = e.r32(eax + 0x34u);
    edx = (u32)(edx + ecx);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = e.r32(eax + 0xcu);
    if ((sf!=of)) goto L_70a9d7;
    ebx = ebx * edx;
    ebx = (u32)(ebx + e.r32(eax + 0x8u));
    edx = e.sr32(esp + 0x14u);
    eax = e.r32(eax + 0x34u);
    e.w32(ebx + eax, edx);
    goto L_70a9fd;
L_70a9d7:;
    ebx = ebx * edx;
    ebx = (u32)(ebx + e.r32(eax + 0x8u));
    edx = e.r32(eax + 0x38u);
    e.w32(ebx + edx, x0.u[0]);
    edx = e.r32(eax + 0x3cu);
    e.w32(ebx + edx, x0.u[0]);
    edx = e.r32(eax + 0x40u);
    e.w32(ebx + edx, x0.u[0]);
    eax = e.r32(eax + 0x44u);
    e.w32(ebx + eax, x0.u[0]);
L_70a9fd:;
    ecx = (u32)(ecx + 0x1u);
    edi = (u32)(edi + 0xcu);
    ebp = (u32)(ebp + 0xcu);
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_70a7bc; }
    ebx = e.sr32(esp); esp += 4;
L_70aa16:;
    ecx = e.r32(0xf8c274u);
    edi = e.r32(ecx + 0x30u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x1cu, 0xce37fcu);
    e.sw32(esp + 0x20u, edi);
    if (zf) goto L_70aa3a;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70aa36u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x70aa36u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0x1u));
L_70aa3a:;
    esi = e.r32(esi + 0x78u);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    ecx = esi;
    e.sw32(esp + 0x2cu, 0x1u);
    { e.retslot(esp - 4, 0x70aa4eu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x70aa4eu, 0); eax = r.eax; edx = r.edx; }   // 
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_70aa5d;
    e.w32(edi + 0x18u, (u32)(e.r32(edi + 0x18u) + 0xffffffffu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70aa5du); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x70aa5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_70aa5d:;
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x78c890 BSP_OceanWaveField_SampleHeight: 49 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_78c890(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0xf9u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_78c8a8;
    s0 = 0.0;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
L_78c8a8:;
    s0 = ld(e.rf(esi + 0xb4u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0xcu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.sw64f(esp + 0x14u, s0);
    s1 = ld(e.srf(esp + 0xcu));
    e.sw64f(esp + 0xcu, s1);
    e.sw64f(esp, s0);
    s0 = std::floor(e.sr64f(esp));
    e.swf(esp + 0x20u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(e.sr64f(esp + 0x18u), s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = e.sr64f(esp + 0x10u);
    e.sw64f(esp, s0);
    s0 = std::floor(e.sr64f(esp));
    ecx = e.r32(esi + 0xbcu);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    esp = (u32)(esp + 0x4u);
    s0 = xsub<PC>(e.sr64f(esp + 0xcu), s0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x78c92du); CallRet r = e.call(0xb960c0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x78c92du, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_OceanSpectrum_SampleGrid
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x24u)));
    esi = e.sr32(esp); esp += 4;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0x40ef40 DYN_ConvexHull_FilteredSupportVertex_0040EF40: 289 lenh exe, ret 0x8
template <int PC, class E> CallRet l_40ef40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x20u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp | 0xffffffffu);
    edi = 0u;
    { u32 A = e.sr32(esp + 0x30u), B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_40f1b8;
    eax = e.sr32(esp + 0x34u);
    eax = e.r32(eax);
    eax = (u32)(eax + 0x8u);
    e.sw32(esp + 0x18u, eax);
    eax = 0xfffffff8u;
    eax = (u32)(eax - edx);
    e.sw32(esp + 0x1cu, eax);
    eax = 0x4u;
    eax = (u32)(eax - edx);
    e.sw32(esp + 0x24u, eax);
    eax = 0x10u;
    eax = (u32)(eax - edx);
    e.sw32(esp + 0x28u, eax);
    eax = 0xffffffecu;
    eax = (u32)(eax - edx);
    esi = ebp - 0xbu;
    ecx = edx + 0x14u;
    e.sw32(esp + 0x20u, eax);
L_40ef95:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.r32(eax - 0x8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f017;
    { u32 A = ebp, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f00e;
    s0 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(ebx));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx - 0x14u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(ecx - 0x10u));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(ecx - 0xcu));
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = ld(e.rf(esi + edx + 0x4u));
    s0 = xmul<PC>(s0, s4);
    s4 = ld(e.rf(esi + edx));
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s3);
    s2 = xmul<PC>(s2, ld(e.rf(esi + edx + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_40f017;
L_40f00e:;
    eax = e.sr32(esp + 0x20u);
    ebp = edi;
    esi = eax + ecx;
L_40f017:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.r32(eax - 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f099;
    { u32 A = ebp, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f08f;
    s0 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(ebx));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx - 0x8u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(ecx - 0x4u));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(ecx));
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = ld(e.rf(esi + edx + 0x4u));
    s0 = xmul<PC>(s0, s4);
    s4 = ld(e.rf(esi + edx));
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s3);
    s2 = xmul<PC>(s2, ld(e.rf(esi + edx + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_40f099;
L_40f08f:;
    eax = e.sr32(esp + 0x1cu);
    ebp = edi + 0x1u;
    esi = eax + ecx;
L_40f099:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.r32(eax), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f11b;
    { u32 A = ebp, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f111;
    s0 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(ebx));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(ecx + 0x8u));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(ecx + 0xcu));
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = ld(e.rf(esi + edx + 0x4u));
    s0 = xmul<PC>(s0, s4);
    s4 = ld(e.rf(esi + edx));
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s3);
    s2 = xmul<PC>(s2, ld(e.rf(esi + edx + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_40f11b;
L_40f111:;
    eax = e.sr32(esp + 0x24u);
    ebp = edi + 0x2u;
    esi = eax + ecx;
L_40f11b:;
    eax = e.sr32(esp + 0x18u);
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f19e;
    { u32 A = ebp, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f194;
    s0 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(ebx));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x10u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(ecx + 0x14u));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(ecx + 0x18u));
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s2; s2 = T; }
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = ld(e.rf(esi + edx + 0x4u));
    s0 = xmul<PC>(s0, s4);
    s4 = ld(e.rf(esi + edx));
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s1 = xadd<PC>(s1, s3);
    s2 = xmul<PC>(s2, ld(e.rf(esi + edx + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_40f19e;
L_40f194:;
    eax = e.sr32(esp + 0x28u);
    ebp = edi + 0x3u;
    esi = eax + ecx;
L_40f19e:;
    eax = e.sr32(esp + 0x30u);
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0x10u));
    edi = (u32)(edi + 0x4u);
    eax = (u32)(eax + 0xfffffffdu);
    ecx = (u32)(ecx + 0x30u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_40ef95; }
L_40f1b8:;
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x30u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_40f285;
    ecx = e.sr32(esp + 0x34u);
    eax = e.r32(ecx);
    ecx = eax + edi * 4;
    eax = edi + edi * 2;
    esi = ebp + ebp * 2;
    esi = (u32)(esi + esi);
    e.sw32(esp + 0x34u, ecx);
    ecx = edx + eax * 4 + 0x8u;
    eax = 0xfffffff8u;
    esi = (u32)(esi + esi);
    eax = (u32)(eax - edx);
    e.sw32(esp + 0x1cu, eax);
L_40f1f0:;
    eax = e.sr32(esp + 0x34u);
    { u32 A = e.r32(eax), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f270;
    { u32 A = ebp, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40f267;
    s0 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ebx));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(ecx - 0x4u));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(ecx - 0x8u));
    s3 = ld(e.srf(esp + 0xcu));
    s4 = s3;
    s2 = xmul<PC>(s2, s4);
    { double T = s3; s3 = s0; s0 = T; }
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s4 = xmul<PC>(s4, ld(e.rf(ecx)));
    s2 = xadd<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    s4 = ld(e.rf(esi + edx + 0x4u));
    s1 = xmul<PC>(s1, s4);
    s4 = ld(e.rf(esi + edx));
    s0 = xmul<PC>(s0, s4);
    { double T = s3; s3 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s3);
    s2 = xmul<PC>(s2, ld(e.rf(esi + edx + 0x8u)));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_40f270;
L_40f267:;
    eax = e.sr32(esp + 0x1cu);
    ebp = edi;
    esi = ecx + eax;
L_40f270:;
    e.sw32(esp + 0x34u, (u32)(e.sr32(esp + 0x34u) + 0x4u));
    edi = (u32)(edi + 0x1u);
    ecx = (u32)(ecx + 0xcu);
    { u32 A = edi, B = (u32)(e.sr32(esp + 0x30u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_40f1f0; }
L_40f285:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = ebp;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x78cf20 BSP_GameWorld_SampleWaterHeight: 24 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_78cf20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    s0 = ld(e.srf(esp + 0x10u));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    esi = ecx;
    s0 = ld(e.srf(esp + 0x18u));
    ecx = e.r32(esi + 0xa8u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x78cf43u); CallRet r = e.call(0x78c890u, ecx, A, 2, RET_ST0, edx); e.popchk(0x78cf43u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_OceanWaveField_SampleHeight
    ecx = e.r32(esi + 0xa8u);
    e.sw64f(esp + 0x4u, s0);
    s0 = ld(e.srf(esp + 0x14u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x78cf64u); CallRet r = e.call(0xb9cf50u, ecx, A, 2, RET_ST0, edx); e.popchk(0x78cf64u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_OceanWaveField_CoverageMask
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x4u));
    esi = e.sr32(esp); esp += 4;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0x834820 BSP_UnitInstance_UpdateBowWave: 169 lenh exe, ret 0x4
template <int PC, class E> CallRet l_834820(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x38u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x9e8u);
    eax = edi;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_834a66;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_834a66;
    eax = e.r32(0xe188a8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_834a66;
    { u32 A = e.r32(eax + 0x19f0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_834a66;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_83486f;
    { e.retslot(esp - 4, 0x83486fu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x83486fu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_83486f:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebx = esi + 0xccu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x1054u;
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x834887u); CallRet r = e.call(0x439820u, ecx, A, 2, RET_EAX, edx); e.popchk(0x834887u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformProjectPoint
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_834897;
    ecx = esi;
    { e.retslot(esp - 4, 0x834897u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x834897u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_834897:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esi + 0x1060u;
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8348a9u); CallRet r = e.call(0x439820u, ecx, A, 2, RET_EAX, edx); e.popchk(0x8348a9u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformProjectPoint
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x19f0u);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp + 0x14u, s0);
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x8348d8u); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x8348d8u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    s1 = ld(e.srf(esp + 0x18u));
    ebx = e.sr32(esp); esp += 4;
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = e.sr64f(esp + 0x8u);
    s0 = xdiv<PC>(s0, s2);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x1cu, st32(s3));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x30u));
    s3 = ld(e.srf(esp + 0x18u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x24u, st32(s3));
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = ld(e.srf(esp + 0x8u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x10u, st32(s4));
    s4 = ld(e.srf(esp + 0x20u));
    s4 = xmul<PC>(s4, s3);
    e.swf(esp + 0x14u, st32(s4));
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    s2 = xadd<PC>(s2, s1);
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = ld(e.srf(esp + 0x38u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_834971;
    { double T = s2; s2 = s0; s0 = T; }
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_83497f;
    { double T = s2; s2 = s0; s0 = T; }
L_834971:;
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_834992;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_834996;
    goto L_834985;
L_83497f:;
L_834985:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x9f8u, x0.u[0]);
    goto L_8349c0;
L_834992:;
    s0 = s1;
L_834996:;
    s0 = ld(e.rf(esi + 0x9f8u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.wf(esi + 0x9f8u, st32(s0));
    s1 = e.r64f(0xce3d40u);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_834a5f;
L_8349c0:;
    ecx = edi;
    { e.retslot(esp - 4, 0x8349c7u); CallRet r = e.call(0x866b70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x8349c7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EffectHandle_RequestStop
    edx = e.r32(esi);
    eax = e.r32(edx + 0x38u);
    ecx = esi;
    { e.retslot(esp - 4, 0x8349d0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8349d0u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.wf(edi + 0x54u, st32(s0));
    s0 = ld(e.rf(esi + 0x984u));
    edx = esp + 0x34u;
    e.wf(edi + 0x58u, st32(s0));
    ecx = e.r32(esi + 0x538u);
    s0 = ld(e.rf(ecx + 0x500u));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = 1.0;
    ecx = edi;
    s0 = xdiv<PC>(s1, s0);
    e.wf(edi + 0x50u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x8349fbu); CallRet r = e.call(0x4842c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x8349fbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointEffect_SetWorldPoint
    ecx = esi;
    { e.retslot(esp - 4, 0x834a02u); CallRet r = e.call(0x42d7e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x834a02u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetWorldMatrix
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    x1 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    x2 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.w32(edi + 0x68u, x0.u[0]);
    e.w32(edi + 0x6cu, x1.u[0]);
    e.w32(edi + 0x70u, x2.u[0]);
    e.w32(edi + 0x2cu, 0x0u);
    esi = e.r32(esi + 0x538u);
    x0 = X{{e.r32(esi + 0xa4u), 0u, 0u, 0u}};
    x1 = X{{e.r32(esi + 0xa8u), 0u, 0u, 0u}};
    x2 = X{{e.r32(esi + 0xa0u), 0u, 0u, 0u}};
    eax = (u32)(eax + 0x20u);
    e.w32(edi + 0x74u, x0.u[0]);
    e.w32(edi + 0x78u, x1.u[0]);
    e.w32(edi + 0x7cu, x2.u[0]);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_834a5f:;
    ecx = edi;
    { e.retslot(esp - 4, 0x834a66u); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x834a66u, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
L_834a66:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4b4d80 BSP_Lighting_DirectionFromAngles: 33 lenh exe, ret 0x8
template <int PC, class E> CallRet l_4b4d80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x1cu);
    eax = ecx;
    s0 = ld(e.srf(esp + 0x20u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp, st32(s0));
    s0 = ld(e.srf(esp));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x8u, st32(s0));
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x20u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.w32(eax + 0x4u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.wf(eax + 0x8u, st32(s0));
    esp = (u32)(esp + 0x1cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x4768d0 BSP_LogicalVertexStream_ReadPosition: 178 lenh exe, ret 0x8
template <int PC, class E> CallRet l_4768d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_476b18;
    eax = e.r32(esi + 0x14u);
    eax = (u32)(eax + 0xfffffffeu);
    { u32 A = eax, B = (u32)(0xeu); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_476ac6;
    eax = (u32)e.r8(eax + 0x476b68u);
    switch (e.r32(eax * 4 + 0x476b44u)) { case 0x4768fdu: goto L_4768fd; case 0x476930u: goto L_476930; case 0x47695bu: goto L_47695b; case 0x476991u: goto L_476991; case 0x4769b4u: goto L_4769b4; case 0x4769f6u: goto L_4769f6; case 0x476a5fu: goto L_476a5f; case 0x476aabu: goto L_476aab; case 0x476ac6u: goto L_476ac6; default: return e.trap(0x4768f6u); }
L_4768fd:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x10u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_476ac6;
L_476930:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x10u));
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    eax = 0u;
L_476940:;
    edx = (u32)e.r8(eax + ecx);
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp + eax * 4 + 0x4u, x0.u[0]);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_476940; }
    goto L_476ac6;
L_47695b:;
    ecx = e.r32(esi + 0xcu);
    s0 = e.r64f(0xce4b48u);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x10u));
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    eax = 0u;
L_476971:;
    edx = (u32)e.r8(eax + ecx);
    e.sw32(esp + 0x18u, edx);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    s1 = (double)(i32)e.sr32(esp + 0x18u);
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + eax * 4, st32(s1));
    if (cf) { e.tick(); goto L_476971; }
    goto L_476ac6;
L_476991:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x10u));
    edx = e.r32(esi + 0x8u);
    eax = esp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + ecx * 4);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4769afu); CallRet r = e.call(0x475f80u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4769afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vertex_UnpackNineBitTriple
    goto L_476ac6;
L_4769b4:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x10u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(i32)(int16_t)(u16)ecx;
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    x0.u[0] = bitsf((float)(i32)(edx));
    ecx = (u32)(i32)(int16_t)(u16)ecx;
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = (u32)(i32)(int16_t)(u16)eax;
    x0.u[0] = bitsf((float)(i32)(ecx));
    e.sw32(esp + 0x8u, x0.u[0]);
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_476ac6;
L_4769f6:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x10u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(i32)(int16_t)(u16)ecx;
    e.sw32(esp + 0x18u, edx);
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    ecx = (u32)(i32)(int16_t)(u16)ecx;
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, ecx);
    e.swf(esp + 0x4u, st32(s0));
    edx = (u32)(i32)(int16_t)(u16)eax;
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, edx);
    e.swf(esp + 0x8u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = e.r64f(0xce5f98u);
L_476a43:;
    s0 = xdiv<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0xcu)), s0);
    e.swf(esp + 0xcu, st32(s0));
    goto L_476ac6;
L_476a5f:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x10u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(u16)ecx;
    e.sw32(esp + 0x18u, edx);
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    eax = (u32)(u16)eax;
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, ecx);
    e.swf(esp + 0x4u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, eax);
    e.swf(esp + 0x8u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = e.r64f(0xce5f90u);
    e.tick(); goto L_476a43;
L_476aab:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x10u));
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    edx = esp + 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x476ac6u); CallRet r = e.call(0xa4c2aeu, ecx, A, 3, RET_EAX, edx); e.popchk(0x476ac6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
L_476ac6:;
    eax = e.r32(esi + 0x18u);
    ecx = e.r32(esi + 0x50u);
    { u32 A = eax; u32 R = A << 5; eax = R; }
    s0 = ld(e.rf(eax + ecx));
    eax = (u32)(eax + ecx);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    esi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x10u)));
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x14u)));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x18u)));
    eax = e.sr32(esp + 0x10u);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(eax + 0x8u, st32(s0));
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_476b18:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x10u));
    eax = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    esi = e.sr32(esp); esp += 4;
    s0 = ld(e.rf(ecx));
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax + 0x8u, st32(s0));
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x40c790 DYN_ConvexHull_StableSupportVertex_0040C790: 256 lenh exe, ret 0xc
template <int PC, class E> CallRet l_40c790(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xbcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_40c7a0:;
    ebp = e.sr32(esp + 0xd4u);
    eax = e.sr32(esp + 0xd0u);
    edx = e.sr32(esp + 0xccu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ebx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x40c7beu); CallRet r = e.callx(0x40ef40u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x40c7beu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // DYN_ConvexHull_FilteredSupportVertex_0040EF40
    ecx = e.r32(ebp);
    edi = eax;
    { u32 A = e.r32(ecx + edi * 4), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40cb80;
    eax = esi;
    ecx = esp + 0x1cu;
    { e.retslot(esp - 4, 0x40c7d8u); CallRet r = e.callx(0xc517d0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x40c7d8u, 0); eax = r.eax; edx = r.edx; }   // DYN_ConvexHull_OrthogonalVector_00C517D0
    s0 = ld(e.rf(esi + 0x8u));
    e.swf(esp + 0xcu, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x4u));
    e.sw32(esp + 0x14u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s0));
    ebp = (u32)(ebp | 0xffffffffu);
    s0 = ld(e.srf(esp + 0xcu));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xsub<PC>(s5, s4);
    e.swf(esp + 0x38u, st32(s4));
    s4 = ld(e.rf(esi));
    e.swf(esp + 0xcu, st32(s4));
    s4 = ld(e.srf(esp + 0xcu));
    s5 = s4;
    s1 = xmul<PC>(s1, s5);
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = s5;
    s0 = xmul<PC>(s0, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s0 = xsub<PC>(s5, s0);
    { double T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s4));
    s1 = xmul<PC>(s1, s3);
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
L_40c844:;
    s0 = xmul<PC>(s0, e.r64f(0xd7a2a0u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    edx = e.sr32(esp + 0xd4u);
    s1 = s0;
    eax = e.sr32(esp + 0xd0u);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x38u)));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0xd0u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x4cu, st32(s1));
    ebx = esp + 0xbcu;
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x68u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x88u, st32(s0));
    s0 = ld(e.srf(esp + 0x80u));
    s1 = e.r64f(0xd7a380u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x70u, st32(s1));
    s1 = ld(e.srf(esp + 0x84u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x74u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x88u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0xbcu, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0xc0u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0xc4u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x40c95cu); CallRet r = e.callx(0x40ef40u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x40c95cu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // DYN_ConvexHull_FilteredSupportVertex_0040EF40
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = eax;
    e.sw32(esp + 0x74u, ecx);
    if (!zf) goto L_40c96e;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40cb52;
L_40c96e:;
    { u32 A = ebp, B = (u32)(0xffffffffu); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40cb15;
    { u32 A = ebp, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40cb15;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = e.r64f(0xd7a378u);
    s1 = xsub<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s1));
    s1 = s0;
    e.sw64f(esp + 0xc0u, s1);
    s2 = ld(e.srf(esp + 0x10u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_40cb1b;
    s0 = s1;
L_40c9a8:;
    s0 = xmul<PC>(s0, e.r64f(0xd7a2a0u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    ecx = e.sr32(esp + 0xd4u);
    s1 = s0;
    edx = e.sr32(esp + 0xd0u);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x38u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.sr32(esp + 0xd4u);
    e.swf(esp + 0x8cu, st32(s1));
    ebx = esp + 0xb0u;
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x90u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x94u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x58u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x5cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x8cu)));
    e.swf(esp + 0xa4u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x90u)));
    e.swf(esp + 0xa8u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x94u)));
    e.swf(esp + 0xacu, st32(s0));
    s0 = ld(e.srf(esp + 0xa4u));
    s1 = e.r64f(0xd7a380u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x98u, st32(s1));
    s1 = ld(e.srf(esp + 0xa8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x9cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xacu)));
    e.swf(esp + 0xa0u, st32(s0));
    s0 = ld(e.rf(esi));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x98u)));
    e.swf(esp + 0xb0u, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x9cu)));
    e.swf(esp + 0xb4u, st32(s0));
    s0 = ld(e.srf(esp + 0xa0u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0xb8u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x40cae0u); CallRet r = e.callx(0x40ef40u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x40cae0u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // DYN_ConvexHull_FilteredSupportVertex_0040EF40
    { u32 A = ebp, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_40caec;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_40cb70;
L_40caec:;
    s0 = ld(e.srf(esp + 0x10u));
    ebp = eax;
    s0 = xadd<PC>(s0, e.r64f(0xd7a370u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = e.sr64f(esp + 0xc0u);
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) { e.tick(); goto L_40c9a8; }
    ecx = e.sr32(esp + 0x74u);
L_40cb15:;
    s0 = ld(e.srf(esp + 0x14u));
    goto L_40cb1d;
L_40cb1b:;
L_40cb1d:;
    s0 = xadd<PC>(s0, e.r64f(0xd7a368u));
    ebp = ecx;
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.rf(0xd7a360u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) { e.tick(); goto L_40c844; }
    eax = e.sr32(esp + 0xd4u);
    ecx = e.r32(eax);
    e.w32(ecx + edi * 4, 0x0u);
    e.tick(); goto L_40c7a0;
L_40cb52:;
    edx = e.sr32(esp + 0xd4u);
    eax = e.r32(edx);
    e.w32(eax + edi * 4, 0x3u);
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xbcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_40cb70:;
    ecx = e.sr32(esp + 0xd4u);
    edx = e.r32(ecx);
    e.w32(edx + edi * 4, 0x3u);
L_40cb80:;
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xbcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x834cc0 BSP_UnitInstance_UpdateSternWave: 149 lenh exe, ret 0x4
template <int PC, class E> CallRet l_834cc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x38u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = e.r32(esi + 0x9ecu);
    ebp = e.r32(esi + 0x538u);
    eax = ebx;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe186ecu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_834e87;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_834e87;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_834cfc;
    { e.retslot(esp - 4, 0x834cfcu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x834cfcu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_834cfc:;
    edi = esi + 0xccu;
    eax = edi;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = ebp + 0x638u;
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x834d16u); CallRet r = e.call(0x439820u, ecx, A, 2, RET_EAX, edx); e.popchk(0x834d16u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformProjectPoint
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_834d26;
    ecx = esi;
    { e.retslot(esp - 4, 0x834d26u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x834d26u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_834d26:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = ebp + 0x644u;
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x834d38u); CallRet r = e.call(0x439820u, ecx, A, 2, RET_EAX, edx); e.popchk(0x834d38u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformProjectPoint
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1cu)));
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x19f0u);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp + 0x18u, s0);
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x834d67u); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x834d67u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    s1 = ld(e.srf(esp + 0x1cu));
    edi = e.sr32(esp); esp += 4;
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = e.sr64f(esp + 0xcu);
    s0 = xdiv<PC>(s0, s2);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0x2cu));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x20u, st32(s3));
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s2));
    s2 = ld(e.srf(esp + 0x34u));
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = s3;
    s2 = xsub<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x20u));
    s4 = ld(e.srf(esp + 0xcu));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.srf(esp + 0x24u));
    s4 = xmul<PC>(s4, s3);
    e.swf(esp + 0x18u, st32(s4));
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    s2 = xadd<PC>(s2, s1);
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = ld(e.srf(esp + 0x3cu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_834e00;
    { double T = s2; s2 = s0; s0 = T; }
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_834e0e;
    { double T = s2; s2 = s0; s0 = T; }
L_834e00:;
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_834e21;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_834e25;
    goto L_834e14;
L_834e0e:;
L_834e14:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x9fcu, x0.u[0]);
    goto L_834e4b;
L_834e21:;
    s0 = s1;
L_834e25:;
    s0 = ld(e.rf(esi + 0x9fcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.wf(esi + 0x9fcu, st32(s0));
    s1 = e.r64f(0xce3d40u);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_834e80;
L_834e4b:;
    ecx = ebx;
    { e.retslot(esp - 4, 0x834e52u); CallRet r = e.call(0x866b70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x834e52u, 0); eax = r.eax; edx = r.edx; }   // BSP_EffectHandle_RequestStop
    edx = e.r32(esi);
    eax = e.r32(edx + 0x38u);
    ecx = esi;
    { e.retslot(esp - 4, 0x834e5bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x834e5bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.wf(ebx + 0x54u, st32(s0));
    s0 = ld(e.rf(ebp + 0x500u));
    ecx = esp + 0x38u;
    s1 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xdiv<PC>(s1, s0);
    ecx = ebx;
    e.wf(ebx + 0x50u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x834e77u); CallRet r = e.call(0x4842c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x834e77u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PointEffect_SetWorldPoint
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_834e80:;
    ecx = ebx;
    { e.retslot(esp - 4, 0x834e87u); CallRet r = e.call(0x867b10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x834e87u, 0); eax = r.eax; edx = r.edx; }   // BSP_PointEffect_StopChildren
L_834e87:;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x38u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x74e210 BSP_PlaneControlMode_IsFreeFlight: 4 lenh exe, ret 0x0
template <int PC, class E> CallRet l_74e210(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 A = e.r32(ecx + 0x1d4u), B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x70ac00 BSP_FlagModel_Render: 54 lenh exe, ret 0x10
template <int PC, class E> CallRet l_70ac00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    eax = e.r32(ebx + 0x30u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_70ac31;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ebx + 0x34u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax + 0x48u);
    e.w32(ebx + 0x48u, edi);
    if (zf) goto L_70ac2f;
L_70ac20:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70ac28u); CallRet r = e.call(0x7099c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x70ac28u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeNode_SetHierarchyMask
    esi = e.r32(esi + 0x3cu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_70ac20; }
L_70ac2f:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
L_70ac31:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_70ac9f;
    s0 = ld(e.srf(esp + 0xcu));
    s1 = e.r64f(0xce65d0u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_70aca3;
    x0 = X{{e.r32(0xce7804u), 0u, 0u, 0u}};
L_70ac5a:;
    e.sw32(esp + 0xcu, x0.u[0]);
L_70ac60:;
    s1 = ld(e.srf(esp + 0xcu));
    eax = e.sr32(esp + 0x14u);
    s1 = xsub<PC>(e.r64f(0xd7a280u), s1);
    ecx = e.sr32(esp + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0x8u);
    s1 = xdiv<PC>(s1, e.r64f(0xd7a3a0u));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x70ac9fu); CallRet r = e.call(0xb748e0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x70ac9fu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_NativeGeneratedModel_Render
L_70ac9f:;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_70aca3:;
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_70ac5a; }
    e.sw32(esp + 0xcu, x1.u[0]);
    e.tick(); goto L_70ac60;
}

// 0x810630 BSP_UnitWake_SampleAtDistance: 198 lenh exe, ret 0x10
template <int PC, class E> CallRet l_810630(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x1 = X{{0u, 0u, 0u, 0u}};
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x3cu);
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_81071b;
    eax = e.r32(ecx + 0x3c8u);
    eax = eax + eax * 2;
    s0 = ld(e.rf(ecx + eax * 8 + 0x14u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_810672;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x4cu, st32(s0));
    goto L_810674;
L_810672:;
L_810674:;
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp, st32(s0));
    x0 = X{{e.sr32(esp), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x40u));
    eax = e.sr32(esp + 0x48u);
    s2 = s1;
    e.w32(eax, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x0.u[0]);
    eax = e.r32(ecx + 0x3c8u);
    e.swf(esp + 0xcu, st32(s1));
    s1 = e.r64f(0xd7a258u);
    edx = eax + eax * 2;
    s1 = xmul<PC>(s1, s0);
    eax = ecx + edx * 8 + 0x8u;
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    eax = e.sr32(esp + 0x44u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.wf(eax + 0x8u, st32(s0));
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_81071b:;
    edx = e.r32(ecx + 0x3c8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = edx + edx * 2;
    e.sw32(esp + 0x44u, x0.u[0]);
    x0 = X{{e.r32(ecx + eax * 8 + 0x14u), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, x0.u[0]);
    esi = 0u;
    ebx = ebx;
L_810740:;
    eax = edx + edx * 2;
    s0 = ld(e.rf(ecx + eax * 8 + 0x18u));
    x0 = X{{e.r32(ecx + eax * 8 + 0x14u), 0u, 0u, 0u}};
    eax = ecx + eax * 8;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0xcu, x0.u[0]);
    s1 = ld(e.srf(esp + 0x48u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_810786;
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; edx = R; (void)R; }
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x48u, st32(s0));
    if (!sf) goto L_810776;
    edx = 0x27u;
L_810776:;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(0x28u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x8u, x0.u[0]);
    if ((sf!=of)) { e.tick(); goto L_810740; }
    goto L_810793;
L_810786:;
    s0 = s1;
    eax = edx + edx * 2 + 0x3u;
    s0 = xdiv<PC>(s0, ld(e.rf(ecx + eax * 8)));
    e.swf(esp + 0x48u, st32(s0));
L_810793:;
    { u32 A = esi, B = (u32)(0x28u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8107a6;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x48u, x0.u[0]);
L_8107a6:;
    { u32 A = edx, B = (u32)(0x27u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8107af;
    eax = 0u;
    goto L_8107b2;
L_8107af:;
    eax = edx + 0x1u;
L_8107b2:;
    s0 = ld(e.srf(esp + 0x48u));
    eax = eax + eax * 2;
    s1 = s0;
    esi = ecx + eax * 8;
    s2 = 1.0;
    edx = edx + edx * 2;
    s1 = xsub<PC>(s2, s1);
    edi = ecx + edx * 8;
    eax = e.sr32(esp + 0x4cu);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp + 0x1cu, s1);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0x34u, st32(s2));
    s2 = ld(e.rf(esi + 0xcu));
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x38u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.rf(edi + 0x8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(edi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x10u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.wf(eax + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x810859u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x810859u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x8u, st32(s0));
    esp = (u32)(esp - 0x8u);
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x1cu));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x810880u); CallRet r = e.call(0x438aa0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x810880u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_AddWrappedAngle
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_8108a0;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x4cu, st32(s0));
    goto L_8108a2;
L_8108a0:;
L_8108a2:;
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x8u, st32(s0));
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0xcu, st32(s0));
    eax = e.sr32(esp + 0x50u);
    e.w32(eax, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(eax + 0x8u, x0.u[0]);
    s0 = ld(e.rf(edi + 0x1cu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x48u)));
    eax = e.sr32(esp + 0x54u);
    s1 = ld(e.rf(esi + 0x1cu));
    edi = e.sr32(esp); esp += 4;
    s1 = xmul<PC>(s1, e.sr64f(esp + 0x10u));
    esi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, s1);
    e.wf(eax, st32(s0));
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x63e950 BSP_HudBefogoMarker_Construct: 58 lenh exe, ret 0x4
template <int PC, class E> CallRet l_63e950(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7a108u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xcu;
    e.w32(esi, 0xcf577cu);
    e.sw32(esp + 0xcu, 0x0u);
    e.sw32(esp + 0x10u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x63e98eu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x63e98eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_63e9ac;
    ecx = e.sr32(esp + 0x4u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf5924u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x63e9a9u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x63e9a9u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_63e9ac:;
    ecx = e.sr32(esp + 0x1cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x63e9c6u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x63e9c6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x63e9cdu); CallRet r = e.call(0xaab4c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x63e9cdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_GuiWidget_CloneSubtree
    ecx = e.sr32(esp + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x4u, eax);
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_63e9f7;
    eax = e.sr32(esp + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x63e9f0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x63e9f0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x63e9f7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x63e9f7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_63e9f7:;
    ecx = e.r32(esi + 0x4u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x63ea03u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x63ea03u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.sr32(esp + 0xcu);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x73ff50 BSP_DecalBatch_EnsureVertexCapacity: 123 lenh exe, ret 0x8
template <int PC, class E> CallRet l_73ff50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x10u);
    ecx = e.r32(edi + 0x1cu);
    ebx = 0u;
    { u32 A = e.r32(ecx + 0x4cu), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_740031;
    eax = e.r32(edi + 0x8u);
    edx = e.sr32(esp + 0x14u);
    edx = (u32)(edx + eax);
    { u32 A = e.r32(edi + 0xcu), B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (!cf) goto L_74002b;
    eax = e.r32(edi + 0x18u);
    eax = e.r32(eax + 0x14u);
    eax = e.r32(eax + 0x8u);
    ebx = e.r32(ecx + 0x3cu);
    ecx = e.r32(0xf8d394u);
    esi = e.r32(ecx);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(esi + 0x5cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73ff99u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x73ff99u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    esi = eax;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73ffaau); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x73ffaau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebp = eax;
    eax = e.r32(ebx);
    edx = e.r32(eax + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73ffbbu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x73ffbbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    e.sw32(esp + 0x18u, eax);
    eax = e.r32(ebx);
    edx = e.r32(eax + 0x24u);
    ecx = ebx;
    { e.retslot(esp - 4, 0x73ffc8u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73ffc8u, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.r32(eax + 0xccu);
    eax = eax * e.r32(edi + 0x8u);
    ecx = e.sr32(esp + 0x18u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73ffdeu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73ffdeu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    edx = e.r32(ebx);
    eax = e.r32(edx + 0x14u);
    esp = (u32)(esp + 0xcu);
    ecx = ebx;
    { e.retslot(esp - 4, 0x73ffeau); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73ffeau, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0x73fff3u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73fff3u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(edi + 0x1cu);
    { e.retslot(esp - 4, 0x73fffbu); CallRet r = e.call(0xb86550u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73fffbu, 0); eax = r.eax; edx = r.edx; }   // BSP_DrawSection_ClearVertexStreams
    ecx = e.r32(edi + 0x1cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x740004u); CallRet r = e.call(0xb85b80u, ecx, A, 1, RET_EAX, edx); e.popchk(0x740004u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_AppendVertexStream
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    ecx = esi;
    { e.retslot(esp - 4, 0x74000du); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74000du, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = esi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(edi + 0xcu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74001au); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x74001au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp); esp += 4;
    if (!zf) goto L_740027;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x740027u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x740027u, 0); eax = r.eax; edx = r.edx; }   // 
L_740027:;
    eax = e.sr32(esp + 0x10u);
L_74002b:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_740031:;
    edx = e.r32(edi + 0x18u);
    eax = e.r32(edx + 0x14u);
    eax = e.r32(eax + 0x8u);
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x5cu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi + 0x8u);
    eax = (u32)(eax + e.sr32(esp + 0x18u));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x740052u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x740052u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.r32(edi + 0x1cu);
    esi = eax;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x74005du); CallRet r = e.call(0xb85b80u, ecx, A, 1, RET_EAX, edx); e.popchk(0x74005du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DrawSection_AppendVertexStream
    eax = e.r32(esi);
    edx = e.r32(eax + 0x20u);
    ecx = esi;
    { e.retslot(esp - 4, 0x740066u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x740066u, 0); eax = r.eax; edx = r.edx; }   // 
    e.w32(edi + 0xcu, eax);
    eax = esi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x740073u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x740073u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_74007f;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x74007fu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x74007fu, 0); eax = r.eax; edx = r.edx; }   // 
L_74007f:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = ebx;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x65fbf0 BSP_HudSupportManagerScreen_UpdateSlotHighlights: 431 lenh exe, ret 0x4
template <int PC, class E> CallRet l_65fbf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc7b41eu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x84u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi + 0x164u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x44u, edi);
    if (zf) goto L_66016d;
    eax = e.r32(edi + 0x160u);
    eax = e.r32(eax);
    ecx = edi + 0x15cu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x30u, ecx);
    ebp = eax;
    goto L_65fc40;
L_65fc40:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    esi = e.r32(edi + 0x160u);
    ebx = edi + 0x15cu;
    if (zf) goto L_65fc54;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_65fc5d;
L_65fc54:;
    { e.retslot(esp - 4, 0x65fc59u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fc59u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x30u);
L_65fc5d:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_66009f;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(ebx + 0x4u);
    esi = e.r32(eax);
    if (zf) goto L_65fc72;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_65fc7b;
L_65fc72:;
    { e.retslot(esp - 4, 0x65fc77u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fc77u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x30u);
L_65fc7b:;
    { u32 A = ebp, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_65fd48;
    ebx = 0u;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ecx;
    e.sw32(esp + 0x58u, ebp);
    if (!zf) goto L_65fc94;
    { e.retslot(esp - 4, 0x65fc94u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fc94u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65fc94:;
    esi = e.r32(ebp + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_65fca1;
    { e.retslot(esp - 4, 0x65fca1u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fca1u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65fca1:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x40u, ebx);
    e.sw32(esp + 0x44u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65fcb6u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65fcb6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x3cu);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_65fcd4;
    ecx = e.sr32(esp + 0x38u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf4dc0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fcd1u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fcd1u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_65fcd4:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, ebx);
    if (!zf) goto L_65fce5;
    { e.retslot(esp - 4, 0x65fce5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fce5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65fce5:;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65fcf4u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65fcf4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    edx = e.r32(eax);
    edx = e.r32(edx + 0x54u);
    ecx = esp + 0x64u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x65fd02u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x65fd02u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(eax + 0xcu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_65fd14;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_65fd16;
L_65fd14:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_65fd16:;
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0xffffffffu);
    if (zf) goto L_65fd40;
    eax = e.sr32(esp + 0x38u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fd39u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fd39u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fd40u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fd40u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_65fd40:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_660097;
L_65fd48:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x48u;
    e.sw32(esp + 0x48u, eax);
    e.sw32(esp + 0x4cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65fd5fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65fd5fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_65fd7d;
    ecx = e.sr32(esp + 0x40u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf4dc0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fd7au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fd7au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_65fd7d:;
    esi = e.sr32(esp + 0x30u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0x1u);
    if (!zf) goto L_65fd95;
    { e.retslot(esp - 4, 0x65fd95u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fd95u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65fd95:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_65fd9f;
    { e.retslot(esp - 4, 0x65fd9fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fd9fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65fd9f:;
    ecx = e.r32(ebp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65fdaeu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65fdaeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    edx = e.r32(eax);
    edx = e.r32(edx + 0x54u);
    ecx = esp + 0x74u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x65fdbcu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x65fdbcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_65fdd2;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_65fdd4;
L_65fdd2:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_65fdd4:;
    ecx = e.sr32(esp + 0x44u);
    edi = 0u;
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0xffffffffu);
    if (zf) goto L_65fe00;
    eax = e.sr32(esp + 0x40u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fdf9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fdf9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fe00u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fe00u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_65fe00:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_66007d;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x34u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65fe1du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65fe1du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_65fe3b;
    ecx = e.sr32(esp + 0x28u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf4dc0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fe38u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fe38u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_65fe3b:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0x2u);
    if (!zf) goto L_65fe50;
    { e.retslot(esp - 4, 0x65fe50u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65fe50u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65fe50:;
    ecx = e.r32(ebp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x2cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65fe5fu); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65fe5fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    edx = e.r32(eax);
    edx = e.r32(edx + 0x54u);
    ecx = esp + 0x84u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x65fe70u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x65fe70u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0x2cu);
    ebx = (u32)(ebx | 0xffffffffu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x9cu, ebx);
    if (zf) goto L_65fea4;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fe9du); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fe9du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65fea4u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65fea4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_65fea4:;
    s0 = ld(e.srf(esp + 0xa4u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a328u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = 1.0;
    s1 = ld(e.srf(esp + 0x54u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_65fed3;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x54u, x0.u[0]);
L_65fed3:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw32(esp + 0x20u, edi);
    e.sw32(esp + 0x24u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65fee8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65fee8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_65ff06;
    ecx = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf4dc0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65ff03u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65ff03u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_65ff06:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0x3u);
    if (!zf) goto L_65ff1b;
    { e.retslot(esp - 4, 0x65ff1bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65ff1bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65ff1b:;
    ecx = e.r32(ebp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65ff2au); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65ff2au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    s0 = ld(e.srf(esp + 0x54u));
    edx = e.r32(eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    eax = e.r32(edx + 0x4cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x65ff3bu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x65ff3bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x1cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, ebx);
    if (zf) goto L_65ff61;
    ecx = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65ff5au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65ff5au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65ff61u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65ff61u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_65ff61:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xdu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x28u;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65ff76u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65ff76u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_65ff94;
    ecx = e.sr32(esp + 0x20u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf698cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65ff91u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65ff91u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_65ff94:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0x4u);
    if (!zf) goto L_65ffa9;
    { e.retslot(esp - 4, 0x65ffa9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x65ffa9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_65ffa9:;
    ecx = e.r32(ebp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x65ffb8u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x65ffb8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    s0 = ld(e.srf(esp + 0x54u));
    edx = e.r32(eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    eax = e.r32(edx + 0x4cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x65ffc9u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x65ffc9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, ebx);
    if (zf) goto L_65ffef;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65ffe8u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65ffe8u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x65ffefu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x65ffefu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_65ffef:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    e.sw32(esp + 0x50u, edi);
    e.sw32(esp + 0x54u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x660004u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x660004u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x4cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_660022;
    ecx = e.sr32(esp + 0x48u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf6980u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x66001fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x66001fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_660022:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0x5u);
    if (!zf) goto L_660037;
    { e.retslot(esp - 4, 0x660037u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x660037u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_660037:;
    ecx = e.r32(ebp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x660046u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x660046u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    s0 = ld(e.srf(esp + 0x54u));
    edx = e.r32(eax);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.swf(esp, st32(s0));
    eax = e.r32(edx + 0x4cu);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x660057u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x660057u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.sr32(esp + 0x4cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, ebx);
    if (zf) goto L_66007d;
    ecx = e.sr32(esp + 0x48u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x660076u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x660076u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x66007du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x66007du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_66007d:;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_660087;
    { e.retslot(esp - 4, 0x660087u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x660087u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_660087:;
    ebp = e.r32(ebp);
    edi = e.sr32(esp + 0x50u);
    ecx = e.sr32(esp + 0x30u);
    e.tick(); goto L_65fc40;
L_660097:;
    edi = e.sr32(esp + 0x50u);
    ecx = e.sr32(esp + 0x30u);
L_66009f:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6600ac;
    { e.retslot(esp - 4, 0x6600a8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6600a8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x30u);
L_6600ac:;
    ebp = e.r32(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6600b9;
    { e.retslot(esp - 4, 0x6600b9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6600b9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6600b9:;
    eax = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6600d0u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6600d0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6600ee;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcf4dc0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6600ebu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6600ebu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_6600ee:;
    edx = e.sr32(esp + 0x30u);
    { u32 A = ebp, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0x6u);
    if (!zf) goto L_660107;
    { e.retslot(esp - 4, 0x660107u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x660107u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_660107:;
    ecx = e.r32(ebp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x660116u); CallRet r = e.call(0xaa7e00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x660116u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiWidget_FindChildByName
    edx = e.r32(eax);
    edx = e.r32(edx + 0x54u);
    ecx = esp + 0x54u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x660124u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x660124u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a24cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_66013a;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x1u);
    goto L_66013c;
L_66013a:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0u);
L_66013c:;
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x9cu, 0xffffffffu);
    if (zf) goto L_660166;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x66015fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x66015fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x660166u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x660166u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_660166:;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_660174;
L_66016d:;
    e.w8(edi + 0x2b0u, 0x0u);
L_660174:;
    ecx = e.sr32(esp + 0x88u);
    edi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x90u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x477710 BSP_CloudEntity_ApplySceneProperties: 1266 lenh exe, ret 0x0
template <int PC, class E> CallRet l_477710(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc625eeu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xd4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { e.retslot(esp - 4, 0x47773cu); CallRet r = e.call(0x48dbd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x47773cu, 0); eax = r.eax; edx = r.edx; }   // BSP_ClassEntity37_SEntityInitBase
    edx = e.r32(edi + 0x188u);
    eax = e.r32(edx + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_477755;
    { u32 A = e.r32(edi + 0x1a4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_478a2c;
L_477755:;
    eax = e.r32(edi + 0xc0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_478a20;
    ecx = e.r32(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_478a20;
    { u8 A = e.r8(edi + 0x1a8u), B = (u8)((u8)ecx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_478a20;
    ecx = e.r32(edx + 0x34u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_477c3c;
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce60f0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477793u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477793u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4777a2u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4777a2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4777af;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4777b4;
L_4777af:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4777b4:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4777c6u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4777c6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4777d3;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4777d8;
L_4777d3:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4777d8:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4777eau); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4777eau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4777f7;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4777fc;
L_4777f7:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4777fc:;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(edi + 0x1a4u);
    e.w32(eax + 0xcu, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x47783bu); CallRet r = e.call(0xbbe540u, ecx, A, 4, RET_EAX, edx); e.popchk(0x47783bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_CloudInstance_SetInsideColor
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce60dcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47784eu); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x47784eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47785du); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x47785du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_47786a;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_47786f;
L_47786a:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_47786f:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477881u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477881u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_47788e;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477893;
L_47788e:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477893:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4778a5u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4778a5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4778b2;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4778b7;
L_4778b2:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4778b7:;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(edi + 0x1a4u);
    e.w32(eax + 0xcu, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x4778f6u); CallRet r = e.call(0xbbe4b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x4778f6u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_CloudInstance_SetAmbientColor
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce60d4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477909u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477909u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477918u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477918u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477925;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_47792a;
L_477925:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_47792a:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47793cu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x47793cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477949;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_47794e;
L_477949:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_47794e:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477960u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477960u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_47796d;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477972;
L_47796d:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477972:;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(edi + 0x1a4u);
    e.w32(eax + 0xcu, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x4779b1u); CallRet r = e.call(0xbbe4e0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x4779b1u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_CloudInstance_SetDiffuseColor
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce60c8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4779c4u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4779c4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4779d3u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4779d3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4779e0;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4779e5;
L_4779e0:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4779e5:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4779f7u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4779f7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477a04;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477a09;
L_477a04:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477a09:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x24u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477a1bu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477a1bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477a28;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477a2d;
L_477a28:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477a2d:;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x38u, x0.u[0]);
    edx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(edi + 0x1a4u);
    e.w32(eax + 0xcu, edx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x477a6cu); CallRet r = e.call(0xbbe510u, ecx, A, 4, RET_EAX, edx); e.popchk(0x477a6cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_CloudInstance_SetSpecularColor
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce60c0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477a7fu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477a7fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477a8c;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477a91;
L_477a8c:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477a91:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x1a4u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477aaau); CallRet r = e.call(0xbbe570u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477aaau, 1); edx = r.edx; esp += 4; }   // BSP_CloudInstance_SetDensity
    ecx = e.r32(edi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xce60b4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477abdu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477abdu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477aca;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477acf;
L_477aca:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477acf:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x1a4u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477ae8u); CallRet r = e.call(0xbbe590u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477ae8u, 1); edx = r.edx; esp += 4; }   // BSP_CloudInstance_SetBlurRadius
    edx = e.r32(edi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce60acu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477afbu); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477afbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477b3d;
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce60acu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477b12u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477b12u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477b1f;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477b24;
L_477b1f:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477b24:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x1a4u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477b3du); CallRet r = e.call(0xbbe470u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477b3du, 1); edx = r.edx; esp += 4; }   // BSP_CloudInstance_SetScale
L_477b3d:;
    ecx = e.r32(edi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xce4e8cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477b50u); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477b50u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477b92;
    edx = e.r32(edi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce4e8cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477b67u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477b67u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477b74;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477b79;
L_477b74:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477b79:;
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x1a4u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477b92u); CallRet r = e.call(0xbbe490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477b92u, 1); edx = r.edx; esp += 4; }   // BSP_CloudInstance_SetAlpha
L_477b92:;
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce609cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477ba5u); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477ba5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477be9;
    ecx = e.r32(edi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xce609cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477bbcu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477bbcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477bdc;
    edx = e.r32(edi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce609cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477bd5u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477bd5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    eax = (u32)e.r8(eax + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    goto L_477bde;
L_477bdc:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
L_477bde:;
    ecx = e.r32(edi + 0x1a4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477be9u); CallRet r = e.call(0xbbe5c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477be9u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_CloudInstance_SetAffectedByWind
L_477be9:;
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x19e8u);
    { e.retslot(esp - 4, 0x477bfau); CallRet r = e.call(0xbbddf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x477bfau, 0); edx = r.edx; eax = r.eax; }   // BSP_Atmosphere_GetCloudManager
    edx = (u32)e.r8(eax + 0x98u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edi + 0x1a4u);
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x477c18u); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x477c18u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    eax = e.r32(edi + 0x1a4u);
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x19e8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477c30u); CallRet r = e.call(0xbbddf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477c30u, 0); edx = r.edx; eax = r.eax; }   // BSP_Atmosphere_GetCloudManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477c37u); CallRet r = e.call(0xbbd470u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477c37u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CloudManager_RegisterNode
    goto L_478a20;
L_477c3c:;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_47889a;
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce6090u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477c52u); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477c52u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    if (zf) goto L_477d0a;
    edx = e.r32(edi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce6090u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477c75u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477c75u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477c84u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477c84u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477c91;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477c96;
L_477c91:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477c96:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0xe186c4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477caau); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477caau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477cb7;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477cbc;
L_477cb7:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477cbc:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0xe186c8u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477cd0u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477cd0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477cdd;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477ce2;
L_477cdd:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477ce2:;
    { u32 V = 0xce608cu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0xe186ccu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477cf6u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477cf6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477d03;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477d22;
L_477d03:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_477d22;
L_477d0a:;
    e.w32(0xe186c4u, x0.u[0]);
    e.w32(0xe186c8u, x0.u[0]);
    e.w32(0xe186ccu, x0.u[0]);
L_477d22:;
    e.w32(0xe186d0u, x0.u[0]);
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce6084u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477d3du); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477d3du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477dc7;
    ecx = e.r32(edi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xce6084u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477d58u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477d58u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477d67u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477d67u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477d74;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477d79;
L_477d74:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477d79:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0xe186acu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477d8du); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477d8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477d9a;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477d9f;
L_477d9a:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477d9f:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0xe186b0u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477db3u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477db3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477dc0;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477ddf;
L_477dc0:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_477ddf;
L_477dc7:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xe186acu, x0.u[0]);
    e.w32(0xe186b0u, x0.u[0]);
L_477ddf:;
    e.w32(0xe186b4u, x0.u[0]);
    edx = e.r32(edi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce607cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477dfau); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477dfau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477e84;
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce607cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477e15u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477e15u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477e24u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477e24u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477e31;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477e36;
L_477e31:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477e36:;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0xe186b8u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477e4au); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477e4au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477e57;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477e5c;
L_477e57:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_477e5c:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(0xe186bcu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477e70u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477e70u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477e7d;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477e9c;
L_477e7d:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_477e9c;
L_477e84:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(0xe186b8u, x0.u[0]);
    e.w32(0xe186bcu, x0.u[0]);
L_477e9c:;
    e.w32(0xe186c0u, x0.u[0]);
    ecx = e.r32(edi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xce6074u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477eb7u); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477eb7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477ee2;
    edx = e.r32(edi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce6074u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477eceu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477eceu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477edb;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477eea;
L_477edb:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_477eea;
L_477ee2:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_477eea:;
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce6068u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477f03u); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477f03u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477f2e;
    ecx = e.r32(edi + 0xc0u);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xce6068u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477f1au); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477f1au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477f27;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477f36;
L_477f27:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_477f36;
L_477f2e:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_477f36:;
    edx = e.r32(edi + 0xc0u);
    ecx = e.r32(edx + 0x8u);
    { u32 V = 0xce605cu; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x3cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477f4fu); CallRet r = e.call(0x4772c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477f4fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_A
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_477f7a;
    eax = e.r32(edi + 0xc0u);
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce605cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477f66u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477f66u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_477f73;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_477f82;
L_477f73:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    goto L_477f82;
L_477f7a:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
L_477f82:;
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    ecx = e.r32(eax + 0xcu);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x44u);
    eax = esp + 0x9cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x38u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477fa6u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x477fa6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.srf(esp + 0xa8u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x10u)));
    x0 = X{{e.sr32(esp + 0xa8u), 0u, 0u, 0u}};
    eax = e.r32(edi + 0x178u);
    ecx = esp + 0x9cu;
    e.swf(esp + 0xa8u, st32(s0));
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw32(esp + 0x6cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477fe5u); CallRet r = e.call(0xb74390u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477fe5u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_SetLocalBounds
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x477ffdu); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x477ffdu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { e.retslot(esp - 4, 0x478004u); CallRet r = e.call(0xb72b50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x478004u, 0); edx = r.edx; }   // BSP_RenderableBounds_Reset_Provisional
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.w32(0xe186d4u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    e.w32(0xe186d8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.w32(edi + 0x18cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(edi + 0x190u, x0.u[0]);
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x478054u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x478054u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { e.retslot(esp - 4, 0x47805bu); CallRet r = e.call(0xb72b40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x47805bu, 0); edx = r.edx; eax = r.eax; }   // BSP_MeshObject_GetCount58
    ebx = 0u;
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    e.sw32(esp + 0x18u, eax);
    if ((cf||zf)) goto L_47827f;
L_478070:;
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x478089u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x478089u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x478090u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x478090u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    esi = e.r32(eax + 0x20u);
    { u32 V = 0xce6050u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x78u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4780a1u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x4780a1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xe186c4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x7cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xf8u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4780bfu); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4780bfu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    eax = e.sr32(esp + 0x78u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xecu, ebp);
    if (zf) goto L_4780e5;
    ecx = e.sr32(esp + 0x74u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4780deu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4780deu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4780e5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4780e5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4780e5:;
    { u32 V = 0xce6044u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4780f6u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x4780f6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xe186acu; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xf4u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x478115u); CallRet r = e.call(0xb18ae0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x478115u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat3Parameter
    eax = e.sr32(esp + 0x88u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xecu, ebp);
    if (zf) goto L_478141;
    ecx = e.sr32(esp + 0x84u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x47813au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x47813au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x478141u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x478141u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_478141:;
    { u32 V = 0xce6038u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47814fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x47814fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xe186b8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xf4u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x47816bu); CallRet r = e.call(0xb18ae0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x47816bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat3Parameter
    eax = e.sr32(esp + 0x70u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xecu, ebp);
    if (zf) goto L_478191;
    ecx = e.sr32(esp + 0x6cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x47818au); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x47818au, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x478191u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x478191u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_478191:;
    { u32 V = 0xce602cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4781a2u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x4781a2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0xe186d4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x80u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xf4u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4781c1u); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4781c1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x80u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xecu, ebp);
    if (zf) goto L_4781ea;
    ecx = e.sr32(esp + 0x7cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4781e3u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4781e3u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4781eau); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4781eau, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4781ea:;
    { u32 V = 0xce6020u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x90u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4781fbu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x4781fbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = edi + 0x18cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x90u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xf4u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x47821cu); CallRet r = e.call(0xb18b00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x47821cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_RegisterFloat2Parameter
    eax = e.sr32(esp + 0x90u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0xecu, ebp);
    if (zf) goto L_478248;
    ecx = e.sr32(esp + 0x8cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x478241u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x478241u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x478248u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x478248u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_478248:;
    ecx = e.r32(0xf8d39cu);
    { e.retslot(esp - 4, 0x478253u); CallRet r = e.call(0xb0d140u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x478253u, 0); edx = r.edx; eax = r.eax; }   // BSP_NativeShadowTextureOwner_GetMapTexture
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x47825du); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x47825du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ecx = e.r32(0xf8d39cu);
    { e.retslot(esp - 4, 0x478268u); CallRet r = e.call(0xb0d130u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x478268u, 0); edx = r.edx; eax = r.eax; }   // BSP_ShadowTextureOwner_GetTexture
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x478272u); CallRet r = e.call(0xb189f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x478272u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Material_SetTextureSlot
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x18u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_478070; }
L_47827f:;
    eax = 0u;
    e.sw32(esp + 0x3cu, eax);
    e.sw32(esp + 0x40u, eax);
    e.sw32(esp + 0x44u, eax);
    { u32 A = e.sr32(esp + 0x18u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0xecu, 0x5u);
    e.sw32(esp + 0x48u, eax);
    if ((cf||zf)) goto L_4786b2;
    goto L_4782b0;
L_4782b0:;
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4782c8u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4782c8u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = e.sr32(esp + 0x48u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4782d4u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4782d4u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    esi = e.r32(eax + 0x3cu);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x20u);
    ecx = esi;
    { e.retslot(esp - 4, 0x4782e0u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4782e0u, 0); eax = r.eax; edx = r.edx; }   // 
    edx = e.r32(esi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ebx = eax;
    eax = e.r32(edx + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x5cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4782f4u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0x4782f4u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ebp = e.sr32(esp + 0x3cu);
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    ebx = e.sr32(esp + 0x40u);
    e.sw32(esp + 0x10u, 0x0u);
    if ((cf||zf)) goto L_47853e;
L_478310:;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xd0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x478324u); CallRet r = e.call(0x476180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x478324u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LogicalVertexStream_ReadColour
    ecx = (u32)e.r8(eax + 0x2u);
    e.sw32(esp + 0x2cu, ecx);
    edx = (u32)e.r8(eax + 0x1u);
    s0 = (double)(i32)e.sr32(esp + 0x2cu);
    s1 = e.r64f(0xce4b48u);
    e.sw32(esp + 0x2cu, edx);
    ecx = (u32)e.r8(eax);
    s0 = xdiv<PC>(s0, s1);
    edx = (u32)e.r8(eax + 0x3u);
    eax = e.sr32(esp + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x30u);
    e.sw32(esp + 0x30u, ecx);
    ecx = esp + 0xd8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = xdiv<PC>(s1, s0);
    ecx = esi;
    e.swf(esp + 0x28u, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x34u);
    e.sw32(esp + 0x34u, edx);
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x34u);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x30u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x478387u); CallRet r = e.call(0x4768d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x478387u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LogicalVertexStream_ReadPosition
    s0 = ld(e.srf(esp + 0x1cu));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    s1 = s0;
    s2 = 1.0;
    e.sw32(esp + 0xbcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    { double T = s2; s2 = s1; s1 = T; }
    e.sw32(esp + 0xc0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    e.sw32(esp + 0xc4u, x0.u[0]);
    if (pf) goto L_4783fd;
    x1 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_4783fd;
    x1 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_4783fd;
    x1 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_478527;
L_4783fd:;
    edx = ebx;
    { u32 A = edx; u32 R = A << 5; edx = R; }
    edx = (u32)(edx + ebp);
    { u32 A = ebp, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ecx = ebp;
    if (!cf) goto L_47846a;
    s1 = ld(e.srf(esp + 0x28u));
    s2 = ld(e.srf(esp + 0x24u));
    s3 = ld(e.srf(esp + 0x20u));
L_478416:;
    s4 = s0;
    s5 = ld(e.rf(ecx));
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_47845d;
    s4 = s3;
    s5 = ld(e.rf(ecx + 0x4u));
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_47845d;
    s4 = s2;
    s5 = ld(e.rf(ecx + 0x8u));
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_47845d;
    s4 = s1;
    s5 = ld(e.rf(ecx + 0xcu));
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_4784f2;
L_47845d:;
    ecx = (u32)(ecx + 0x20u);
    { u32 A = ecx, B = (u32)(edx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_478416; }
    s0 = s3;
    s1 = s2;
L_47846a:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x44u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_478494;
    eax = e.sr32(esp + 0x44u);
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_478482;
    eax = 0x1u;
L_478482:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47848cu); CallRet r = e.call(0x476550u, ecx, A, 1, RET_EAX, edx); e.popchk(0x47848cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CloudParticleArray_Reserve
    ebx = e.sr32(esp + 0x40u);
    ebp = e.sr32(esp + 0x3cu);
L_478494:;
    eax = ebx;
    { u32 A = eax; u32 R = A << 5; eax = R; }
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_4784e9;
    ecx = e.sr32(esp + 0x1cu);
    edx = e.sr32(esp + 0x20u);
    x0 = X{{e.sr32(esp + 0xbcu), 0u, 0u, 0u}};
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x24u);
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x28u);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    e.w32(eax + 0x10u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xc0u), 0u, 0u, 0u}};
    e.w32(eax + 0x14u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0xc4u), 0u, 0u, 0u}};
    e.w32(eax + 0x18u, x0.u[0]);
    e.w32(eax + 0x1cu, 0x1u);
L_4784e9:;
    ebx = (u32)(ebx + 0x1u);
    e.sw32(esp + 0x40u, ebx);
    goto L_478529;
L_4784f2:;
    s0 = s3;
    s1 = s2;
    s0 = ld(e.srf(esp + 0xbcu));
    s0 = xadd<PC>(s0, ld(e.rf(ecx + 0x10u)));
    e.wf(ecx + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0xc0u));
    s0 = xadd<PC>(s0, ld(e.rf(ecx + 0x14u)));
    e.wf(ecx + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x18u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xc4u)));
    e.wf(ecx + 0x18u, st32(s0));
    e.w32(ecx + 0x1cu, (u32)(e.r32(ecx + 0x1cu) + 0x1u));
    goto L_478529;
L_478527:;
L_478529:;
    eax = e.sr32(esp + 0x10u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x50u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (cf) { e.tick(); goto L_478310; }
L_47853e:;
    { u32 A = ebx; u32 R = A << 5; ebx = R; }
    ecx = ebx + ebp;
    { u32 A = ebp, B = (u32)(ecx); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x2cu, ecx);
    if (!cf) goto L_47859a;
    ecx = (u32)(ecx - ebp);
    ecx = (u32)(ecx - 0x1u);
    { u32 A = ecx; u32 R = A >> 5; ecx = R; }
    eax = ebp + 0x18u;
    ecx = (u32)(ecx + 0x1u);
    ebx = ebx;
L_478560:;
    edx = e.r32(eax + 0x4u);
    s0 = (double)(i32)e.r32(eax + 0x4u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_478570;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_478570:;
    e.swf(esp + 0x34u, st32(s0));
    eax = (u32)(eax + 0x20u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    s0 = ld(e.rf(eax - 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(eax - 0x28u, st32(s1));
    s1 = ld(e.rf(eax - 0x24u));
    s1 = xdiv<PC>(s1, s0);
    e.wf(eax - 0x24u, st32(s1));
    s0 = xdiv<PC>(ld(e.rf(eax - 0x20u)), s0);
    e.wf(eax - 0x20u, st32(s0));
    if (!zf) { e.tick(); goto L_478560; }
L_47859a:;
    ebp = 0u;
    { u32 A = e.sr32(esp + 0x50u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, ebp);
    if ((cf||zf)) goto L_478694;
    ebx = ebx;
L_4785b0:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xd4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4785c0u); CallRet r = e.call(0x476180u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4785c0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LogicalVertexStream_ReadColour
    ecx = (u32)e.r8(eax + 0x2u);
    e.sw32(esp + 0x10u, ecx);
    edx = (u32)e.r8(eax + 0x1u);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    s1 = e.r64f(0xce4b48u);
    e.sw32(esp + 0x10u, edx);
    ecx = (u32)e.r8(eax);
    s0 = xdiv<PC>(s0, s1);
    edx = (u32)e.r8(eax + 0x3u);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x58u, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x10u);
    e.sw32(esp + 0x10u, ecx);
    ecx = e.sr32(esp + 0x3cu);
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x5cu, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x10u);
    e.sw32(esp + 0x10u, edx);
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x60u, st32(s1));
    s1 = (double)(i32)e.sr32(esp + 0x10u);
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x64u, st32(s1));
    if (!cf) goto L_478681;
    s1 = ld(e.srf(esp + 0x64u));
    s2 = ld(e.srf(esp + 0x60u));
    s3 = ld(e.srf(esp + 0x5cu));
    s4 = ld(e.srf(esp + 0x58u));
L_478629:;
    s5 = s4;
    s6 = ld(e.rf(ecx));
    { double T = s6; s6 = s5; s5 = T; }
    { double A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_478670;
    s5 = s3;
    s6 = ld(e.rf(ecx + 0x4u));
    { double T = s6; s6 = s5; s5 = T; }
    { double A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_478670;
    s5 = s2;
    s6 = ld(e.rf(ecx + 0x8u));
    { double T = s6; s6 = s5; s5 = T; }
    { double A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_478670;
    s5 = s1;
    s6 = ld(e.rf(ecx + 0xcu));
    { double T = s6; s6 = s5; s5 = T; }
    { double A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_47872b;
L_478670:;
    ecx = (u32)(ecx + 0x20u);
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_478629; }
    s1 = s4;
    s0 = s3;
    s0 = s1;
L_478681:;
L_478683:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(e.sr32(esp + 0x50u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x34u, ebp);
    if (cf) { e.tick(); goto L_4785b0; }
L_478694:;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0x47869du); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x47869du, 0); eax = r.eax; edx = r.edx; }   // 
    eax = e.sr32(esp + 0x48u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x18u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x48u, eax);
    if (cf) { e.tick(); goto L_4782b0; }
L_4786b2:;
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19e8u);
    { e.retslot(esp - 4, 0x4786c2u); CallRet r = e.call(0xbbddf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4786c2u, 0); edx = r.edx; eax = r.eax; }   // BSP_Atmosphere_GetCloudManager
    ecx = e.r32(edi + 0x178u);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(eax + 0x98u));
    ecx = e.r32(ecx + 0x160u);
    ecx = e.r32(ecx + 0xcu);
    edx = (u32)(u8)eax;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4786ebu); CallRet r = e.call(0xb6da70u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4786ebu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneNode_SetVisibilityFactor
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19e8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47870bu); CallRet r = e.call(0xbbddf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x47870bu, 0); edx = r.edx; eax = r.eax; }   // BSP_Atmosphere_GetCloudManager
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x478712u); CallRet r = e.call(0xbbd470u, ecx, A, 1, RET_EAX, edx); e.popchk(0x478712u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_CloudManager_RegisterNode
    ecx = esp + 0x3cu;
    e.sw32(esp + 0xecu, 0xffffffffu);
    { e.retslot(esp - 4, 0x478726u); CallRet r = e.call(0x477020u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x478726u, 0); eax = r.eax; edx = r.edx; }   // BSP_CloudParticleArray_Clear_00477020
    goto L_478a20;
L_47872b:;
    s1 = s4;
    e.sw8(esp + 0x3bu, 0x1u);
    s2 = s3;
    s1 = ld(e.rf(ecx + 0x10u));
    s2 = ld(e.srf(esp + 0x68u));
    s3 = s2;
    s1 = xadd<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(ecx + 0x14u));
    s2 = xadd<PC>(s2, s1);
    e.swf(esp + 0x54u, st32(s2));
    s2 = ld(e.rf(ecx + 0x18u));
    s2 = xadd<PC>(s2, s1);
    e.swf(esp + 0x30u, st32(s2));
    s1 = xadd<PC>(s1, s1);
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = ld(e.srf(esp + 0x4cu));
    s3 = s2;
    s1 = xdiv<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x54u));
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x54u, st32(s2));
    e.sw16(esp + 0x10u, cw);
    s1 = xdiv<PC>(ld(e.srf(esp + 0x30u)), s1);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x30u, eax);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s1 = xmul<PC>(s1, s0);
    cw = e.sr16(esp + 0x30u);
    e.sw32(esp + 0x30u, (u32)fist32rc(s1, cw));
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x30u));
    e.sw8(esp + 0x3au, (u8)ecx);
    cw = e.sr16(esp + 0x10u);
    s1 = ld(e.srf(esp + 0x54u));
    e.sw16(esp + 0x10u, cw);
    s1 = xmul<PC>(s1, s0);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x30u, eax);
    cw = e.sr16(esp + 0x30u);
    e.sw32(esp + 0x30u, (u32)fist32rc(s1, cw));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x30u));
    e.sw8(esp + 0x39u, (u8)edx);
    cw = e.sr16(esp + 0x10u);
    s1 = ld(e.srf(esp + 0x14u));
    e.sw16(esp + 0x10u, cw);
    s1 = xmul<PC>(s1, s0);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x14u, eax);
    eax = e.r32(esi + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    cw = e.sr16(esp + 0x14u);
    e.sw32(esp + 0x14u, (u32)fist32rc(s1, cw));
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x14u));
    e.sw8(esp + 0x38u, (u8)ebx);
    cw = e.sr16(esp + 0x10u);
    if ((sf!=of)) goto L_478825;
    ecx = e.r32(esi + 0xcu);
    edx = e.sr32(esp + 0x38u);
    ecx = ecx * ebp;
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    e.w32(ecx + eax, edx);
    e.tick(); goto L_478681;
L_478825:;
    ecx = (u32)(u8)ecx;
    e.sw32(esp + 0x14u, ecx);
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x34u);
    s1 = (double)(i32)e.sr32(esp + 0x14u);
    s1 = xdiv<PC>(s1, s0);
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(esi + 0x38u);
    edx = (u32)(u8)edx;
    x0 = X{{e.r32(0xce601cu), 0u, 0u, 0u}};
    ebp = e.sr32(esp + 0x34u);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    e.wf(eax + ecx, st32(s1));
    e.sw32(esp + 0x14u, edx);
    s1 = (double)(i32)e.sr32(esp + 0x14u);
    ecx = e.r32(esi + 0x3cu);
    edx = (u32)(u8)ebx;
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    e.wf(eax + ecx, st32(s1));
    e.sw32(esp + 0x14u, edx);
    s1 = (double)(i32)e.sr32(esp + 0x14u);
    ecx = e.r32(esi + 0x40u);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(eax + ecx, st32(s0));
    edx = e.r32(esi + 0x44u);
    e.w32(eax + edx, x0.u[0]);
    e.tick(); goto L_478683;
L_47889a:;
    { u32 A = ecx, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_478a20;
    ecx = e.r32(eax + 0x8u);
    { u32 V = 0xce60d4u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4788b0u); CallRet r = e.call(0x4773a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4788b0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_FindByCString_B
    esi = e.r32(eax + 0xcu);
    { u32 V = 0xce60ecu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4788bfu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4788bfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4788cc;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4788d1;
L_4788cc:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4788d1:;
    ebx = edi + 0x194u;
    { u32 V = 0xce60e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(ebx, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4788e7u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4788e7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4788f4;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4788f9;
L_4788f4:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4788f9:;
    { u32 V = 0xce60e4u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x198u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47890du); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x47890du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_47891a;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_47891f;
L_47891a:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_47891f:;
    ecx = e.r32(edi + 0xc0u);
    e.w32(edi + 0x19cu, x0.u[0]);
    ecx = e.r32(ecx + 0x8u);
    { u32 V = 0xce60acu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47893au); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x47893au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_478947;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_47894c;
L_478947:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_47894c:;
    eax = e.r32(edi + 0x178u);
    e.w32(edi + 0x1a0u, x0.u[0]);
    eax = e.r32(eax + 0x160u);
    ecx = e.r32(eax + 0xcu);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x44u);
    eax = esp + 0x58u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x47896fu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x47896fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x1a0u)));
    eax = e.r32(edi + 0x178u);
    ecx = esp + 0x58u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x68u, st32(s0));
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x478998u); CallRet r = e.call(0xb74390u, ecx, A, 1, RET_EAX, edx); e.popchk(0x478998u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_SetLocalBounds
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4789b0u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4789b0u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { e.retslot(esp - 4, 0x4789b7u); CallRet r = e.call(0xb72b50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4789b7u, 0); edx = r.edx; }   // BSP_RenderableBounds_Reset_Provisional
    eax = e.r32(edi + 0x178u);
    eax = e.r32(eax + 0x160u);
    eax = e.r32(eax + 0xcu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4789d1u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4789d1u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4789d8u); CallRet r = e.call(0xb732c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4789d8u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_MeshObject_GetElement
    esi = e.r32(eax + 0x20u);
    { u32 V = 0xce6000u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x98u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4789ecu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x4789ecu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x9cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0xf8u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x478a09u); CallRet r = e.call(0xb18ac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x478a09u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Material_RegisterFloat4ArrayParameter
    ecx = esp + 0x94u;
    e.sw32(esp + 0xecu, 0xffffffffu);
    { e.retslot(esp - 4, 0x478a20u); CallRet r = e.call(0x41dd20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x478a20u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_DestroyStorage
L_478a20:;
    eax = e.r32(edi);
    edx = e.r32(eax + 0xd8u);
    ecx = edi;
    { e.retslot(esp - 4, 0x478a2cu); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x478a2cu, 0); eax = r.eax; edx = r.edx; }   // 
L_478a2c:;
    ecx = e.sr32(esp + 0xe4u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x475f80 BSP_Vertex_UnpackNineBitTriple: 28 lenh exe, ret 0x8
template <int PC, class E> CallRet l_475f80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    ecx = eax;
    ecx = (u32)(ecx & 0x1ffu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x4u, ecx);
    s0 = (double)(i32)e.sr32(esp + 0x4u);
    if ((sf==of)) goto L_475f9e;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_475f9e:;
    ecx = e.sr32(esp + 0x8u);
    edx = eax;
    e.wf(ecx, st32(s0));
    { u32 A = edx; u32 R = A >> 10; edx = R; }
    edx = (u32)(edx & 0x1ffu);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x4u, edx);
    s0 = (double)(i32)e.sr32(esp + 0x4u);
    if ((sf==of)) goto L_475fc1;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_475fc1:;
    { u32 A = eax; u32 R = A >> 20; eax = R; }
    e.wf(ecx + 0x4u, st32(s0));
    eax = (u32)(eax & 0x1ffu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x4u, eax);
    s0 = (double)(i32)e.sr32(esp + 0x4u);
    if ((sf==of)) goto L_475fde;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_475fde:;
    e.wf(ecx + 0x8u, st32(s0));
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x7dcdd0 BSP_PlaneFlight_WaterSurfaceLaw: 800 lenh exe, ret 0x8 -> st0
template <int PC, class E> CallRet l_7dcdd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0x5cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0xcu);
    e.w32(esi + 0xfcu, 0x2u);
    e.w8(esi + 0x4u, 0x0u);
    e.w8(esi + 0x5u, 0x0u);
    x1 = X{{e.r32(eax + 0x198u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (pf) goto L_7dd349;
    ecx = e.r32(esi + 0x8u);
    { u8 A = e.r8(ecx + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dce18;
    { e.retslot(esp - 4, 0x7dce15u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dce15u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    x0 = X{{0u, 0u, 0u, 0u}};
L_7dce18:;
    edi = e.r32(esi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dce2e;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dce2bu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dce2bu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    x0 = X{{0u, 0u, 0u, 0u}};
L_7dce2e:;
    eax = edi + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dce55u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7dce55u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    edi = e.r32(esi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dce68;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dce68u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dce68u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7dce68:;
    x0 = X{{e.r32(0xce3918u), 0u, 0u, 0u}};
    eax = edi + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x24u;
    e.sw32(esp + 0x5cu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dce9au); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7dce9au, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    edi = e.r32(esi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dcead;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dceadu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dceadu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7dcead:;
    x0 = X{{e.r32(0xce3cc8u), 0u, 0u, 0u}};
    eax = edi + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x5cu;
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x54u;
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dcedfu); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7dcedfu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.srf(esp + 0x44u));
    ecx = e.r32(0xe188a8u);
    e.sw64f(esp + 0x2cu, s0);
    s0 = ld(e.srf(esp + 0x48u));
    ecx = e.r32(ecx + 0x19f0u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dcf0au); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7dcf0au, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    s0 = xsub<PC>(e.sr64f(esp + 0x2cu), s0);
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + 0x19f0u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.sw64f(esp + 0x34u, s0);
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dcf3du); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7dcf3du, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    s0 = xsub<PC>(e.sr64f(esp + 0x2cu), s0);
    eax = e.r32(0xe188a8u);
    ecx = e.r32(eax + 0x19f0u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    e.sw64f(esp + 0x34u, s0);
    s0 = ld(e.srf(esp + 0x68u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dcf6fu); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7dcf6fu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    s0 = xsub<PC>(e.sr64f(esp + 0x2cu), s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xsub<PC>(s0, s2);
    s2 = e.r64f(0xd7a328u);
    s0 = xmul<PC>(s0, s2);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = 0.0;
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if ((cf||zf)) goto L_7dcfb0;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_7dcfd1;
L_7dcfb0:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dcfcb;
    e.sw32(esp + 0x8u, x0.u[0]);
    goto L_7dcfd1;
L_7dcfcb:;
    e.sw32(esp + 0x8u, x1.u[0]);
L_7dcfd1:;
    s3 = ld(e.srf(esp + 0xcu));
    s1 = xsub<PC>(s3, s1);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dcff8;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_7dd011;
L_7dcff8:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd00b;
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_7dd011;
L_7dd00b:;
    e.sw32(esp + 0xcu, x1.u[0]);
L_7dd011:;
    s0 = ld(e.srf(esp + 0x48u));
    edx = e.r32(0xe188a8u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x54u;
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x19f0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7dd039u); CallRet r = e.call(0x78d3d0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7dd039u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // water_surface_normal_0078d3d0
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    x2 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    x1 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x1.u[0]);
    e.sw32(esp + 0x3cu, x0.u[0]);
    if ((cf||zf)) goto L_7dd1ba;
    s0 = ld(e.srf(esp + 0x20u));
    ecx = esp + 0x2cu;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.sw32(esp + 0x20u, x1.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    e.swf(esp + 0x30u, st32(s0));
    { e.retslot(esp - 4, 0x7dd0a9u); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dd0a9u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    e.swf(esp + 0x14u, st32(s0));
    ecx = esp + 0x20u;
    s0 = ld(e.srf(esp + 0x14u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x30u, st32(s0));
    { e.retslot(esp - 4, 0x7dd0ccu); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dd0ccu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x2cu));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd105;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x14u, st32(s0));
    goto L_7dd107;
L_7dd105:;
L_7dd107:;
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x34u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd13e;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
L_7dd13e:;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dd151u); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7dd151u, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd170;
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_7dd176;
L_7dd170:;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
L_7dd176:;
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7dd1b8;
    s1 = ld(e.srf(esp + 0x34u));
    s2 = ld(e.srf(esp + 0x2cu));
    s2 = xmul<PC>(s2, s0);
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s0 = xmul<PC>(s0, s1);
    s0 = xsub<PC>(ld(e.srf(esp + 0x3cu)), s0);
    e.swf(esp + 0x3cu, st32(s0));
    goto L_7dd1ba;
L_7dd1b8:;
L_7dd1ba:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd337;
    s0 = ld(e.srf(esp + 0x58u));
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    ecx = esp + 0x2cu;
    e.swf(esp + 0x4cu, st32(s0));
    e.sw32(esp + 0x18u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    e.swf(esp + 0x30u, st32(s0));
    { e.retslot(esp - 4, 0x7dd216u); CallRet r = e.call(0x419260u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dd216u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_ReciprocalLength
    e.swf(esp + 0x20u, st32(s0));
    ecx = esp + 0x14u;
    s0 = ld(e.srf(esp + 0x20u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x30u, st32(s0));
    { e.retslot(esp - 4, 0x7dd239u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dd239u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x2cu));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd272;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x10u, st32(s0));
    goto L_7dd274;
L_7dd272:;
L_7dd274:;
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x34u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd2ab;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
L_7dd2ab:;
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dd2beu); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7dd2beu, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd2dd;
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_7dd2e3;
L_7dd2dd:;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
L_7dd2e3:;
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7dd335;
    s1 = ld(e.srf(esp + 0x34u));
    eax = e.r32(esi + 0xcu);
    s2 = ld(e.srf(esp + 0x2cu));
    s2 = xmul<PC>(s2, s0);
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s0 = xmul<PC>(s0, s1);
    s0 = xsub<PC>(ld(e.srf(esp + 0x3cu)), s0);
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x194u)));
    goto L_7dd401;
L_7dd335:;
L_7dd337:;
    s0 = ld(e.srf(esp + 0x1cu));
    eax = e.r32(esi + 0xcu);
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x194u)));
    goto L_7dd401;
L_7dd349:;
    edi = e.r32(esi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dd35c;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dd35cu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dd35cu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7dd35c:;
    s0 = ld(e.rf(edi + 0xfcu));
    edx = e.r32(0xe188a8u);
    e.swf(esp + 0x40u, st32(s0));
    esp = (u32)(esp - 0x8u);
    s0 = ld(e.rf(edi + 0x100u));
    ecx = esp + 0x60u;
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(edi + 0x104u));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(edx + 0x19f0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7dd3a2u); CallRet r = e.call(0x78d3d0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7dd3a2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // water_surface_normal_0078d3d0
    s0 = ld(e.srf(esp + 0x44u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw64f(esp + 0x2cu, s0);
    s0 = ld(e.srf(esp + 0x48u));
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x8u);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.swf(esp + 0x4u, st32(s0));
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x48u));
    eax = e.r32(0xe188a8u);
    e.swf(esp, st32(s0));
    ecx = e.r32(eax + 0x19f0u);
    e.sw32(esp + 0x44u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dd3ecu); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7dd3ecu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    s0 = xsub<PC>(e.sr64f(esp + 0x2cu), s0);
    ecx = e.r32(esi + 0xcu);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.rf(ecx + 0x194u)));
L_7dd401:;
    s0 = -s0;
    ecx = esp + 0x34u;
    e.swf(esp + 0xcu, st32(s0));
    { e.retslot(esp - 4, 0x7dd410u); CallRet r = e.call(0x419440u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dd410u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3f_Length
    e.swf(esp + 0x20u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x20u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7dd42a;
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s0));
    goto L_7dd435;
L_7dd42a:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
L_7dd435:;
    s0 = ld(e.srf(esp + 0x1cu));
    edx = esp + 0x34u;
    s1 = s0;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x38u)));
    esp = (u32)(esp - 0xcu);
    ecx = esi;
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x54u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x7dd493u); CallRet r = e.call(0x7db680u, ecx, A, 4, RET_EAX, edx); e.popchk(0x7dd493u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PlaneFlight_CoreLaw
    eax = e.r32(esi + 0xcu);
    s0 = ld(e.srf(esp + 0xcu));
    x0 = X{{e.r32(eax + 0x204u), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd528;
    s0 = xadd<PC>(s0, e.r64f(0xd7a210u));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x6cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7dd4db;
    e.sw32(esp + 0x6cu, x0.u[0]);
    goto L_7dd570;
L_7dd4db:;
    x1 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd4f8;
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x6cu, x2.u[0]);
L_7dd4f8:;
    s0 = ld(e.rf(0xf873e8u));
    s1 = ld(e.srf(esp + 0x6cu));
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
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, x1.u[0]);
    goto L_7dd570;
L_7dd528:;
    s1 = ld(e.rf(eax + 0x508u));
    s1 = xmul<PC>(s1, ld(e.rf(0xf873e0u)));
    e.swf(esp + 0x6cu, st32(s1));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x6cu)));
    s0 = xadd<PC>(s0, e.r64f(0xd7a210u));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd55a;
    e.sw32(esp + 0x6cu, x0.u[0]);
    goto L_7dd566;
L_7dd55a:;
    x1 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, x1.u[0]);
L_7dd566:;
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0x6cu, st32(s0));
L_7dd570:;
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x8u, st32(s0));
    x1 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x1cu, st32(s0));
    edi = e.r32(esi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x58u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x1.u[0]);
    if (!zf) goto L_7dd5b5;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dd5b5u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dd5b5u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7dd5b5:;
    eax = edi + 0xccu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dd5cbu); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7dd5cbu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    s1 = ld(e.srf(esp + 0x4cu));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x40u)));
    s0 = xadd<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x54u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x48u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(e.r64f(0xd7a308u), s0);
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7dd60e;
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_7dd656;
L_7dd60e:;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd62e;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x8u, x1.u[0]);
L_7dd62e:;
    s0 = ld(e.rf(0xf873ecu));
    s1 = ld(e.srf(esp + 0x8u));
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
L_7dd656:;
    e.sw32(esp + 0x1cu, x0.u[0]);
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s1 = ld(e.rf(0xf873e4u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7dd686;
    x0 = X{{e.r32(0xf873e4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, x0.u[0]);
L_7dd686:;
    s0 = ld(e.rf(0xce3804u));
    eax = e.r32(esi + 0xcu);
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    ecx = esp + 0x40u;
    s0 = ld(e.srf(esp + 0x74u));
    edx = esp + 0x64u;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x180u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dd6c4u); CallRet r = e.call(0x7dafd0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x7dd6c4u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PlaneFlightController_ApplyForceAtPoint
    { u8 A = e.r8(esi + 0x94u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7dd83f;
    ecx = e.r32(esi + 0x8u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x34u);
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dd6e0u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x7dd6e0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0x40u;
    e.sw32(esp + 0x44u, x0.u[0]);
    { e.retslot(esp - 4, 0x7dd6f2u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dd6f2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce6454u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd06890u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce3854u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dd721u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dd721u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x20u, st32(s0));
    eax = e.r32(esi + 0x8u);
    x1 = X{{e.r32(eax + 0xc64u), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    if ((cf||zf)) goto L_7dd748;
    e.sw32(esp + 0x6cu, x1.u[0]);
    goto L_7dd755;
L_7dd748:;
    x3 = x2;
    x3.u[0] = bitsf(fbits(x3.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x6cu, x3.u[0]);
L_7dd755:;
    s0 = ld(e.srf(esp + 0x6cu));
    x1 = X{{e.r32(eax + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = 1.0;
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    if ((cf||zf)) goto L_7dd77a;
    e.sw32(esp + 0x6cu, x1.u[0]);
    goto L_7dd784;
L_7dd77a:;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x6cu, x2.u[0]);
L_7dd784:;
    s1 = ld(e.srf(esp + 0x6cu));
    s1 = xadd<PC>(s1, s1);
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = 0.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd7a2;
    e.sw32(esp + 0x1cu, x0.u[0]);
    goto L_7dd7ae;
L_7dd7a2:;
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x1.u[0]);
L_7dd7ae:;
    s1 = ld(e.srf(esp + 0x6cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd7c2;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_7dd7c8;
L_7dd7c2:;
    x1 = X{{e.sr32(esp + 0x6cu), 0u, 0u, 0u}};
L_7dd7c8:;
    s0 = ld(e.rf(0xce3804u));
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x78u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x74u));
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x64u;
    s0 = ld(e.srf(esp + 0x78u));
    edx = esp + 0x58u;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.sw32(esp + 0x5cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x68u, x1.u[0]);
    e.swf(esp + 0x78u, st32(s0));
    e.sw32(esp + 0x60u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x78u));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dd83fu); CallRet r = e.call(0x7dafd0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x7dd83fu, 5); eax = r.eax; edx = r.edx; esp += 20; }   // BSP_PlaneFlightController_ApplyForceAtPoint
L_7dd83f:;
    s0 = ld(e.rf(esi + 0x44u));
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = e.r32(esi + 0xcu);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    e.w32(esi + 0x8cu, x0.u[0]);
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x184u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x4u, st32(s0));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dd875u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dd875u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s1 = 1.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd99f;
    x1 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd99f;
    s0 = xmul<PC>(s0, s0);
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.rf(esi + 0x24u));
    s1 = ld(e.srf(esp + 0x68u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.rf(esi + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x38u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x2cu)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x34u));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    s1 = ld(e.rf(esi + 0x24u));
    s1 = -s1;
    e.swf(esp + 0x68u, st32(s1));
    s1 = ld(e.srf(esp + 0x68u));
    if (cf) goto L_7dd8f3;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    goto L_7dd8f5;
L_7dd8f3:;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
L_7dd8f5:;
    if ((cf||zf)) goto L_7dd909;
    x1 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x34u));
L_7dd909:;
    s1 = ld(e.rf(esi + 0x28u));
    x1 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s1 = -s1;
    e.swf(esp + 0x68u, st32(s1));
    if (cf) goto L_7dd927;
    s1 = ld(e.srf(esp + 0x68u));
    s2 = ld(e.srf(esp + 0x38u));
    goto L_7dd92f;
L_7dd927:;
    s1 = ld(e.srf(esp + 0x38u));
    s2 = ld(e.srf(esp + 0x68u));
L_7dd92f:;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd941;
    x1 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x1.u[0]);
L_7dd941:;
    s1 = ld(e.rf(esi + 0x2cu));
    x1 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s1 = -s1;
    e.swf(esp + 0x68u, st32(s1));
    if (cf) goto L_7dd95f;
    s1 = ld(e.srf(esp + 0x68u));
    s2 = ld(e.srf(esp + 0x3cu));
    goto L_7dd967;
L_7dd95f:;
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = ld(e.srf(esp + 0x68u));
L_7dd967:;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dd979;
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3cu, x0.u[0]);
L_7dd979:;
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x24u)));
    edi = e.sr32(esp); esp += 4;
    e.wf(esi + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x28u)));
    e.wf(esi + 0x28u, st32(s0));
    s0 = ld(e.rf(esi + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.wf(esi + 0x2cu, st32(s0));
    esi = e.sr32(esp); esp += 4;
    s0 = ld(e.srf(esp + 0x4u));
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
L_7dd99f:;
    edi = e.sr32(esp); esp += 4;
    s0 = ld(e.srf(esp + 0x8u));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x5cu);
    e.ret_esp(esp + 12u); return CallRet{eax, s0, edx};
}

// 0x444d20 BSP_WeatherConfig_LoadGlobals: 665 lenh exe, ret 0x0
template <int PC, class E> CallRet l_444d20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5fdd6u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x5ccu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x110u;
    { e.retslot(esp - 4, 0x444d53u); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444d53u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x114u;
    e.sw32(esp + 0x5e8u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x444d6au); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); e.popchk(0x444d6au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1eu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444d7fu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444d7fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_444d9d;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4914u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x444d9au); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x444d9au, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_444d9d:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x118u;
    e.sw8(esp + 0x5ecu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444db7u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444db7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5e4u, 0x0u);
    if (zf) goto L_444dde;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x444dd7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x444dd7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x444ddeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x444ddeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_444dde:;
    eax = esp + 0xfcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x114u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x444df2u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0x444df2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce490cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xd8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5ecu, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444e0eu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444e0eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0xfcu;
    e.sw8(esp + 0x5e4u, 0x4u);
    { e.retslot(esp - 4, 0x444e22u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444e22u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4904u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x60u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444e38u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444e38u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce48f0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw8(esp + 0x5ecu, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444e53u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444e53u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0x6u);
    { e.retslot(esp - 4, 0x444e62u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444e62u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x4u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444e76u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444e76u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce48e0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444e89u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444e89u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0x7u);
    { e.retslot(esp - 4, 0x444e98u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444e98u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x8u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444eacu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444eacu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce48d4u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444ebfu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444ebfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0x8u);
    { e.retslot(esp - 4, 0x444eceu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444eceu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0xcu, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444ee2u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444ee2u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce48c4u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444ef5u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444ef5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0x9u);
    { e.retslot(esp - 4, 0x444f04u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444f04u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x10u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444f18u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444f18u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce48b8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444f2bu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444f2bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0xau);
    { e.retslot(esp - 4, 0x444f3au); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444f3au, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x14u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444f4eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444f4eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce48a8u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444f61u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444f61u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0xbu);
    { e.retslot(esp - 4, 0x444f70u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444f70u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x18u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444f84u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444f84u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4898u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444f97u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444f97u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0xcu);
    { e.retslot(esp - 4, 0x444fa6u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444fa6u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x1cu, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444fbau); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444fbau, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4884u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x444fcdu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x444fcdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0xdu);
    { e.retslot(esp - 4, 0x444fdcu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x444fdcu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x20u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x444ff0u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x444ff0u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4868u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445003u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445003u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0xeu);
    { e.retslot(esp - 4, 0x445012u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x445012u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x24u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x445026u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445026u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4850u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445039u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445039u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0xfu);
    { e.retslot(esp - 4, 0x445048u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x445048u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.wf(esi + 0x28u, st32(s0));
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x44505cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44505cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4838u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xdcu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445072u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445072u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x48u;
    e.sw8(esp + 0x5e4u, 0x10u);
    { e.retslot(esp - 4, 0x445083u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445083u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x70u;
    e.sw8(esp + 0x5e4u, 0x11u);
    { e.retslot(esp - 4, 0x445094u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445094u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    edx = esp + 0x70u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x5ecu, 0x12u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4450afu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4450afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4450bdu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4450bdu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_44517e;
L_4450c5:;
    ecx = esp + 0x48u;
    { e.retslot(esp - 4, 0x4450ceu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4450ceu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    edx = eax + 0x1u;
    goto L_4450e0;
L_4450e0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4450e0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4450f7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4450f7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.sr32(esp + 0x10u);
    if (zf) goto L_445111;
    edx = ebx + 0x1u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x44510eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x44510eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_445111:;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x38u;
    e.sw8(esp + 0x5e8u, 0x13u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445126u); CallRet r = e.call(0x444be0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445126u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeatherFloatMap_LookupOrInsert
    ecx = esp + 0x70u;
    ebp = eax;
    { e.retslot(esp - 4, 0x445131u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x445131u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp, st32(s0));
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5e4u, 0x12u);
    if (zf) goto L_445153;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebx + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x44514cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x44514cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445153u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445153u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_445153:;
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445166u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445166u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445174u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445174u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    ebx = 0u;
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_4450c5; }
L_44517e:;
    ebp = 0x7u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4451c1;
    { e.retslot(esp - 4, 0x44518du); CallRet r = e.call(0x419cc0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44518du, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x8u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445198u); CallRet r = e.call(0xbd1120u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445198u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SizedStoragePool_AllocateBlock
    ecx = e.r32(esi + 0x2cu);
    edi = eax;
    eax = e.r32(esi + 0x30u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4451b7;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4451b0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4451b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4451b7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4451b7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4451b7:;
    e.w32(esi + 0x30u, edi);
    e.w32(esi + 0x2cu, ebp);
    e.w8(edi + 0x7u, 0x0u);
L_4451c1:;
    eax = e.r32(esi + 0x30u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4451da;
    ecx = e.r32(esi + 0x2cu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce4830u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4451d7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4451d7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4451da:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = esp + 0xe8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x114u;
    e.w32(esi + 0x34u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4451fbu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4451fbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce490cu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x30u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5ecu, 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445214u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445214u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = 0xce481cu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x5ecu, 0x15u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445230u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445230u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x5e4u, 0x17u);
    { e.retslot(esp - 4, 0x445241u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445241u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x18u);
    ecx = esp + 0xe8u;
    e.sw8(esp + 0x5e4u, (u8)ebx);
    { e.retslot(esp - 4, 0x445256u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445256u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4810u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x44526fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x44526fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x5e8u, 0x19u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445281u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445281u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0xacu;
    e.sw8(esp + 0x5e4u, (u8)ebx);
    { e.retslot(esp - 4, 0x445294u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445294u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4452a7u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4452a7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    edi = eax;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x5ecu, 0x1au);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4452c4u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4452c4u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ebp = eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x5ecu, 0x1bu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4452e1u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4452e1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0x1cu);
    { e.retslot(esp - 4, 0x4452f0u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x4452f0u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x44u, st32(s0));
    ecx = ebp;
    { e.retslot(esp - 4, 0x4452fbu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x4452fbu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x40u, st32(s0));
    ecx = edi;
    { e.retslot(esp - 4, 0x445306u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x445306u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.wf(esi + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.wf(esi + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x58u, st32(s0));
    ecx = esp + 0xacu;
    e.sw8(esp + 0x5e4u, 0x1bu);
    { e.retslot(esp - 4, 0x445333u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445333u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xc0u;
    e.sw8(esp + 0x5e4u, 0x1au);
    { e.retslot(esp - 4, 0x445347u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445347u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x84u;
    e.sw8(esp + 0x5e4u, (u8)ebx);
    { e.retslot(esp - 4, 0x44535au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44535au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce4800u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445373u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445373u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x5e8u, 0x1du);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445385u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445385u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x84u;
    e.sw8(esp + 0x5e4u, (u8)ebx);
    { e.retslot(esp - 4, 0x445398u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445398u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xb0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4453abu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4453abu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    edi = eax;
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x5ecu, 0x1eu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4453c8u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4453c8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ebp = eax;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    e.sw8(esp + 0x5ecu, 0x1fu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4453e5u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4453e5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x5e4u, 0x20u);
    { e.retslot(esp - 4, 0x4453f4u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x4453f4u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x10u, st32(s0));
    ecx = ebp;
    { e.retslot(esp - 4, 0x4453ffu); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x4453ffu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x40u, st32(s0));
    ecx = edi;
    { e.retslot(esp - 4, 0x44540au); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x44540au, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    ecx = esp + 0x84u;
    e.wf(esi + 0x44u, st32(s0));
    e.sw8(esp + 0x5e4u, 0x1fu);
    s0 = ld(e.srf(esp + 0x40u));
    e.wf(esi + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    e.wf(esi + 0x4cu, st32(s0));
    { e.retslot(esp - 4, 0x445437u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445437u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xc0u;
    e.sw8(esp + 0x5e4u, 0x1eu);
    { e.retslot(esp - 4, 0x44544bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44544bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xacu;
    e.sw8(esp + 0x5e4u, (u8)ebx);
    { e.retslot(esp - 4, 0x44545eu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44545eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce47e8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445477u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445477u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x5e8u, 0x21u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445489u); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445489u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    e.sw8(esp + 0x5e4u, (u8)ebx);
    ecx = esp + 0x84u;
    { e.retslot(esp - 4, 0x44549cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44549cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = esp + 0x70u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4454afu); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4454afu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4454bdu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4454bdu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_44557f;
L_4454c5:;
    ecx = esp + 0x48u;
    { e.retslot(esp - 4, 0x4454ceu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4454ceu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    eax = 0u;
    e.sw32(esp + 0x10u, eax);
    e.sw32(esp + 0x14u, eax);
    eax = ebp;
    edx = eax + 0x1u;
L_4454e0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4454e0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4454f7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4454f7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_445511;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x44550eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x44550eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_445511:;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x5cu;
    e.sw8(esp + 0x5e8u, 0x22u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445526u); CallRet r = e.call(0x444be0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445526u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeatherFloatMap_LookupOrInsert
    ecx = esp + 0x70u;
    ebp = eax;
    { e.retslot(esp - 4, 0x445531u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x445531u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp, st32(s0));
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5e4u, (u8)ebx);
    if (zf) goto L_445556;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x44554fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x44554fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445556u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445556u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_445556:;
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445569u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445569u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445577u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445577u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_4454c5; }
L_44557f:;
    { u32 V = 0xce47d0u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x88u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445598u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445598u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw8(esp + 0x5e8u, 0x23u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4455aau); CallRet r = e.call(0xb67690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4455aau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaObject_Assign
    ecx = esp + 0x84u;
    e.sw8(esp + 0x5e4u, (u8)ebx);
    { e.retslot(esp - 4, 0x4455bdu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4455bdu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edx = esp + 0x70u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x4cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4455d0u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4455d0u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x48u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4455deu); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4455deu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_44569f;
L_4455e6:;
    ecx = esp + 0x48u;
    { e.retslot(esp - 4, 0x4455efu); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4455efu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    ebp = eax;
    eax = 0u;
    e.sw32(esp + 0x10u, eax);
    e.sw32(esp + 0x14u, eax);
    eax = ebp;
    edx = eax + 0x1u;
L_445600:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_445600; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445617u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445617u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    edi = e.sr32(esp + 0x14u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_445631;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x44562eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x44562eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_445631:;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x68u;
    e.sw8(esp + 0x5e8u, 0x24u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445646u); CallRet r = e.call(0x444be0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445646u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeatherFloatMap_LookupOrInsert
    ecx = esp + 0x70u;
    ebp = eax;
    { e.retslot(esp - 4, 0x445651u); CallRet r = e.call(0xb66270u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x445651u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_LuaObject_GetNumber
    e.swf(ebp, st32(s0));
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x5e4u, (u8)ebx);
    if (zf) goto L_445676;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x44566fu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x44566fu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445676u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445676u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_445676:;
    ecx = esp + 0x70u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445689u); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445689u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445697u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445697u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_4455e6; }
L_44569f:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = e.r64f(0xce4790u);
    e.w32(esi + 0x74u, x0.u[0]);
    e.w32(esi + 0x78u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x4u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_4456ce;
L_4456c0:;
    s1 = ld(e.rf(esi + 0x4u));
    s1 = xadd<PC>(s1, s0);
    e.wf(esi + 0x4u, st32(s1));
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x4u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) { e.tick(); goto L_4456c0; }
L_4456ce:;
    x1 = X{{e.r32(esi + 0x4u), 0u, 0u, 0u}};
    x0 = X{{e.r32(0xce4788u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_4456f2;
L_4456e0:;
    s1 = ld(e.rf(esi + 0x4u));
    s1 = xsub<PC>(s1, s0);
    e.wf(esi + 0x4u, st32(s1));
    x1 = X{{e.r32(esi + 0x4u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) { e.tick(); goto L_4456e0; }
L_4456f2:;
    ecx = esp + 0x98u;
    e.sw8(esp + 0x5e4u, 0x12u);
    { e.retslot(esp - 4, 0x445708u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445708u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x70u;
    e.sw8(esp + 0x5e4u, 0x11u);
    { e.retslot(esp - 4, 0x445719u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445719u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x48u;
    e.sw8(esp + 0x5e4u, 0x10u);
    { e.retslot(esp - 4, 0x44572au); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44572au, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x18u;
    e.sw8(esp + 0x5e4u, 0x5u);
    { e.retslot(esp - 4, 0x44573bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44573bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x5e4u, 0x4u);
    { e.retslot(esp - 4, 0x44574cu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x44574cu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0xd4u;
    e.sw8(esp + 0x5e4u, 0x0u);
    { e.retslot(esp - 4, 0x445760u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445760u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x110u;
    e.sw32(esp + 0x5e4u, 0xffffffffu);
    { e.retslot(esp - 4, 0x445777u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x445777u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x5dcu);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x78dcf0 BSP_OceanEnvironment_InitBeams: 137 lenh exe, ret 0x8
template <int PC, class E> CallRet l_78dcf0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8acfdu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    edi = 0u;
    ebx = 0u;
    e.sw32(esp + 0x1cu, ebx);
    { u32 V = 0x1au; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    e.sw32(esp + 0x24u, edi);
    e.sw32(esp + 0x28u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x78dd2bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x78dd2bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x20u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_78dd5b;
    edi = e.sr32(esp + 0x1cu);
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xd043bcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x78dd46u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x78dd46u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x78dd52u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x78dd52u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x78dd59u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x78dd59u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    edi = 0u;
L_78dd5b:;
    ecx = e.r32(ebp + 0xacu);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_78dd74;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78dd6eu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x78dd6eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebp + 0xacu, edi);
L_78dd74:;
    { u32 V = 0xfcu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78dd7eu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x78dd7eu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x1cu, esi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_78ddf5;
    eax = e.r32(ebp + 0xa8u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = e.r32(0xce221cu);
    if (zf) goto L_78ddaa;
    eax = e.r32(eax + 0xcu);
    e.sw32(esp + 0x14u, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78dda8u); CallRet r = e.call(edi, ecx, A, 1, RET_EAX, edx); e.popchk(0x78dda8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_78ddb2;
L_78ddaa:;
    e.sw32(esp + 0x14u, 0x0u);
L_78ddb2:;
    eax = e.sr32(esp + 0x34u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_78ddc9;
    eax = e.r32(eax + 0x8u);
    e.sw32(esp + 0x10u, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78ddc7u); CallRet r = e.call(edi, ecx, A, 1, RET_EAX, edx); e.popchk(0x78ddc7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_78ddd1;
L_78ddc9:;
    e.sw32(esp + 0x10u, 0x0u);
L_78ddd1:;
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = 0x3u;
    ecx = esi;
    e.sw32(esp + 0x34u, 0x2u);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x78ddf3u); CallRet r = e.call(0xba3a60u, ecx, A, 2, RET_EAX, edx); e.popchk(0x78ddf3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_OceanBeams_Construct
    goto L_78ddf7;
L_78ddf5:;
    eax = 0u;
L_78ddf7:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(0xce2220u);
    e.w32(ebp + 0xacu, eax);
    e.sw32(esp + 0x2cu, 0x3u);
    if (zf) goto L_78de3b;
    eax = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx & 0xfffffffdu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_78de3b;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78de27u); CallRet r = e.call(edi, ecx, A, 1, RET_EAX, edx); e.popchk(0x78de27u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_78de33;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x78de33u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x78de33u, 0); eax = r.eax; edx = r.edx; }   // 
L_78de33:;
    e.sw32(esp + 0x10u, 0x0u);
L_78de3b:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, 0xffffffffu);
    if (zf) goto L_78de64;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_78de64;
    esi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78de58u); CallRet r = e.call(edi, ecx, A, 1, RET_EAX, edx); e.popchk(0x78de58u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_78de64;
    edx = e.r32(esi);
    eax = e.r32(edx);
    ecx = esi;
    { e.retslot(esp - 4, 0x78de64u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x78de64u, 0); eax = r.eax; edx = r.edx; }   // 
L_78de64:;
    eax = e.sr32(esp + 0x38u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_78de78;
    ecx = e.r32(ebp + 0xacu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78de78u); CallRet r = e.call(0x78d9f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x78de78u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_OceanBeams_AssignSettings
L_78de78:;
    ecx = e.r32(ebp + 0xacu);
    { e.retslot(esp - 4, 0x78de83u); CallRet r = e.call(0xba3bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x78de83u, 0); eax = r.eax; edx = r.edx; }   // BSP_OceanBeams_Initialize
    ecx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x70fdb0 BSP_LogicalVertexStream_ReadNormal: 194 lenh exe, ret 0x8
template <int PC, class E> CallRet l_70fdb0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_71002e;
    eax = e.r32(esi + 0x20u);
    eax = (u32)(eax + 0xfffffffeu);
    { u32 A = eax, B = (u32)(0xeu); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_70ffdc;
    switch (e.r32(eax * 4 + 0x710058u)) { case 0x70fdd6u: goto L_70fdd6; case 0x70fe09u: goto L_70fe09; case 0x70fe3bu: goto L_70fe3b; case 0x70fe71u: goto L_70fe71; case 0x70fea7u: goto L_70fea7; case 0x70fecau: goto L_70feca; case 0x70ff0cu: goto L_70ff0c; case 0x70ff75u: goto L_70ff75; case 0x70ffc1u: goto L_70ffc1; case 0x70ffdcu: goto L_70ffdc; default: return e.trap(0x70fdcfu); }
L_70fdd6:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x1cu));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_70ffdc;
L_70fe09:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x1cu));
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    eax = 0u;
L_70fe20:;
    edx = (u32)e.r8(eax + ecx);
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp + eax * 4 + 0x4u, x0.u[0]);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_70fe20; }
    goto L_70ffdc;
L_70fe3b:;
    ecx = e.r32(esi + 0xcu);
    s0 = e.r64f(0xce4b48u);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x1cu));
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    eax = 0u;
L_70fe51:;
    edx = (u32)e.r8(eax + ecx);
    e.sw32(esp + 0x18u, edx);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    s1 = (double)(i32)e.sr32(esp + 0x18u);
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + eax * 4, st32(s1));
    if (cf) { e.tick(); goto L_70fe51; }
    goto L_70ffdc;
L_70fe71:;
    ecx = e.r32(esi + 0xcu);
    s0 = e.r64f(0xce4b48u);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x1cu));
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    eax = 0u;
L_70fe87:;
    edx = (u32)e.r8(eax + ecx);
    e.sw32(esp + 0x18u, edx);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    s1 = (double)(i32)e.sr32(esp + 0x18u);
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + eax * 4, st32(s1));
    if (cf) { e.tick(); goto L_70fe87; }
    goto L_70ffdc;
L_70fea7:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x1cu));
    edx = e.r32(esi + 0x8u);
    eax = esp + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + ecx * 4);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x70fec5u); CallRet r = e.call(0x475f80u, ecx, A, 2, RET_EAX, edx); e.popchk(0x70fec5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vertex_UnpackNineBitTriple
    goto L_70ffdc;
L_70feca:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x1cu));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(i32)(int16_t)(u16)ecx;
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    x0.u[0] = bitsf((float)(i32)(edx));
    ecx = (u32)(i32)(int16_t)(u16)ecx;
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = (u32)(i32)(int16_t)(u16)eax;
    x0.u[0] = bitsf((float)(i32)(ecx));
    e.sw32(esp + 0x8u, x0.u[0]);
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_70ffdc;
L_70ff0c:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x1cu));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(i32)(int16_t)(u16)ecx;
    e.sw32(esp + 0x18u, edx);
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    ecx = (u32)(i32)(int16_t)(u16)ecx;
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, ecx);
    e.swf(esp + 0x4u, st32(s0));
    edx = (u32)(i32)(int16_t)(u16)eax;
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, edx);
    e.swf(esp + 0x8u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = e.r64f(0xce5f98u);
L_70ff59:;
    s0 = xdiv<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0xcu)), s0);
    e.swf(esp + 0xcu, st32(s0));
    goto L_70ffdc;
L_70ff75:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x18u);
    eax = (u32)(eax + e.r32(esi + 0x1cu));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(u16)ecx;
    e.sw32(esp + 0x18u, edx);
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    eax = (u32)(u16)eax;
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, ecx);
    e.swf(esp + 0x4u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.sw32(esp + 0x18u, eax);
    e.swf(esp + 0x8u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = e.r64f(0xce5f90u);
    e.tick(); goto L_70ff59;
L_70ffc1:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x1cu));
    { u32 V = 0x3u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    edx = esp + 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x70ffdcu); CallRet r = e.call(0xa4c2aeu, ecx, A, 3, RET_EAX, edx); e.popchk(0x70ffdcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
L_70ffdc:;
    eax = e.r32(esi + 0x24u);
    s0 = ld(e.srf(esp + 0x4u));
    ecx = e.r32(esi + 0x50u);
    { u32 A = eax; u32 R = A << 5; eax = R; }
    s0 = xmul<PC>(s0, ld(e.rf(eax + ecx)));
    eax = (u32)(eax + ecx);
    esi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x10u)));
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x14u)));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x8u)));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x18u)));
    eax = e.sr32(esp + 0x10u);
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(eax + 0x8u, st32(s0));
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_71002e:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x1cu));
    eax = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    esi = e.sr32(esp); esp += 4;
    s0 = ld(e.rf(ecx));
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    e.wf(eax + 0x8u, st32(s0));
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x43ad80 Unknown_QuadMesh_SetVertexHeights_0043ad80: 79 lenh exe, ret 0x0
template <int PC, class E> CallRet l_43ad80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi);
    edx = e.r32(eax + 0xa0u);
    { e.retslot(esp - 4, 0x43ad91u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x43ad91u, 0); eax = r.eax; edx = r.edx; }   // 
    esi = eax;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x9cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x43ada1u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x43ada1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(eax + 0x10u);
    ecx = e.r32(eax + 0xcu);
    eax = (u32)(eax + 0xcu);
    e.sw32(esp + 0x10u, edx);
    edx = e.r32(eax + 0xcu);
    e.sw32(esp + 0x18u, edx);
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.sw32(esp + 0xcu, ecx);
    ecx = e.r32(eax + 0x8u);
    eax = e.r32(esi);
    edx = e.r32(eax + 0x10u);
    e.swf(esp + 0x8u, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ecx);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x43addbu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x43addbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    s0 = ld(e.srf(esp + 0x8u));
    s1 = e.r64f(0xce42d8u);
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax + e.r32(esi + 0x28u));
    s1 = xmul<PC>(s1, s0);
    s2 = e.r64f(0xce42c8u);
    x1 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    x2 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s1 = xmul<PC>(s1, s2);
    e.w32(eax, x1.u[0]);
    s3 = ld(e.srf(esp + 0x10u));
    edi = e.sr32(esp); esp += 4;
    s4 = s3;
    s1 = xadd<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x4u, st32(s3));
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    { double T = s2; s2 = s0; s0 = T; }
    s2 = xmul<PC>(s2, e.r64f(0xce42d0u));
    e.w32(eax + 0x4u, x0.u[0]);
    eax = e.r32(esi + 0xcu);
    eax = (u32)(eax + e.r32(esi + 0x8u));
    s0 = xmul<PC>(s0, s2);
    eax = (u32)(eax + e.r32(esi + 0x28u));
    e.w32(eax + 0x4u, x0.u[0]);
    s0 = xadd<PC>(s0, s1);
    e.w32(eax, x2.u[0]);
    eax = e.r32(esi + 0xcu);
    eax = eax + eax * 2;
    e.swf(esp + 0x4u, st32(s0));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    x0 = X{{e.sr32(esp + 0x4u), 0u, 0u, 0u}};
    eax = (u32)(eax + e.r32(esi + 0x28u));
    e.w32(eax, x2.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    ecx = e.r32(esi + 0x8u);
    eax = e.r32(esi + 0xcu);
    eax = ecx + eax * 2;
    eax = (u32)(eax + e.r32(esi + 0x28u));
    ecx = esi;
    e.w32(eax, x1.u[0]);
    e.w32(eax + 0x4u, x0.u[0]);
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    { e.ret_esp(esp + 4u); return e.call(eax, ecx, nullptr, 0, RET_EAX, edx); }   // jmp 
}

// 0x6f0e20 BSP_FogCloudField_Update: 349 lenh exe, ret 0x8
template <int PC, class E> CallRet l_6f0e20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    esp = (u32)(esp - 0xb4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    esi = e.r32(edi + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x4cu, edi);
    e.sw8(esp + 0x47u, 0x0u);
    if ((cf||zf)) goto L_6f0e47;
    { e.retslot(esp - 4, 0x6f0e47u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f0e47u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f0e47:;
    ebx = e.sr32(ebp + 0x8u);
    ebx = ebx;
L_6f0e50:;
    eax = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x54u, eax);
    if ((cf||zf)) goto L_6f0e61;
    { e.retslot(esp - 4, 0x6f0e61u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f0e61u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f0e61:;
    eax = edi;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, eax);
    if (zf) goto L_6f0e6f;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6f0e78;
L_6f0e6f:;
    { e.retslot(esp - 4, 0x6f0e74u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f0e74u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x70u);
L_6f0e78:;
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x54u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6f11d1;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f0e8f;
    { e.retslot(esp - 4, 0x6f0e8bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f0e8bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x70u);
L_6f0e8f:;
    { u32 A = esi, B = (u32)(e.r32(eax + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6f0e99;
    { e.retslot(esp - 4, 0x6f0e99u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f0e99u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f0e99:;
    ecx = e.r32(esi);
    { u8 A = e.r8(ecx + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x54u, ecx);
    if (!zf) goto L_6f0eae;
    { e.retslot(esp - 4, 0x6f0eaau); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f0eaau, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
    ecx = e.sr32(esp + 0x54u);
L_6f0eae:;
    s0 = ld(e.rf(ecx + 0x120u));
    x0 = X{{e.r32(edi + 0x18u), 0u, 0u, 0u}};
    e.swf(esp + 0x90u, st32(s0));
    e.sw32(esp + 0x48u, x0.u[0]);
    s0 = ld(e.rf(ecx + 0x124u));
    e.swf(esp + 0x94u, st32(s0));
    s0 = ld(e.rf(ecx + 0x128u));
    e.swf(esp + 0x98u, st32(s0));
    s0 = ld(e.srf(esp + 0x90u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx)));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.srf(esp + 0x94u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x4u)));
    e.swf(esp + 0x88u, st32(s0));
    s0 = ld(e.srf(esp + 0x98u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x8cu, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xadd<PC>(s0, s0);
    e.sw64f(esp + 0x68u, s0);
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x84u));
    s1 = ld(e.srf(esp + 0x54u));
    s0 = std::fmod(s0, s1);
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x48u)));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.srf(esp + 0x84u));
    e.sw32(esp + 0x58u, x0.u[0]);
    s1 = ld(e.srf(esp + 0x58u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f0f6f;
    s0 = xadd<PC>(s0, e.sr64f(esp + 0x68u));
    e.swf(esp + 0x84u, st32(s0));
    goto L_6f0f8a;
L_6f0f6f:;
    s1 = ld(e.srf(esp + 0x48u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_6f0f88;
    s0 = xsub<PC>(s0, e.sr64f(esp + 0x68u));
    e.swf(esp + 0x84u, st32(s0));
    goto L_6f0f8a;
L_6f0f88:;
L_6f0f8a:;
    s0 = ld(e.rf(edi + 0x1cu));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xadd<PC>(s0, s0);
    e.sw64f(esp + 0x78u, s0);
    s1 = ld(e.srf(esp + 0x88u));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x5cu, st32(s1));
    s1 = ld(e.srf(esp + 0x5cu));
    s0 = std::fmod(s0, s1);
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    e.swf(esp + 0x88u, st32(s0));
    s0 = ld(e.srf(esp + 0x88u));
    s1 = ld(e.srf(esp + 0x50u));
    s2 = s1;
    s2 = -s2;
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f0fe2;
    s0 = xadd<PC>(s0, e.sr64f(esp + 0x78u));
    e.swf(esp + 0x88u, st32(s0));
    goto L_6f0ff9;
L_6f0fe2:;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_6f0ff7;
    s0 = xsub<PC>(s0, e.sr64f(esp + 0x78u));
    e.swf(esp + 0x88u, st32(s0));
    goto L_6f0ff9;
L_6f0ff7:;
L_6f0ff9:;
    s0 = ld(e.srf(esp + 0x8cu));
    s1 = ld(e.srf(esp + 0x54u));
    s0 = std::fmod(s0, s1);
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    e.swf(esp + 0x8cu, st32(s0));
    s0 = ld(e.srf(esp + 0x8cu));
    s1 = ld(e.srf(esp + 0x58u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f102d;
    s0 = xadd<PC>(s0, e.sr64f(esp + 0x68u));
    goto L_6f103d;
L_6f102d:;
    s1 = ld(e.srf(esp + 0x48u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_6f104b;
    s0 = xsub<PC>(s0, e.sr64f(esp + 0x68u));
L_6f103d:;
    e.swf(esp + 0x8cu, st32(s0));
    s0 = ld(e.srf(esp + 0x8cu));
L_6f104b:;
    edi = e.sr32(esp + 0x70u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6f1062;
    { e.retslot(esp - 4, 0x6f105bu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f105bu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    s0 = ld(e.srf(esp + 0x8cu));
L_6f1062:;
    s1 = ld(e.rf(ebx));
    ecx = e.r32(esi);
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x84u)));
    edx = esp + 0xb4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xb8u, st32(s1));
    s1 = ld(e.rf(ebx + 0x4u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x8cu)));
    e.swf(esp + 0xbcu, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0xc0u, st32(s0));
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x30u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f109eu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f109eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6f10a8;
    { e.retslot(esp - 4, 0x6f10a8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f10a8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f10a8:;
    edi = e.r32(esi);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f10b7;
    ecx = edi;
    { e.retslot(esp - 4, 0x6f10b7u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f10b7u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_6f10b7:;
    s0 = ld(e.rf(edi + 0x120u));
    e.swf(esp + 0x9cu, st32(s0));
    s0 = ld(e.rf(edi + 0x124u));
    e.swf(esp + 0xa0u, st32(s0));
    s0 = ld(e.rf(edi + 0x128u));
    edi = e.sr32(esp + 0x4cu);
    e.swf(esp + 0xa4u, st32(s0));
    s0 = ld(e.srf(esp + 0x9cu));
    s0 = xsub<PC>(s0, ld(e.rf(ebx)));
    e.swf(esp + 0xa8u, st32(s0));
    s0 = ld(e.srf(esp + 0xa0u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x4u)));
    e.swf(esp + 0xacu, st32(s0));
    s0 = ld(e.srf(esp + 0xa4u));
    s0 = xsub<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0xb0u, st32(s0));
    s0 = ld(e.srf(esp + 0xa8u));
    e.swf(esp + 0x5cu, st32(s0));
    ecx = e.sr32(esp + 0x5cu);
    ecx = (u32)(ecx & 0x7fffffffu);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x5cu, ecx);
    if (cf) goto L_6f1137;
    { e.retslot(esp - 4, 0x6f1137u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f1137u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f1137:;
    s0 = ld(e.srf(esp + 0x5cu));
    edx = e.r32(esi);
    s1 = ld(e.rf(edx + 0x184u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f11bf;
    x0 = X{{e.sr32(esp + 0xacu), 0u, 0u, 0u}};
    e.sw32(esp + 0x60u, x0.u[0]);
    eax = e.sr32(esp + 0x60u);
    eax = (u32)(eax & 0x7fffffffu);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x5cu, eax);
    if (cf) goto L_6f116f;
    { e.retslot(esp - 4, 0x6f116fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f116fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f116f:;
    s0 = ld(e.srf(esp + 0x5cu));
    ecx = e.r32(esi);
    s1 = ld(e.rf(ecx + 0x188u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f11bf;
    x0 = X{{e.sr32(esp + 0xb0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x64u, x0.u[0]);
    edx = e.sr32(esp + 0x64u);
    edx = (u32)(edx & 0x7fffffffu);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x5cu, edx);
    if (cf) goto L_6f11a8;
    { e.retslot(esp - 4, 0x6f11a8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f11a8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f11a8:;
    s0 = ld(e.srf(esp + 0x5cu));
    eax = e.r32(esi);
    s1 = ld(e.rf(eax + 0x18cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f11bf;
    e.sw8(esp + 0x47u, 0x1u);
L_6f11bf:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6f11c9;
    { e.retslot(esp - 4, 0x6f11c9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f11c9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f11c9:;
    esi = (u32)(esi + 0x4u);
    e.tick(); goto L_6f0e50;
L_6f11d1:;
    { u8 A = e.sr8(esp + 0x47u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(ebp + 0xcu));
    s0 = xmul<PC>(s0, e.r64f(0xce3840u));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.rf(edi + 0x14u));
    if (zf) goto L_6f1236;
    x0 = X{{e.r32(0xcfad80u), 0u, 0u, 0u}};
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    s1 = e.r64f(0xcef258u);
    s1 = xsub<PC>(s0, s1);
    e.swf(esp + 0x64u, st32(s1));
    ecx = e.sr32(esp + 0x64u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x64u, ecx);
    s1 = ld(e.srf(esp + 0x64u));
    s2 = ld(e.srf(esp + 0x60u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_6f122b;
    s0 = s1;
    e.w32(edi + 0x14u, x0.u[0]);
    goto L_6f1284;
L_6f122b:;
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x58u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f127f;
    s0 = xadd<PC>(s0, s1);
    goto L_6f1281;
L_6f1236:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    s1 = e.r64f(0xd7a258u);
    s1 = xsub<PC>(s0, s1);
    e.swf(esp + 0x64u, st32(s1));
    edx = e.sr32(esp + 0x64u);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x64u, edx);
    s1 = ld(e.srf(esp + 0x64u));
    s2 = ld(e.srf(esp + 0x60u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_6f1274;
    s0 = s1;
    e.w32(edi + 0x14u, x0.u[0]);
    goto L_6f1284;
L_6f1274:;
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x58u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6f127f;
    s0 = xadd<PC>(s0, s1);
    goto L_6f1281;
L_6f127f:;
    s0 = xsub<PC>(s0, s1);
L_6f1281:;
    e.wf(edi + 0x14u, st32(s0));
L_6f1284:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0xffu);
    e.sw8(esp + 0x4au, (u8)eax);
    e.sw8(esp + 0x49u, (u8)eax);
    e.sw8(esp + 0x48u, (u8)eax);
    eax = (u32)ftol_sse(ld(fbits(e.r32(edi + 0x14u))));
    edi = e.r32(edi + 0x10u);
    e.sw8(esp + 0x4bu, (u8)eax);
    esi = e.sr32(esp + 0x48u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.w32(edi + 0x18cu, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f12b1u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f12b1u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f12bau); CallRet r = e.call(0xb73260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f12bau, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Geometry_GetVertexStream
    edi = eax;
    edx = e.r32(edi);
    eax = e.r32(edx + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6f12cbu); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0x6f12cbu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    e.w32(eax + 0x18u, esi);
    eax = (u32)(eax + 0x24u);
    e.w32(eax + 0x18u, esi);
    eax = (u32)(eax + 0x24u);
    e.w32(eax + 0x18u, esi);
    e.w32(eax + 0x3cu, esi);
    edx = e.r32(edi);
    eax = e.r32(edx + 0x14u);
    ecx = edi;
    { e.retslot(esp - 4, 0x6f12e6u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f12e6u, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(0xe188a8u);
    esi = e.r32(ecx + 0x19fcu);
    { u8 A = e.r8(esi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f12ff;
    ecx = esi;
    { e.retslot(esp - 4, 0x6f12ffu); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f12ffu, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_6f12ff:;
    edi = e.sr32(esp + 0x4cu);
    ecx = e.r32(edi + 0x10u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x34u);
    esi = (u32)(esi + 0xf0u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f1314u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f1314u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(edi + 0x14u));
    ecx = e.r32(0xe188a8u);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    { u32 V = 0xcfad70u; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(0xce397cu));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    e.swf(esp, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x6f133eu); CallRet r = e.call(0x4c7070u, ecx, A, 6, RET_EAX, edx); e.popchk(0x6f133eu, 0); eax = r.eax; edx = r.edx; }   // BSP_DiagnosticPrintf
    esp = (u32)(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x6dc5a0 BSP_MarkerManager_RemoveGuiHighlight: 118 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6dc5a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc821f0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x14u;
    esi = ebx + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6dc5d2u); CallRet r = e.call(0x6d8870u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6dc5d2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = e.sr32(esp + 0x10u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebp = e.r32(esi + 0x4u);
    if (zf) goto L_6dc5e1;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6dc5e6;
L_6dc5e1:;
    { e.retslot(esp - 4, 0x6dc5e6u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6dc5e6u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6dc5e6:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x38u);
    if (zf) goto L_6dc60e;
    s0 = 0.0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, e.r64f(0xcf8fc8u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.wf(ebp + 0x94u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6dc60eu); CallRet r = e.call(0x6d9bf0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6dc60eu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
L_6dc60e:;
    eax = esp + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    esi = ebx + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6dc622u); CallRet r = e.call(0x6d8870u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6dc622u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = e.r32(eax);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(eax + 0x4u);
    edx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x14u, eax);
    e.sw32(esp + 0x1cu, edx);
    if (zf) goto L_6dc63a;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6dc643;
L_6dc63a:;
    { e.retslot(esp - 4, 0x6dc63fu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6dc63fu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    eax = e.sr32(esp + 0x14u);
L_6dc643:;
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6dc66a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6dc657u); CallRet r = e.call(0x6d9bf0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6dc657u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = (edx & 0xFFFFFF00u) | (u8)(0u);
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6dc66au); CallRet r = e.call(0x6dbac0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6dc66au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_GuiElement_ApplyHighlightPulse
L_6dc66a:;
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x1cu;
    esi = ebx + 0x44u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6dc67eu); CallRet r = e.call(0x6d8870u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6dc67eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    edi = e.r32(eax);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(eax + 0x4u);
    eax = e.r32(esi + 0x4u);
    e.sw32(esp + 0x1cu, eax);
    if (zf) goto L_6dc692;
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6dc697;
L_6dc692:;
    { e.retslot(esp - 4, 0x6dc697u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6dc697u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6dc697:;
    { u32 A = ebx, B = (u32)(e.sr32(esp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6dc6d7;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x6dc6abu); CallRet r = e.call(0x6d9bf0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x6dc6abu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edx = e.r32(ebp);
    edx = e.r32(edx + 0x54u);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6dc6bau); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x6dc6bau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(ebp);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = e.r32(eax + 0x50u);
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    e.sw32(esp + 0x28u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6dc6d7u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x6dc6d7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6dc6d7:;
    ecx = e.sr32(esp + 0x28u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4ed910 BSP_SceneFile_ApplyTerrainTextureHeader: 624 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4ed910(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc67ef1u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x554u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebx = 0u;
    { u32 V = 0x11u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x34u, edi);
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ed952u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ed952u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4ed970;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b98u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ed96du); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ed96du, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4ed970:;
    ecx = e.r32(0xf8d434u);
    edx = edi + 0xb98u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ed98eu); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ed98eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    ecx = e.sr32(esp + 0x18u);
    ebp = (u32)(ebp | 0xffffffffu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4ed9b7;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ed9b0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ed9b0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ed9b7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ed9b7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4ed9b7:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xeu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ed9ccu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ed9ccu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4ed9ea;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b88u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ed9e7u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ed9e7u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4ed9ea:;
    ecx = e.r32(0xf8d434u);
    edx = edi + 0xba8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4eda0cu); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4eda0cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4eda32;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4eda2bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4eda2bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4eda32u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4eda32u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4eda32:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4eda47u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4eda47u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4eda65;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b7cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4eda62u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4eda62u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4eda65:;
    ecx = e.r32(0xf8d434u);
    esi = edi + 0xbc4u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4eda87u); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4eda87u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4edaad;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edaa6u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edaa6u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edaadu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edaadu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edaad:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edac2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edac2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4edae0;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b70u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edaddu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edaddu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4edae0:;
    ecx = e.r32(0xf8d434u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edafcu); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edafcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4edb22;
    ecx = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edb1bu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edb1bu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edb22u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edb22u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edb22:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edb37u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edb37u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4edb55;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b64u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edb52u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edb52u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4edb55:;
    ecx = e.r32(0xf8d434u);
    edx = edi + 0xbccu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x4u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edb77u); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edb77u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4edb9d;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edb96u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edb96u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edb9du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edb9du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edb9d:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edbb2u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edbb2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4edbd0;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b58u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edbcdu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edbcdu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4edbd0:;
    ecx = e.r32(0xf8d434u);
    edx = edi + 0xbd4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x5u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edbf2u); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edbf2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4edc18;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edc11u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edc11u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edc18u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edc18u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edc18:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edc2du); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edc2du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4edc4b;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce94fcu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edc48u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edc48u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4edc4b:;
    ecx = e.r32(0xf8d434u);
    edx = edi + 0xbdcu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edc6du); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edc6du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4edc93;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edc8cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edc8cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edc93u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edc93u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edc93:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xau; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edca8u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edca8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4edcc6;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b4cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edcc3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edcc3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4edcc6:;
    ecx = e.r32(0xf8d434u);
    { u32 V = 0xe18990u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edce6u); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edce6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4edd0c;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edd05u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edd05u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edd0cu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edd0cu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edd0c:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x13u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    e.sw32(esp + 0x1cu, ebx);
    e.sw32(esp + 0x20u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edd21u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edd21u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x18u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4edd3f;
    ecx = e.sr32(esp + 0x14u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce9b38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edd3cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edd3cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4edd3f:;
    ecx = e.r32(0xf8d434u);
    edx = edi + 0xbe4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x574u, 0x8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edd61u); CallRet r = e.call(0xb1b830u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edd61u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_WorldParameterTable_SetString
    ecx = e.sr32(esp + 0x18u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, ebp);
    if (zf) goto L_4edd87;
    eax = e.sr32(esp + 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edd80u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edd80u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4edd87u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4edd87u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edd87:;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x120u);
    { e.retslot(esp - 4, 0x4edd97u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4edd97u, 0); eax = r.eax; edx = r.edx; }   // 
    ebp = 0u;
    esi = edi + 0xd5cu;
L_4edda0:;
    ecx = e.r32(esi);
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe18b5cu); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ede4c;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = esi + 0x4u;
    if (zf) goto L_4ede4c;
    ecx = e.r32(0xf8bbe8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4eddcfu); CallRet r = e.call(0xa83fd0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4eddcfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SoundSampleCache_AcquireByName
    eax = e.r32(eax);
    edi = e.r32(esi);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, 0x9u);
    if (zf) goto L_4ede0c;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi, eax);
    if (zf) goto L_4eddf2;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4eddf2u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x4eddf2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_4eddf2:;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4ede0c;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ede00u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4ede00u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ede0c;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4ede0cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ede0cu, 0); eax = r.eax; edx = r.edx; }   // 
L_4ede0c:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x56cu, 0xffffffffu);
    if (zf) goto L_4ede3b;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ede2bu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4ede2bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ede37;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4ede37u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ede37u, 0); eax = r.eax; edx = r.edx; }   // 
L_4ede37:;
    e.sw32(esp + 0x14u, ebx);
L_4ede3b:;
    ecx = e.r32(0xf8bbd8u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ede48u); CallRet r = e.call(0xa7f2f0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ede48u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SoundSystem_SetRetainedChannel
    edi = e.sr32(esp + 0x2cu);
L_4ede4c:;
    ebp = (u32)(ebp + 0x1u);
    esi = (u32)(esi + 0x14u);
    { u32 A = ebp, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_4edda0; }
    ecx = e.r32(0x109ceecu);
    { e.retslot(esp - 4, 0x4ede66u); CallRet r = e.call(0xbdf940u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ede66u, 0); eax = r.eax; edx = r.edx; }   // BSP_VFS_ClearAliases
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    e.sw32(esp + 0x34u, ebx);
    e.sw32(esp + 0x38u, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ede7au); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ede7au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    esi = e.sr32(esp + 0x30u);
    { u32 A = esi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = e.sr32(esp + 0x2cu);
    if (zf) goto L_4ede98;
    ecx = ebp + 0x1u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ede95u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ede95u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4ede98:;
    edi = (u32)(edi + 0x918u);
    { u32 A = e.r32(edi), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4edeaa;
    eax = ebp;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_4edec2;
L_4edeaa:;
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4edeb5;
    eax = 0x1u;
    goto L_4edec2;
L_4edeb5:;
    edx = e.r32(edi + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edebfu); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edebfu, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_4edec2:;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4edede;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = ebp + 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4eded7u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4eded7u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ededeu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ededeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4edede:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4ee174;
    ecx = esp + 0x98u;
    { e.retslot(esp - 4, 0x4edef2u); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4edef2u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    e.sw32(esp + 0x570u, 0xau);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4edf0bu); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4edf0bu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    ebp = 0u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edf1bu); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edf1bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    eax = esp + 0x70u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x9cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4edf2cu); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4edf2cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xce9b30u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x4cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x574u, 0xbu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edf45u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edf45u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x70u;
    e.sw8(esp + 0x56cu, 0xdu);
    { e.retslot(esp - 4, 0x4edf56u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4edf56u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x38u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edf66u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edf66u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x56cu, 0xeu);
    { e.retslot(esp - 4, 0x4edf75u); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4edf75u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x34u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x56cu, 0xdu);
    { e.retslot(esp - 4, 0x4edf8bu); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4edf8bu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4ee14c;
    edi = 0x1u;
L_4edf98:;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x60u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edfa7u); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edfa7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    { u32 V = 0xce49b8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    e.sw8(esp + 0x574u, 0xfu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edfc2u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edfc2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x56cu, 0x10u);
    { e.retslot(esp - 4, 0x4edfd1u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4edfd1u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    edx = eax + 0x1u;
    edi = edi;
L_4edfe0:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4edfe0; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4edff7u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4edff7u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4ee011;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ee00eu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ee00eu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4ee011:;
    ecx = esp + 0x34u;
    e.sw8(esp + 0x56cu, 0x12u);
    { e.retslot(esp - 4, 0x4ee022u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee022u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u32 V = 0xce9b28u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x88u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x64u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ee038u); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ee038u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = eax;
    e.sw8(esp + 0x56cu, 0x13u);
    { e.retslot(esp - 4, 0x4ee047u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee047u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    esi = eax;
    e.sw32(esp + 0x1cu, ebp);
    e.sw32(esp + 0x20u, ebp);
    edx = eax + 0x1u;
L_4ee054:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4ee054; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ee06bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ee06bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x20u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4ee085;
    ecx = e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ee082u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ee082u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4ee085:;
    ecx = esp + 0x84u;
    e.sw8(esp + 0x56cu, 0x15u);
    { e.retslot(esp - 4, 0x4ee099u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee099u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = e.r32(0x109ceecu);
    edx = esp + 0x1cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x28u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ee0aeu); CallRet r = e.call(0xbdf590u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ee0aeu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_VFS_AddAlias
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x56cu, 0x12u);
    if (zf) goto L_4ee0d5;
    eax = e.sr32(esp + 0x1cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ee0ceu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ee0ceu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ee0d5u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ee0d5u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4ee0d5:;
    ecx = e.sr32(esp + 0x28u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x56cu, 0xfu);
    if (zf) goto L_4ee0fc;
    eax = e.sr32(esp + 0x24u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ee0f5u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ee0f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ee0fcu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ee0fcu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4ee0fc:;
    ecx = esp + 0x5cu;
    e.sw8(esp + 0x56cu, 0xdu);
    { e.retslot(esp - 4, 0x4ee10du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee10du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x50u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ee11fu); CallRet r = e.call(0xb67720u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ee11fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByIndex
    ecx = eax;
    e.sw8(esp + 0x56cu, 0xeu);
    { e.retslot(esp - 4, 0x4ee12eu); CallRet r = e.call(0xb65fb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee12eu, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_IsNil
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = esp + 0x34u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((zf) ? 1 : 0);
    e.sw8(esp + 0x56cu, 0xdu);
    { e.retslot(esp - 4, 0x4ee144u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee144u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4edf98; }
L_4ee14c:;
    ecx = esp + 0x48u;
    e.sw8(esp + 0x56cu, 0xau);
    { e.retslot(esp - 4, 0x4ee15du); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee15du, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x98u;
    e.sw32(esp + 0x56cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x4ee174u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee174u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
L_4ee174:;
    ecx = e.r32(0xf8c210u);
    { e.retslot(esp - 4, 0x4ee17fu); CallRet r = e.call(0xad60d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ee17fu, 0); eax = r.eax; edx = r.edx; }   // BSP_FoliageSystem_RefreshBushTextures
    ecx = e.sr32(esp + 0x564u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4e9f80 BSP_SceneWaterMine_Instantiate: 85 lenh exe, ret 0x10
template <int PC, class E> CallRet l_4e9f80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc67c98u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x24u);
    { u32 V = 0xce4780u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    ebp = edx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e9faau); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e9faau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    edx = e.r32(eax + 0xcu);
    ecx = esp + 0x24u;
    { e.retslot(esp - 4, 0x4e9fb6u); CallRet r = e.call(0x6eafe0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4e9fb6u, 0); eax = r.eax; edx = r.edx; }   // BSP_BulletClass_AcquireAndFinalise
    esi = e.r32(eax);
    { u32 V = 0xce5804u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x18u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e9fccu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e9fccu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    ecx = e.sr32(esp + 0x20u);
    eax = e.r32(eax + 0xcu);
    edx = e.r32(esi);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edi = ecx + 0x20u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x30u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edx + 0x20u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x4e9fedu); CallRet r = e.call(eax, ecx, A, 7, RET_EAX, edx); e.popchk(0x4e9fedu, 7); eax = r.eax; edx = r.edx; esp += 28; }   // 
    esi = e.r32(eax + 0xccu);
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x14u, 0xffffffffu);
    if (zf) goto L_4ea023;
    edi = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ea00fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4ea00fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ea01b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4ea01bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ea01bu, 0); eax = r.eax; edx = r.edx; }   // 
L_4ea01b:;
    e.sw32(esp + 0x24u, 0x0u);
L_4ea023:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = esi + 0x154u;
    if (zf) goto L_4ea03f;
    eax = ebp;
    edx = eax + 0x1u;
L_4ea032:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_4ea032; }
    eax = (u32)(eax - edx);
    goto L_4ea041;
L_4ea03f:;
    eax = 0u;
L_4ea041:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ea04bu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ea04bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4ea05f;
    ecx = e.r32(edi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ea05cu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ea05cu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4ea05f:;
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x4b9ff0 BSP_RenderAliasIterator_Next: 16 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4b9ff0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4b9ffd;
    { e.retslot(esp - 4, 0x4b9ffdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4b9ffdu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4b9ffd:;
    eax = e.r32(esi);
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(e.r32(eax + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ba00c;
    { e.retslot(esp - 4, 0x4ba00cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ba00cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4ba00c:;
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx);
    e.w32(esi + 0x4u, eax);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x41ef90 BSP_TerrainGridLayer_Serialize: 110 lenh exe, ret 0x4
template <int PC, class E> CallRet l_41ef90(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5e258u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    e.sw32(esp + 0x10u, 0x0u);
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41efc9u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x41efc9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0xcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_41efe7;
    ecx = e.sr32(esp + 0x8u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce38d0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41efe4u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x41efe4u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_41efe7:;
    edi = e.sr32(esp + 0x20u);
    ecx = e.r32(edi);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x64u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f003u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f003u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_41f02a;
    eax = e.sr32(esp + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41f023u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x41f023u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41f02au); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x41f02au, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_41f02a:;
    ecx = e.r32(edi);
    s0 = ld(e.rf(esi + 0x4u));
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x58u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f03cu); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f03cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(edi);
    eax = e.r32(ecx);
    edx = e.r32(esi + 0x8u);
    eax = e.r32(eax + 0x54u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f04bu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f04bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    s0 = ld(e.rf(esi + 0xcu));
    ecx = e.r32(edi);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x58u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f05du); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f05du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(edi);
    s0 = ld(e.rf(esi + 0x10u));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x58u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f06fu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f06fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(edi);
    s0 = ld(e.rf(esi + 0x14u));
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x58u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f081u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f081u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(esi + 0x1cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(edi);
    if (zf) goto L_41f091;
    ecx = e.r32(esi + 0x20u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_41f096;
L_41f091:;
    { e.retslot(esp - 4, 0x41f096u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x41f096u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_41f096:;
    eax = e.r32(esi + 0x8u);
    edx = e.r32(edi);
    edx = e.r32(edx + 0x28u);
    ecx = eax;
    ecx = ecx * eax;
    eax = e.r32(esi + 0x1cu);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41f0aeu); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0x41f0aeu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7dafd0 BSP_PlaneFlightController_ApplyForceAtPoint: 181 lenh exe, ret 0x14
template <int PC, class E> CallRet l_7dafd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x18u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dafea;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dafeau); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dafeau, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7dafea:;
    edx = e.sr32(esp + 0x24u);
    eax = edi + 0xccu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x10u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7db000u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7db000u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    edx = e.sr32(esp + 0x28u);
    eax = esp + 0x8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7db012u); CallRet r = e.call(0x4f9b30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7db012u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_Cross
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x24u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7db069;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x24u, st32(s0));
    goto L_7db074;
L_7db069:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
L_7db074:;
    s0 = ld(e.srf(esp + 0x24u));
    s1 = e.r64f(0xcf3f30u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db0b0;
    eax = e.r32(esi + 0x8u);
    x0 = X{{e.r32(eax + 0x674u), 0u, 0u, 0u}};
    eax = (u32)(eax + 0x674u);
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
L_7db0b0:;
    ecx = esp + 0x8u;
    { e.retslot(esp - 4, 0x7db0b9u); CallRet r = e.call(0x42b260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7db0b9u, 0); eax = r.eax; edx = r.edx; }   // BSP_Geometry_NormalizeVectorWithFloor
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s1 = 0.0;
    s2 = ld(e.srf(esp + 0x24u));
    { double A = s2, B = s1; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s1 = s2;
    s2 = ld(e.srf(esp + 0x30u));
    s3 = ld(e.rf(esi + 0x24u));
    e.swf(esp + 0x24u, st32(s3));
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s1;
    s5 = ld(e.srf(esp + 0x34u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    if (cf) goto L_7db103;
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db118;
    s5 = s2;
    s1 = xmul<PC>(s1, s5);
    { double T = s4; s4 = s1; s1 = T; }
    s3 = xadd<PC>(s3, s4);
    e.wf(esi + 0x24u, st32(s3));
    goto L_7db122;
L_7db103:;
    { double T = s5; s5 = s3; s3 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s4 = s5;
    if ((cf||zf)) goto L_7db11e;
    s5 = s2;
    s1 = xmul<PC>(s1, s5);
    s1 = xadd<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.wf(esi + 0x24u, st32(s3));
    goto L_7db122;
L_7db118:;
    s1 = s4;
    goto L_7db122;
L_7db11e:;
    s1 = s4;
    s1 = s3;
L_7db122:;
    s3 = ld(e.srf(esp + 0xcu));
    s3 = xmul<PC>(s3, s0);
    e.swf(esp + 0x24u, st32(s3));
    s3 = 0.0;
    s4 = ld(e.srf(esp + 0x24u));
    { double A = s4, B = s3; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s3 = s4;
    s4 = ld(e.rf(esi + 0x28u));
    e.swf(esp + 0x34u, st32(s4));
    s4 = ld(e.srf(esp + 0x34u));
    s5 = s3;
    s5 = xmul<PC>(s5, s1);
    if (cf) goto L_7db156;
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db169;
    s5 = s2;
    s3 = xmul<PC>(s3, s5);
    s3 = xadd<PC>(s3, s4);
    e.wf(esi + 0x28u, st32(s3));
    goto L_7db16d;
L_7db156:;
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s4 = s5;
    if ((cf||zf)) goto L_7db169;
    s5 = s2;
    s3 = xmul<PC>(s3, s5);
    s3 = xadd<PC>(s3, s4);
    e.wf(esi + 0x28u, st32(s3));
    goto L_7db16d;
L_7db169:;
    s3 = s4;
L_7db16d:;
    s3 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s2));
    s2 = 0.0;
    s3 = ld(e.srf(esp + 0x24u));
    { double A = s3, B = s2; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s2 = s3;
    s3 = ld(e.rf(esi + 0x2cu));
    e.swf(esp + 0x34u, st32(s3));
    s3 = ld(e.srf(esp + 0x34u));
    s4 = s2;
    s1 = xmul<PC>(s1, s4);
    if (cf) goto L_7db1a9;
    { double T = s3; s3 = s1; s1 = T; }
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db1be;
    s0 = xmul<PC>(s0, s2);
    edi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, s1);
    e.wf(esi + 0x2cu, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_7db1a9:;
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s3;
    if ((cf||zf)) goto L_7db1be;
    s0 = xmul<PC>(s0, s2);
    edi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, s1);
    e.wf(esi + 0x2cu, st32(s0));
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_7db1be:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0x503510 BSP_FrontEndPreview_Draw: 701 lenh exe, ret 0x0
template <int PC, class E> CallRet l_503510(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc68f5cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    x0 = X{{e.r32(0xe084f8u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x1f4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebp = 0u;
    { u32 A = e.r32(esi + 0x90u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x7cu, x0.u[0]);
    if (zf) goto L_504110;
    { u8 A = e.r8(esi + 0x4ccu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    if (zf) goto L_503568;
    x1 = X{{e.r32(0xceb4d4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x38u, x1.u[0]);
    goto L_50356e;
L_503568:;
    e.sw32(esp + 0x38u, x0.u[0]);
L_50356e:;
    x1 = X{{e.r32(esi + 0x7cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xmul<PC>(s0, e.r64f(0xceb5b0u));
    esp = (u32)(esp - 0xcu);
    s1 = ld(e.srf(esp + 0x44u));
    eax = esp;
    s2 = s1;
    e.sw32(esp + 0x9cu, x0.u[0]);
    s0 = xadd<PC>(s0, s2);
    e.sw32(esp + 0xa4u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.sw32(esp + 0x58u, x1.u[0]);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.swf(esp + 0x44u, st32(s1));
    edx = esp + 0x40u;
    ecx = esp + 0x5cu;
    s0 = xadd<PC>(s0, e.r64f(0xd7a258u));
    e.sw32(esp + 0x1cu, esp);
    e.swf(esp + 0xa0u, st32(s0));
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x0.u[0]);
    eax = e.r32(0xe188a8u);
    s0 = ld(e.rf(eax + 0x64cu));
    s0 = xdiv<PC>(s0, e.r64f(0xd7a2b0u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = -s0;
    e.swf(esp + 0x40u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503601u); CallRet r = e.call(0xb646e0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503601u, 0); edx = r.edx; eax = r.eax; }   // BSP_Matrix_BuildRotationY
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf4u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x50360eu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x50360eu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    ecx = esp + 0xf0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xe4u;
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    e.sw32(esp + 0x44u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503656u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503656u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x1cu, st32(s0));
    edx = esp + 0x4cu;
    s0 = ld(e.rf(eax + 0x4u));
    ecx = esp + 0x150u;
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    eax = esp + 0x9cu;
    e.swf(esp + 0x28u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x30u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x58u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x5036d1u); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0x5036d1u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    ecx = e.r32(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5036dau); CallRet r = e.call(0xb71490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5036dau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewMatrix
    s0 = ld(e.rf(0xceb5a8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x10u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5036ecu); CallRet r = e.call(0xb6fbb0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5036ecu, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetFieldOfView
    s0 = 1.0;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    ecx = e.r32(esi + 0x10u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5036fau); CallRet r = e.call(0xb6fbf0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5036fau, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetNearPlane
    s0 = ld(e.rf(0xce3d64u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x10u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x50370cu); CallRet r = e.call(0xb6fc10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x50370cu, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetFarPlane
    eax = e.r32(esi + 0x574u);
    ecx = e.r32(esi + 0x4dcu);
    edi = e.r32(eax + 0x4cu);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(ecx + 0xf0u);
    ebx = e.r32(edx + 0x18u);
    if (!zf) goto L_503731;
    ecx = edi;
    { e.retslot(esp - 4, 0x503731u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503731u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_503731:;
    x0 = X{{e.r32(edi + 0x120u), 0u, 0u, 0u}};
    x1 = X{{e.r32(edi + 0x124u), 0u, 0u, 0u}};
    x2 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = ebx;
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x2cu, x2.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    { e.retslot(esp - 4, 0x503770u); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503770u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xa0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503782u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503782u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    ecx = e.r32(esi + 0x578u);
    edx = e.r32(esi + 0x4dcu);
    edi = e.r32(ecx + 0x4cu);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    eax = e.r32(edx + 0xf0u);
    ebx = e.r32(eax + 0x18u);
    if (!zf) goto L_5037a7;
    ecx = edi;
    { e.retslot(esp - 4, 0x5037a7u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5037a7u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_5037a7:;
    x0 = X{{e.r32(edi + 0x120u), 0u, 0u, 0u}};
    x1 = X{{e.r32(edi + 0x124u), 0u, 0u, 0u}};
    x2 = X{{e.r32(edi + 0x128u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = ebx;
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x2cu, x2.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    { e.retslot(esp - 4, 0x5037e6u); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5037e6u, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xb0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5037f8u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5037f8u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.srf(esp + 0x9cu));
    s1 = ld(e.srf(esp + 0xa8u));
    x0 = X{{e.sr32(esp + 0x90u), 0u, 0u, 0u}};
    s2 = s1;
    ecx = e.r32(esi + 0x10u);
    s0 = xdiv<PC>(s0, s2);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x94u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x98u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x9cu, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0xa0u)), s0);
    e.swf(esp + 0xa0u, st32(s0));
    s0 = ld(e.srf(esp + 0xacu));
    s1 = ld(e.srf(esp + 0xb8u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xacu, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0xb0u)), s0);
    e.swf(esp + 0xb0u, st32(s0));
    s0 = ld(e.srf(esp + 0xacu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x9cu)));
    s1 = e.r64f(0xd7a280u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0xb0u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0xa0u)));
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    { e.retslot(esp - 4, 0x5038bdu); CallRet r = e.call(0xb70490u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5038bdu, 0); eax = r.eax; edx = r.edx; }   // BSP_Camera_GetViewProjectionMatrix
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x128u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5038cfu); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5038cfu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.srf(esp + 0x12cu));
    s0 = xdiv<PC>(s0, ld(e.srf(esp + 0x130u)));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    ecx = e.r32(esi + 0x10u);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x12cu, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x12cu));
    e.swf(esp + 0x2cu, st32(s0));
    { e.retslot(esp - 4, 0x503919u); CallRet r = e.call(0xb6fcf0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503919u, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetProjectionMatrix
    edx = eax;
    ecx = esp + 0x144u;
    { e.retslot(esp - 4, 0x503927u); CallRet r = e.call(0xb632d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503927u, 0); eax = r.eax; edx = r.edx; }   // BSP_Matrix4f_InvertGeneral
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xc0u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503939u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503939u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.srf(esp + 0xbcu));
    s1 = ld(e.srf(esp + 0xc8u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0xbcu, st32(s1));
    x2 = X{{e.sr32(esp + 0xbcu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xdiv<PC>(ld(e.srf(esp + 0xc0u)), s0);
    edx = esp + 0x50u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x188u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.sw32(esp + 0x94u, x2.u[0]);
    e.sw32(esp + 0x24u, esp);
    edx = esp + 0x24u;
    e.sw32(esp + 0x64u, x1.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x78u, x1.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x0.u[0]);
    e.sw32(esp + 0x84u, x0.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x8cu, x1.u[0]);
    e.sw32(esp + 0x90u, x0.u[0]);
    e.sw32(esp + 0x9cu, x0.u[0]);
    e.sw32(esp + 0xa0u, x1.u[0]);
    e.swf(esp + 0xd4u, st32(s0));
    x2 = X{{e.sr32(esp + 0xd4u), 0u, 0u, 0u}};
    e.w32(eax, x0.u[0]);
    e.w32(eax + 0x4u, x1.u[0]);
    e.w32(eax + 0x8u, x0.u[0]);
    ecx = e.r32(0xe188a8u);
    s0 = ld(e.rf(ecx + 0x64cu));
    ecx = esp + 0x158u;
    s0 = xdiv<PC>(s0, e.r64f(0xd7a2b0u));
    e.sw32(esp + 0x98u, x2.u[0]);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = -s0;
    e.swf(esp + 0x24u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x503a4eu); CallRet r = e.call(0xb646e0u, ecx, A, 5, RET_EAX, edx); e.popchk(0x503a4eu, 0); edx = r.edx; eax = r.eax; }   // BSP_Matrix_BuildRotationY
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xfcu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503a5bu); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x503a5bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.sw32(esp + 0xe8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.sw32(esp + 0xecu, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = esp + 0xf8u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14cu;
    e.sw32(esp + 0xf4u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xf0u;
    e.sw32(esp + 0xfcu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503ab2u); CallRet r = e.call(0xb62d10u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503ab2u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector4f_Transform
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(eax + 0xcu));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    ecx = esp + 0xa4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x44u)));
    edx = esp + 0x58u;
    ecx = esp + 0x1dcu;
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    e.swf(esp + 0x60u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x503b2du); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0x503b2du, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503b34u); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503b34u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    ecx = e.r32(esi + 0x10u);
    edx = esp + 0x184u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503b44u); CallRet r = e.call(0xb71490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x503b44u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewMatrix
    edi = 0u;
    goto L_503b50;
L_503b50:;
    ecx = e.r32(esi + 0x428u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503dbd;
    eax = e.r32(esi + 0x42cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_503dbd;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503b84;
    eax = e.r32(esi + 0x42cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_503b89;
L_503b84:;
    { e.retslot(esp - 4, 0x503b89u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503b89u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_503b89:;
    eax = e.r32(esi + 0x428u);
    ecx = e.r32(eax + edi * 4);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceb598u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503b9eu); CallRet r = e.call(0x4254b0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503b9eu, 0); edx = r.edx; }   // 
    ecx = e.r32(esi + 0x428u);
    esp = (u32)(esp + 0xcu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503bba;
    eax = e.r32(esi + 0x42cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_503bbf;
L_503bba:;
    { e.retslot(esp - 4, 0x503bbfu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503bbfu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_503bbf:;
    eax = e.r32(esi + 0x428u);
    ecx = e.r32(eax + edi * 4);
    edx = esp + 0x40u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503bd2u); CallRet r = e.call(0xb6e0a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x503bd2u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Node_CopyLocalPosition
    ecx = e.r32(esi + 0x428u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503beb;
    eax = e.r32(esi + 0x42cu);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_503bf0;
L_503beb:;
    { e.retslot(esp - 4, 0x503bf0u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503bf0u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_503bf0:;
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = e.r32(0xe188a8u);
    s0 = ld(e.rf(edx + 0x64cu));
    ecx = e.r32(esi + 0x428u);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, s0);
    ebx = e.r32(ecx + edi * 4);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    s0 = -s0;
    e.sw32(esp + 0x68u, x0.u[0]);
    e.swf(esp + 0x20u, st32(s0));
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.sw32(esp + 0x70u, x0.u[0]);
    e.sw32(esp + 0x74u, x0.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.sw32(esp + 0x80u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    e.sw32(esp + 0x84u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    edx = esp + 0x20u;
    ecx = esp + 0x1c4u;
    e.sw32(esp + 0x50u, x1.u[0]);
    e.sw32(esp + 0x64u, x1.u[0]);
    e.sw32(esp + 0x78u, x1.u[0]);
    e.sw32(esp + 0x88u, x0.u[0]);
    e.sw32(esp + 0x8cu, x1.u[0]);
    { e.retslot(esp - 4, 0x503caeu); CallRet r = e.call(0xb64780u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503caeu, 0); edx = r.edx; eax = r.eax; }   // BSP_Matrix_BuildRotationZ
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0xe4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0xe8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xecu, x0.u[0]);
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0xf0u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0xf4u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0xf8u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x18u), 0u, 0u, 0u}};
    ebp = e.r32(ebx);
    e.sw32(esp + 0xfcu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x100u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x104u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x24u), 0u, 0u, 0u}};
    e.sw32(esp + 0x108u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x110u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x114u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x34u), 0u, 0u, 0u}};
    e.sw32(esp + 0x118u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x11cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x3cu), 0u, 0u, 0u}};
    eax = esp + 0x50u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x148u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0xecu;
    e.sw32(esp + 0x128u, x0.u[0]);
    ebp = (u32)(ebp + 0x38u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503dabu); CallRet r = e.call(0x413920u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503dabu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Matrix_Multiply4x4
    edx = e.r32(ebp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503db3u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x503db3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = (u32)(edi + 0x1u);
    ebp = 0u;
    e.tick(); goto L_503b50;
L_503dbd:;
    eax = e.r32(0x109cf04u);
    ecx = e.r32(esi + 0x10u);
    ebx = e.r32(eax + 0x28u);
    edi = e.r32(eax + 0x24u);
    { e.retslot(esp - 4, 0x503dd0u); CallRet r = e.call(0xb6fde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503dd0u, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { e.retslot(esp - 4, 0x503dd7u); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503dd7u, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    { u32 A = edi, B = (u32)(e.r32(eax)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_503df3;
    ecx = e.r32(esi + 0x10u);
    { e.retslot(esp - 4, 0x503de3u); CallRet r = e.call(0xb6fde0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503de3u, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { e.retslot(esp - 4, 0x503deau); CallRet r = e.call(0xb1f740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503deau, 0); edx = r.edx; eax = r.eax; }   // BSP_Viewport_GetSize
    { u32 A = ebx, B = (u32)(e.r32(eax + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_50406b;
L_503df3:;
    ecx = e.r32(esi + 0x4b8u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503e0c;
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503e06u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x503e06u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0x4b8u, ebp);
L_503e0c:;
    ecx = esi;
    { e.retslot(esp - 4, 0x503e13u); CallRet r = e.call(0x502480u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x503e13u, 0); eax = r.eax; edx = r.edx; }   // BSP_TacticalLibraryPreview_SetupEnvironment
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x2 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3958u), 0u, 0u, 0u}};
    x3 = X{{e.r32(0xce69c8u), 0u, 0u, 0u}};
    ecx = e.r32(0xf8d39cu);
    e.sw32(esp + 0x78u, x0.u[0]);
    x0 = X{{e.r32(0xce7638u), 0u, 0u, 0u}};
    eax = esp + 0x50u;
    e.sw32(esp + 0x5cu, x0.u[0]);
    x0 = X{{e.r32(0xd7a2f0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x50u, x2.u[0]);
    x2 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x78u, 0x0u);
    e.sw32(esp + 0x64u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    e.sw32(esp + 0x6cu, x2.u[0]);
    e.sw32(esp + 0x5cu, x3.u[0]);
    e.sw32(esp + 0x68u, x0.u[0]);
    e.sw32(esp + 0x70u, x1.u[0]);
    e.sw32(esp + 0x74u, x2.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503e9cu); CallRet r = e.call(0xb0e9b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x503e9cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneRenderer_SetHdrParams
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503eb1u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503eb1u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503ecf;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceb588u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503eccu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503eccu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_503ecf:;
    ecx = e.r32(0xf8d39cu);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x210u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503ee6u); CallRet r = e.call(0xb0fd70u, ecx, A, 1, RET_EAX, edx); e.popchk(0x503ee6u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderResources_SetRemapTexture0
    ecx = e.sr32(esp + 0x14u);
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20cu, edi);
    if (zf) goto L_503f0f;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503f08u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503f08u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503f0fu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503f0fu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_503f0f:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503f24u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503f24u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503f42;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceb588u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503f3fu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503f3fu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_503f42:;
    ecx = e.r32(0xf8d39cu);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x210u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503f5du); CallRet r = e.call(0xb0fdc0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x503f5du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderResources_SetRemapTexture1
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20cu, edi);
    if (zf) goto L_503f83;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503f7cu); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503f7cu, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503f83u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503f83u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_503f83:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x503f98u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x503f98u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_503fb6;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceb588u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503fb3u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503fb3u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_503fb6:;
    ecx = e.r32(0xf8d39cu);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x210u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x503fd1u); CallRet r = e.call(0xb0fe10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x503fd1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderResources_SetRemapTexture2
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20cu, edi);
    if (zf) goto L_503ff7;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503ff0u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503ff0u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x503ff7u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x503ff7u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_503ff7:;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xfu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebp);
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x50400cu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x50400cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_50402a;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xceb588u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x504027u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x504027u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_50402a:;
    ecx = e.r32(0xf8d39cu);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x210u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x504045u); CallRet r = e.call(0xb0fe60u, ecx, A, 1, RET_EAX, edx); e.popchk(0x504045u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_RenderResources_SetRemapTexture3
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20cu, edi);
    if (zf) goto L_50406b;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x504064u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x504064u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x50406bu); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x50406bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_50406b:;
    eax = e.r32(0x109cf04u);
    s0 = ld(e.rf(eax + 0x10u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x10u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x50407fu); CallRet r = e.call(0xb6fbd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x50407fu, 1); edx = r.edx; esp += 4; }   // BSP_Camera_SetAspectRatio
    eax = e.r32(0x109cf04u);
    ecx = e.r32(eax + 0x28u);
    edx = e.r32(eax + 0x24u);
    eax = esp + 0xccu;
    e.sw32(esp + 0xd0u, ecx);
    ecx = e.r32(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xd0u, edx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5040a8u); CallRet r = e.call(0xb6fde0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5040a8u, 0); edx = r.edx; eax = r.eax; }   // BSP_Camera_GetViewport
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5040afu); CallRet r = e.call(0xb1f940u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5040afu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Viewport_SetDimensions
    ecx = e.r32(esi + 0xcu);
    { e.retslot(esp - 4, 0x5040b7u); CallRet r = e.call(0xb72110u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5040b7u, 0); edx = r.edx; eax = r.eax; }   // BSP_Scene_GetLightingOwner
    ecx = e.r32(eax + 0x1cu);
    edi = e.r32(ecx);
    eax = (u32)(eax + 0x18u);
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_5040c8;
    { e.retslot(esp - 4, 0x5040c8u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x5040c8u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_5040c8:;
    edx = e.r32(esi + 0x10u);
    ecx = e.r32(edi + 0x8u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5040d4u); CallRet r = e.call(0xb7aab0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5040d4u, 0); edx = r.edx; eax = r.eax; }   // BSP_Light_GetShadowMapOwner
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5040dbu); CallRet r = e.call(0xa8f3b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x5040dbu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShadowMap_UpdateViewFromCamera
    ecx = e.r32(esi + 0x4b8u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5040fd;
    eax = e.r32(0xe188a8u);
    s0 = ld(e.rf(eax + 0x64cu));
    edx = e.r32(esi + 0x10u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5040fdu); CallRet r = e.call(0x78cff0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5040fdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Environment_ApplyToCamera
L_5040fd:;
    eax = e.r32(esi + 0x10u);
    ecx = e.r32(esi + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8d39cu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x504110u); CallRet r = e.call(0xb101c0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x504110u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_SceneRenderer_SubmitSceneRender
L_504110:;
    ecx = e.sr32(esp + 0x204u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x200u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6fcd20 BSP_DepthChargeProjectile_AdvanceInWater: 234 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6fcd20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = ld(e.rf(esi + 0x468u));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = -s0;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x318u)));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.rf(esi + 0x31cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x320u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xsub<PC>(s0, e.r64f(0xcf9058u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x318u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.wf(esi + 0x318u, st32(s0));
    s0 = ld(e.rf(esi + 0x31cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.wf(esi + 0x31cu, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x320u)));
    e.wf(esi + 0x320u, st32(s0));
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6fd0b8;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fcddd;
    { e.retslot(esp - 4, 0x6fcdddu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fcdddu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fcddd:;
    x0 = X{{e.r32(0xcfbc84u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x100u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fd0b8;
    ecx = e.r32(esi + 0x30u);
    ebp = e.r32(ecx + 0x7cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6fcf96;
    ebx = esi + 0xfcu;
    goto L_6fce10;
L_6fce10:;
    edi = e.r32(ebp + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fce23;
    ecx = edi;
    { e.retslot(esp - 4, 0x6fce23u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fce23u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fce23:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fce33;
    ecx = esi;
    { e.retslot(esp - 4, 0x6fce33u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fce33u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fce33:;
    s0 = ld(e.rf(ebx));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0xfcu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ebx + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x100u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(edi + 0x104u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(0xcfbc80u));
    s1 = ld(e.srf(esp + 0x40u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_6fcf8b;
    { u8 A = e.r8(edi + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fceb5;
    ecx = edi;
    { e.retslot(esp - 4, 0x6fce9du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fce9du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = edi + 0xccu;
    ecx = edi + 0x110u;
    e.w8(edi + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x6fceb5u); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fceb5u, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_6fceb5:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fcec5;
    ecx = esi;
    { e.retslot(esp - 4, 0x6fcec5u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fcec5u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fcec5:;
    edx = edi + 0x110u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x34u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6fced8u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6fced8u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    edi = e.r32(edi + 0x538u);
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    s0 = ld(e.rf(edi + 0xa4u));
    s1 = e.r64f(0xd7a280u);
    e.sw32(esp + 0x10u, x0.u[0]);
    ecx = e.sr32(esp + 0x10u);
    s0 = xmul<PC>(s0, s1);
    x0 = X{{e.sr32(esp + 0x34u), 0u, 0u, 0u}};
    { double T = s1; s1 = s0; s0 = T; }
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x1cu, x0.u[0]);
    edx = e.sr32(esp + 0x1cu);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x24u, ecx);
    s1 = xsub<PC>(ld(e.srf(esp + 0x24u)), s1);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x28u, edx);
    e.sw32(esp + 0x20u, x0.u[0]);
    eax = e.sr32(esp + 0x20u);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    eax = (u32)(eax & 0x7fffffffu);
    s2 = ld(e.rf(edi + 0xa8u));
    e.sw32(esp + 0x2cu, eax);
    s2 = xmul<PC>(s2, s0);
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(edi + 0xa0u));
    s0 = xmul<PC>(s0, s1);
    s0 = xsub<PC>(ld(e.srf(esp + 0x2cu)), s0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.rf(0xce38b8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fcf8b;
    x0 = X{{e.r32(0xce38b8u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x28u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fcf8b;
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x2cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_6fcfd8;
L_6fcf8b:;
    ebp = e.r32(ebp + 0x4u);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_6fce10; }
L_6fcf96:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fcfa6;
    ecx = esi;
    { e.retslot(esp - 4, 0x6fcfa6u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fcfa6u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fcfa6:;
    x0 = X{{e.r32(esi + 0x470u), 0u, 0u, 0u}};
    s0 = ld(e.rf(esi + 0x100u));
    e.sw32(esp + 0x40u, x0.u[0]);
    ecx = e.sr32(esp + 0x40u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x40u, ecx);
    s1 = ld(e.srf(esp + 0x40u));
    s1 = -s1;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_6fd0b8;
L_6fcfd8:;
    eax = e.r32(esi + 0x314u);
    s0 = ld(e.rf(eax + 0xb8u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.rf(eax + 0xb4u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6fcffeu); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x6fcffeu, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x40u, st32(s0));
    ebp = e.r32(esi + 0x3d8u);
    if (!zf) goto L_6fd018;
    ecx = esi;
    { e.retslot(esp - 4, 0x6fd018u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fd018u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fd018:;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(esi + 0x314u);
    edi = esi + 0xfcu;
    edx = (u32)(edx + 0x70u);
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6fd037u); CallRet r = e.call(0x84bad0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x6fd037u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Explosion_ApplyRadialDamage
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fd047;
    ecx = esi;
    { e.retslot(esp - 4, 0x6fd047u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fd047u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fd047:;
    s0 = ld(e.rf(edi));
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.wf(eax, st32(s0));
    esp = (u32)(esp - 0xcu);
    s0 = ld(e.rf(edi + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    e.wf(eax + 0x8u, st32(s0));
    eax = esp;
    s0 = ld(e.rf(esi + 0x370u));
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(esi + 0x374u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x378u));
    e.wf(eax + 0x8u, st32(s0));
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x19f0u);
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6fd091u); CallRet r = e.call(0x78d1b0u, ecx, A, 7, RET_EAX, edx); e.popchk(0x6fd091u, 7); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_GameWorld_BisectWaterCrossing
    e.w8(esi + 0xc8u, 0x1u);
    e.w8(esi + 0x10cu, 0x0u);
    s0 = ld(e.rf(eax));
    e.wf(edi, st32(s0));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x4u));
    ecx = esi;
    e.wf(edi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(edi + 0x8u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd0b8u); CallRet r = e.call(0x926d90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd0b8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_Kill
L_6fd0b8:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x2cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4c9ec0 BSP_Scene_EnsureDefaultLighting: 165 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c9ec0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc654f0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x58u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    e.sw32(esp + 0xcu, ebx);
    ecx = e.r32(esi + 0x19ecu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0x4c9eefu); CallRet r = e.call(0xb72110u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9eefu, 0); edx = r.edx; eax = r.eax; }   // BSP_Scene_GetLightingOwner
    ebp = eax;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c9f92;
    { u32 V = 0x3cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9f00u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9f00u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    edi = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, ebp);
    if (zf) goto L_4c9f3d;
    { u32 V = 0xce76acu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9f1fu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x4c9f1fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    eax = esp + 0x18u;
    ebx = 0x1u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x74u, 0x1u);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9f39u); CallRet r = e.call(0xb83c50u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9f39u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneResource_Construct
    edi = eax;
    goto L_4c9f3f;
L_4c9f3d:;
    edi = 0u;
L_4c9f3f:;
    { u8 A = (u8)ebx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebp = edi;
    e.sw32(esp + 0x70u, 0xffffffffu);
    if (zf) goto L_4c9f70;
    ecx = e.sr32(esp + 0x1cu);
    ebx = (u32)(ebx & 0xfffffffeu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4c9f70;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9f69u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9f69u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c9f70u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c9f70u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4c9f70:;
    ecx = e.r32(esi + 0x19ecu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9f7cu); CallRet r = e.call(0xb723f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9f7cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Scene_SetSceneResource
    ecx = edi + 0x4u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9f86u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9f86u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c9f92;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x4c9f92u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9f92u, 0); eax = r.eax; edx = r.edx; }   // 
L_4c9f92:;
    { u32 A = e.r32(esi + 0x19f4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4c9fd1;
    { u32 V = 0x98u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9fa5u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9fa5u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x14u, eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, 0x3u);
    if (zf) goto L_4c9fc1;
    ecx = eax;
    { e.retslot(esp - 4, 0x4c9fbfu); CallRet r = e.call(0xb7c290u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9fbfu, 0); eax = r.eax; edx = r.edx; }   // BSP_AmbientLight_Construct
    goto L_4c9fc3;
L_4c9fc1:;
    eax = 0u;
L_4c9fc3:;
    e.sw32(esp + 0x70u, 0xffffffffu);
    e.w32(esi + 0x19f4u, eax);
L_4c9fd1:;
    ecx = e.r32(esi + 0x19f4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4c9fdfu); CallRet r = e.call(0xb825d0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4c9fdfu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SceneResource_SetAmbientLight
    { u32 A = e.r32(esi + 0x19f8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ca060;
    ecx = 0x1ecu;
    { e.retslot(esp - 4, 0x4c9ff2u); CallRet r = e.call(0xb7bd40u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4c9ff2u, 0); eax = r.eax; edx = r.edx; }   // BSP_DirectionalLightPool_AllocateStaticSlot
    edi = eax;
    e.sw32(esp + 0x14u, edi);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x70u, 0x4u);
    if (zf) goto L_4ca02c;
    { u32 V = 0xce7694u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ca012u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x4ca012u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = esp + 0x20u;
    ebx = (u32)(ebx | 0x2u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw8(esp + 0x74u, 0x5u);
    e.sw32(esp + 0x14u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ca02au); CallRet r = e.call(0xb7c6b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4ca02au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DirectionalLight_Construct
    goto L_4ca02e;
L_4ca02c:;
    eax = 0u;
L_4ca02e:;
    { u8 A = (u8)ebx, B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.w32(esi + 0x19f8u, eax);
    e.sw32(esp + 0x70u, 0xffffffffu);
    if (zf) goto L_4ca060;
    ecx = e.sr32(esp + 0x24u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4ca060;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ca059u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ca059u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4ca060u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4ca060u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_4ca060:;
    x0 = X{{0u, 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = e.r32(esi + 0x19f8u);
    e.sw32(esp + 0x28u, x1.u[0]);
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    e.sw32(esp + 0x34u, x0.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x1.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x0.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x1.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x0.u[0]);
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.sw32(esp + 0x60u, x0.u[0]);
    e.sw32(esp + 0x64u, x1.u[0]);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x38u);
    edx = esp + 0x28u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ca0ddu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x4ca0ddu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x5fcu);
    edx = e.r32(esi + 0x19f8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x19f4u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ca0f5u); CallRet r = e.call(0x4bacd0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4ca0f5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Lighting_ApplyConfiguration
    ecx = e.r32(esi + 0x19f8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ca105u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ca105u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x68u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7db680 BSP_PlaneFlight_CoreLaw: 1214 lenh exe, ret 0x10
template <int PC, class E> CallRet l_7db680(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x48u);
    s0 = ld(e.srf(esp + 0x4cu));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7db695u); CallRet r = e.call(0x7d81b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7db695u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PlaneFlight_TickContactTimers
    ecx = esi;
    { e.retslot(esp - 4, 0x7db69cu); CallRet r = e.call(0x7d9c10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7db69cu, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneFlightController_RefreshBodyFrame
    s0 = ld(e.srf(esp + 0x58u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7db6abu); CallRet r = e.call(0x7da710u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7db6abu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_PlaneFlight_ControlRateLaw
    ecx = e.r32(esi + 0x10u);
    ebx = esi + 0x3cu;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebp = esi + 0x18u;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7db6bbu); CallRet r = e.call(0x7d7c00u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7db6bbu, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_PlaneDynamics_BeginStep
    ecx = e.r32(esi + 0x8u);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(ecx + 0x904u));
    x0 = X{{0u, 0u, 0u, 0u}};
    edx = ecx + 0x9e4u;
    e.sw32(esp + 0x3cu, edx);
    edx = e.r32(esi + 0xfcu);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0xfu, (u8)eax);
    eax = ecx + 0xbb0u;
    e.sw32(esp + 0x38u, eax);
    if (!zf) goto L_7db744;
    x1 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_7dc696;
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7db744;
    s0 = ld(e.rf(ecx + 0xbfcu));
    ecx = e.r32(esi + 0xcu);
    s0 = xsub<PC>(s0, ld(e.rf(ecx + 0x1fcu)));
    eax = e.r32(esi + 0x10u);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(eax + 0x98u, x0.u[0]);
    s0 = -s0;
    e.w32(eax + 0x9cu, x1.u[0]);
    e.swf(esp + 0x2cu, st32(s0));
    e.w32(eax + 0xa0u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x2cu));
    e.wf(eax + 0x94u, st32(s0));
L_7db744:;
    edx = e.r32(esi + 0x8u);
    x0 = X{{e.r32(edx + 0xbbcu), 0u, 0u, 0u}};
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0xcu);
    ecx = esi;
    e.sw32(esp + 0x24u, x0.u[0]);
    { e.retslot(esp - 4, 0x7db760u); CallRet r = e.call(0x7d99c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7db760u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneFlight_ForwardSpeed
    s0 = xdiv<PC>(s0, ld(e.rf(edi + 0x184u)));
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a238u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x14u, st32(s0));
    if ((cf||zf)) goto L_7db80d;
    ecx = (u32)e.r8(esi + 0x5u);
    eax = e.r32(esi + 0x8u);
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x4u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0xc64u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x3cu, st32(s0));
    ecx = edi;
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7db7abu); CallRet r = e.call(0x7d9050u, ecx, A, 3, RET_ST0, edx); e.popchk(0x7db7abu, 3); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 12; }   // BSP_PlaneFlight_ThrustAccel
    { u8 A = e.r8(0xe0c978u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x1cu, st32(s0));
    eax = e.r32(esi + 0x8u);
    s0 = ld(e.rf(eax + 0xcc8u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s0));
    if (zf) goto L_7db7e6;
    ecx = e.r32(0xf88c30u);
    { u32 A = e.r32(ecx + 0xd0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7db7e6;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x6u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7db7e0u); CallRet r = e.call(0x8e6430u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7db7e0u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameplayModifiers_ProductForUnit
    e.swf(esp + 0x18u, st32(s0));
    goto L_7db7f4;
L_7db7e6:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
L_7db7f4:;
    s0 = ld(e.srf(esp + 0x18u));
    eax = e.r32(esi + 0x10u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x24u)));
    e.wf(eax + 0x24u, st32(s0));
L_7db80d:;
    ecx = e.r32(esi + 0x8u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7db82f;
    { e.retslot(esp - 4, 0x7db819u); CallRet r = e.call(0x7bbc50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7db819u, 0); eax = r.eax; edx = r.edx; }   // BSP_Plane_IsGroundedOnOwnedSite
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7db82f;
    x0 = X{{e.r32(0xce3854u), 0u, 0u, 0u}};
    e.w32(esi + 0x90u, x0.u[0]);
    goto L_7db875;
L_7db82f:;
    x0 = X{{e.r32(esi + 0x90u), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3854u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x1cu, x0.u[0]);
    if ((cf||zf)) goto L_7db854;
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x5cu)));
    goto L_7db86f;
L_7db854:;
    x1 = X{{e.r32(0xce6630u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db875;
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = xmul<PC>(s0, e.r64f(0xd7a2b0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x1cu)));
L_7db86f:;
    e.wf(esi + 0x90u, st32(s0));
L_7db875:;
    x0 = X{{e.r32(esi + 0x44u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db88b;
    e.sw32(esp + 0x1cu, x0.u[0]);
    goto L_7db89d;
L_7db88b:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x1cu, x1.u[0]);
L_7db89d:;
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = e.r64f(0xd7a3a0u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db8b1;
    s0 = 0.0;
    goto L_7db8b9;
L_7db8b1:;
    s0 = ld(e.rf(esi + 0x40u));
    s0 = -s0;
    s0 = xdiv<PC>(s0, ld(e.rf(esi + 0x44u)));
L_7db8b9:;
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xdiv<PC>(s0, ld(e.rf(0xf8732cu)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x9cu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = 1.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = 1.0;
    if ((cf||zf)) goto L_7db8eb;
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    goto L_7db8f1;
L_7db8eb:;
    s0 = s2;
    s2 = s0;
    { double T = s2; s2 = s0; s0 = T; }
L_7db8f1:;
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x28u)));
    x1 = X{{e.r32(0xce3958u), 0u, 0u, 0u}};
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.srf(esp + 0x30u));
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = ld(e.rf(0xce7d7cu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db95b;
    x0 = X{{e.r32(0xce7d7cu), 0u, 0u, 0u}};
L_7db927:;
    e.sw32(esp + 0x1cu, x0.u[0]);
L_7db92d:;
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, ld(e.rf(0xf873fcu)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(esi + 0x90u));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = ld(e.srf(esp + 0x18u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7db96e;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    goto L_7db974;
L_7db95b:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_7db927; }
    e.sw32(esp + 0x1cu, x1.u[0]);
    e.tick(); goto L_7db92d;
L_7db96e:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
L_7db974:;
    eax = e.r32(esi + 0x10u);
    e.sw32(esp + 0x1cu, x0.u[0]);
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, e.r64f(0xcf9058u));
    esp = (u32)(esp - 0x14u);
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x20u)));
    e.wf(eax + 0x20u, st32(s1));
    edi = e.r32(esi + 0x10u);
    s1 = ld(e.rf(edi + 0x2cu));
    edx = e.r32(esi + 0x8u);
    e.sw64f(esp + 0x44u, s1);
    s1 = ld(e.rf(edx + 0xc3cu));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(0xf87348u));
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(0xf87344u));
    e.swf(esp + 0x8u, st32(s1));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7db9c9u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7db9c9u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s1 = ld(e.rf(0xf873fcu));
    s1 = xmul<PC>(s1, e.r64f(0xcf9058u));
    s0 = xmul<PC>(s0, s1);
    s0 = xsub<PC>(e.sr64f(esp + 0x30u), s0);
    e.wf(edi + 0x2cu, st32(s0));
    { u8 A = e.r8(esi + 0x94u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7dba32;
    edi = e.r32(esi + 0x10u);
    s0 = ld(e.rf(edi + 0x2cu));
    eax = e.r32(esi + 0x8u);
    e.sw64f(esp + 0x30u, s0);
    esp = (u32)(esp - 0x14u);
    s0 = ld(e.rf(eax + 0xc3cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce3854u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xcf87c8u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = 1.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dba25u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dba25u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, e.r64f(0xcf9058u));
    s0 = xsub<PC>(e.sr64f(esp + 0x30u), s0);
    e.wf(edi + 0x2cu, st32(s0));
L_7dba32:;
    s0 = ld(e.rf(ebp));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(ebp + 0x4u));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.rf(ebp + 0x8u));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = ld(e.srf(esp + 0x50u));
    s2 = ld(e.srf(esp + 0x54u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x30u, st32(s0));
    s0 = e.r64f(0xce3820u);
    s1 = ld(e.srf(esp + 0x30u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7dbc61;
    s0 = std::sqrt(s0);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x18u, st32(s0));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a23cu)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dbd37;
    s0 = ld(e.srf(esp + 0x4cu));
    eax = e.r32(esi + 0x8u);
    s1 = ld(e.srf(esp + 0x18u));
    esp = (u32)(esp - 0x20u);
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.srf(esp + 0x70u));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x70u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0x74u)), s0);
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.rf(eax + 0xc64u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x18u, st32(s0));
    s1 = ld(e.rf(0xd7a2f0u));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.rf(eax + 0xc3cu));
    e.swf(esp + 0x10u, st32(s1));
    s1 = 0.0;
    e.swf(esp + 0xcu, st32(s1));
    s2 = ld(e.rf(0xf87344u));
    e.swf(esp + 0x8u, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dbb13u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dbb13u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd06888u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dbb28u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dbb28u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    eax = e.sr32(esp + 0x3cu);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    ecx = e.sr32(esp + 0x40u);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0xcu));
    ecx = e.r32(esi + 0xcu);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dbb63u); CallRet r = e.call(0x7d9140u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dbb63u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_PlaneFlight_DragAccel
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x30u)));
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x44u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x1cu, st32(s0));
    if ((cf||zf)) goto L_7dbb82;
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, e.r64f(0xd7a370u));
    e.swf(esp + 0x1cu, st32(s0));
L_7dbb82:;
    s0 = ld(e.srf(esp + 0x4cu));
    eax = e.r32(esi + 0x10u);
    s1 = ld(e.srf(esp + 0x1cu));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s2 = s1;
    eax = (u32)(eax + 0x10u);
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x30u, st32(s1));
    s2 = ld(e.srf(esp + 0x50u));
    s2 = xmul<PC>(s2, s0);
    e.swf(esp + 0x34u, st32(s2));
    s2 = ld(e.srf(esp + 0x54u));
    s2 = xmul<PC>(s2, s0);
    e.swf(esp + 0x40u, st32(s2));
    s2 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x38u, st32(s2));
    s3 = ld(e.rf(eax));
    s3 = xadd<PC>(s3, ld(e.srf(esp + 0x30u)));
    e.wf(eax, st32(s3));
    s3 = ld(e.srf(esp + 0x34u));
    s3 = xadd<PC>(s3, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.srf(esp + 0x38u));
    s3 = xadd<PC>(s3, ld(e.rf(eax + 0x8u)));
    e.wf(eax + 0x8u, st32(s3));
    x1 = X{{e.r32(esi + 0x98u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x40u, x1.u[0]);
    if ((cf||zf)) goto L_7dbc71;
    { double T = s2; s2 = s1; s1 = T; }
    eax = e.r32(esi + 0x10u);
    e.swf(esp + 0x30u, st32(s2));
    eax = (u32)(eax + 0x10u);
    { double T = s1; s1 = s0; s0 = T; }
    s1 = xmul<PC>(s1, e.r64f(0xd7a258u));
    e.swf(esp + 0x34u, st32(s1));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, e.r64f(0xd7a210u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x44u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.rf(eax));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.wf(eax + 0x8u, st32(s0));
    goto L_7dbc77;
L_7dbc61:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    goto L_7dbd37;
L_7dbc71:;
    s0 = s2;
L_7dbc77:;
    { u8 A = e.r8(esi + 0x94u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7dbd37;
    edi = e.r32(esi + 0x8u);
    x1 = X{{e.r32(edi + 0xc3cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x40u, x1.u[0]);
    if ((cf||zf)) goto L_7dbd37;
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, e.r64f(0xd7a210u));
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x40u, st32(s0));
    if (!zf) goto L_7dbcc2;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dbcc2u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dbcc2u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7dbcc2:;
    edx = e.r32(esi + 0x10u);
    s0 = ld(e.rf(edx + 0xcu));
    esp = (u32)(esp - 0x14u);
    e.sw64f(esp + 0x30u, s0);
    s0 = ld(e.rf(edi + 0x100u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd7a260u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xce38b8u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3cc8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dbd01u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dbd01u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.sw64f(esp + 0x28u, s0);
    ecx = esi;
    { e.retslot(esp - 4, 0x7dbd0cu); CallRet r = e.call(0x7d99c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dbd0cu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneFlight_ForwardSpeed
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x28u));
    edx = esp + 0x40u;
    ecx = esp + 0x30u;
    e.sw64f(esp + 0x28u, s0);
    { e.retslot(esp - 4, 0x7dbd21u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dbd21u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    s0 = xmul<PC>(s0, e.sr64f(esp + 0x28u));
    eax = e.r32(esi + 0x10u);
    s0 = xsub<PC>(e.sr64f(esp + 0x1cu), s0);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.wf(eax + 0xcu, st32(s0));
L_7dbd37:;
    eax = e.r32(esi + 0xcu);
    s0 = ld(e.rf(eax + 0x174u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = ld(e.rf(ebx));
    s1 = -s1;
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = -s0;
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x170u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dbd66u); CallRet r = e.call(0x7d92b0u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7dbd66u, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_PlaneFlight_AeroResponseCurve
    eax = e.r32(esi + 0x10u);
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    esp = (u32)(esp - 0x14u);
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x44u)));
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s1));
    eax = e.r32(esi + 0x10u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.wf(eax + 0x8u, st32(s0));
    ecx = e.r32(esi + 0x8u);
    s0 = ld(e.rf(ecx + 0x908u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce3d08u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce3930u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dbdc2u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dbdc2u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    ecx = e.r32(esi + 0x10u);
    s1 = s0;
    ecx = (u32)(ecx + 0x8u);
    s1 = -s1;
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(ecx));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = ld(e.srf(esp + 0x1cu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dbdf6;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    s0 = s1;
    goto L_7dbe0a;
L_7dbdf6:;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dbe04;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    goto L_7dbe0a;
L_7dbe04:;
    x0 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
L_7dbe0a:;
    e.w32(ecx, x0.u[0]);
    eax = e.r32(esi + 0xfcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dbeaa;
    edi = e.r32(esi + 0x8u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)((u8)eax); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dbe2e;
    ecx = edi;
    { e.retslot(esp - 4, 0x7dbe2eu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dbe2eu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7dbe2e:;
    s0 = ld(e.rf(edi + 0x100u));
    s0 = xsub<PC>(s0, ld(e.rf(0xf872f0u)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s1 = ld(e.rf(0xf872f4u));
    s1 = -s1;
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc68e;
    eax = e.r32(esi + 0x10u);
    s2 = ld(e.rf(eax + 0x2cu));
    esp = (u32)(esp - 0x14u);
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(eax + 0x2cu, st32(s1));
    edi = e.r32(esi + 0x10u);
    s1 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x10u, st32(s1));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xce380cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dbe9bu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dbe9bu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x64u)));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xcu)));
    e.wf(edi + 0xcu, st32(s0));
    goto L_7dc692;
L_7dbeaa:;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dc205;
    s0 = ld(e.srf(esp + 0x24u));
    edx = e.sr32(esp + 0x3cu);
    s0 = xmul<PC>(s0, e.r64f(0xd06880u));
    s0 = xsub<PC>(e.r64f(0xceff98u), s0);
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.rf(edx + 0x10u));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s1 = ld(e.srf(esp + 0x64u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dbee8;
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    goto L_7dbeee;
L_7dbee8:;
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
L_7dbeee:;
    { u8 A = e.sr8(esp + 0x13u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(esi + 0xcu);
    s0 = ld(e.rf(eax + 0x1e0u));
    e.sw32(esp + 0x60u, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x60u)));
    edi = esi + 0xacu;
    e.swf(esp + 0x60u, st32(s0));
    if (zf) goto L_7dc085;
    s0 = e.r64f(0xd7a3a0u);
    s1 = ld(e.rf(edi));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc08c;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x50u);
    { e.retslot(esp - 4, 0x7dbf32u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dbf32u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x68u, st32(s0));
    ecx = e.r32(esi + 0x8u);
    s0 = ld(e.srf(esp + 0x68u));
    { u8 A = e.r8(ecx + 0xbf8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x64u, st32(s0));
    if (zf) goto L_7dbf66;
    { u32 A = e.r32(ecx + 0xbf4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7dbf66;
    { e.retslot(esp - 4, 0x7dbf58u); CallRet r = e.call(0x6049f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dbf58u, 0); edx = r.edx; eax = r.eax; }   // BSP_Plane_GetGroundContactOwner
    x0 = X{{e.r32(eax + 0x88u), 0u, 0u, 0u}};
    e.sw32(esp + 0x64u, x0.u[0]);
L_7dbf66:;
    s0 = ld(e.srf(esp + 0x64u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dbf7du); CallRet r = e.call(0x438b10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7dbf7du, 2); edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Math_SubtractWrappedAngle
    e.swf(esp + 0x64u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x64u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dbf95;
    x0 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    goto L_7dbfa3;
L_7dbf95:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x64u)));
L_7dbfa3:;
    x1 = X{{e.r32(0xd05aacu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc085;
    x0 = X{{e.r32(ebx), 0u, 0u, 0u}};
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x8u), 0u, 0u, 0u}};
    ecx = esp + 0x40u;
    e.sw32(esp + 0x44u, x0.u[0]);
    { e.retslot(esp - 4, 0x7dbfd2u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dbfd2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    s1 = e.r64f(0xd06878u);
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc085;
    x0 = X{{e.r32(ebx), 0u, 0u, 0u}};
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{e.r32(ebx + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x44u, x0.u[0]);
    { e.retslot(esp - 4, 0x7dbffeu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dbffeu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ecx = esp + 0x40u;
    ebp = eax;
    { e.retslot(esp - 4, 0x7dc009u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dc009u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x5cu)));
    s0 = xmul<PC>(s0, ld(e.rf(ebp + 0x518u)));
    s0 = xadd<PC>(s0, ld(e.rf(edi)));
    e.wf(edi, st32(s0));
    { e.retslot(esp - 4, 0x7dc01cu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dc01cu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ecx = eax + 0x51cu;
    edx = edi;
    { e.retslot(esp - 4, 0x7dc029u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dc029u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    e.swf(esp + 0x64u, st32(s0));
    ebp = e.r32(esi + 0x8u);
    s0 = ld(e.srf(esp + 0x64u));
    ecx = ebp;
    e.wf(edi, st32(s0));
    { e.retslot(esp - 4, 0x7dc03du); CallRet r = e.call(0x6049f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dc03du, 0); edx = r.edx; eax = r.eax; }   // BSP_Plane_GetGroundContactOwner
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7dc08c;
    ecx = ebp;
    { e.retslot(esp - 4, 0x7dc048u); CallRet r = e.call(0x6049f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dc048u, 0); edx = r.edx; eax = r.eax; }   // BSP_Plane_GetGroundContactOwner
    s0 = ld(e.rf(eax + 0xb4u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xce77b0u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xd06874u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd04a10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dc07du); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dc07du, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.wf(edi, st32(s0));
    goto L_7dc08c;
L_7dc085:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(edi, x0.u[0]);
L_7dc08c:;
    { u32 V = 0xf87380u; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x68u;
    edx = 0xf8737cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc09eu); CallRet r = e.call(0x415620u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7dc09eu, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_Math_ClampFloatByRef
    e.swf(esp + 0x64u, st32(s0));
    ecx = e.r32(esi + 0x8u);
    ebp = e.r32(ecx + 0x3cu);
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7dc135;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc0b7u); CallRet r = e.call(0x414e10u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7dc0b7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetDerivedAffineInverse
    edx = e.r32(ebp);
    edx = e.r32(edx + 0x34u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x48u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc0c7u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7dc0c7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = eax;
    ecx = esp + 0x54u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7dc0d2u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7dc0d2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    s0 = ld(e.srf(esp + 0x54u));
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0x14u);
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x68u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x10u, st32(s0));
    if ((cf||zf)) goto L_7dc105;
    s0 = 1.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(0xcf6560u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xd06870u));
    goto L_7dc125;
L_7dc105:;
    s0 = ld(e.rf(0xceb4b4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd0686cu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xcf8aacu));
L_7dc125:;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dc12du); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dc12du, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.swf(esp + 0x64u, st32(s0));
L_7dc135:;
    eax = e.r32(esi + 0xcu);
    s0 = ld(e.rf(eax + 0x184u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x7cu, st32(s0));
    ebp = e.r32(esi + 0x10u);
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(0xf87378u)));
    e.swf(esp + 0x7cu, st32(s1));
    s1 = ld(e.srf(esp + 0x7cu));
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.rf(0xf87370u));
    e.swf(esp + 0x4u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(0xf87374u)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0x7cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dc18eu); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dc18eu, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x64u)));
    x0 = X{{0u, 0u, 0u, 0u}};
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x60u)));
    s0 = xadd<PC>(s0, ld(e.rf(ebp + 0x48u)));
    e.wf(ebp + 0x48u, st32(s0));
    x1 = X{{e.r32(edi), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x64u, x1.u[0]);
    if ((cf||zf)) goto L_7dc1c3;
    eax = e.r32(esi + 0x10u);
    s0 = ld(e.rf(eax + 0xcu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.wf(eax + 0xcu, st32(s0));
L_7dc1c3:;
    s0 = ld(e.rf(ebx));
    s0 = xadd<PC>(s0, s0);
    e.swf(esp + 0x64u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x64u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc1df;
    x1 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    goto L_7dc1ed;
L_7dc1df:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x64u)));
L_7dc1ed:;
    eax = e.r32(esi + 0x10u);
    s0 = ld(e.rf(eax + 0x40u));
    e.sw32(esp + 0x64u, x1.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.wf(eax + 0x40u, st32(s0));
    goto L_7dc695;
L_7dc205:;
    ecx = e.r32(esi + 0x8u);
    s0 = ld(e.rf(ecx + 0xc3cu));
    s0 = xmul<PC>(s0, e.r64f(0xd7a280u));
    s1 = 1.0;
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = 0.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc237;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    goto L_7dc246;
L_7dc237:;
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
L_7dc246:;
    x1 = X{{e.sr32(esp + 0x64u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x24u, x1.u[0]);
    if ((cf||zf)) goto L_7dc2f6;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x64u)));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x40u, x1.u[0]);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_7dc2c6;
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc29e;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x1cu, x0.u[0]);
L_7dc29e:;
    s0 = ld(e.rf(0xf873b8u));
    s1 = ld(e.srf(esp + 0x1cu));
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
    e.swf(esp + 0x3cu, st32(s0));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
L_7dc2c6:;
    { u32 V = 0xf873bcu; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x44u;
    ecx = esp + 0x40u;
    e.sw32(esp + 0x40u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc2deu); CallRet r = e.call(0x415620u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7dc2deu, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_Math_ClampFloatByRef
    e.swf(esp + 0x1cu, st32(s0));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    goto L_7dc34a;
L_7dc2f6:;
    edx = e.r32(esi + 0xcu);
    s1 = ld(e.srf(esp + 0x64u));
    s2 = ld(e.rf(edx + 0x508u));
    edx = esp + 0x40u;
    s2 = xmul<PC>(s2, ld(e.rf(0xf873e0u)));
    ecx = esp + 0x3cu;
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.swf(esp + 0x40u, st32(s2));
    s1 = xdiv<PC>(s1, ld(e.srf(esp + 0x40u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x40u, st32(s0));
    { e.retslot(esp - 4, 0x7dc32au); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dc32au, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x1cu, st32(s0));
    s1 = 0.0;
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7dc396;
L_7dc34a:;
    eax = e.r32(esi + 0x8u);
    x0 = X{{e.r32(eax + 0xaccu), 0u, 0u, 0u}};
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x40u, x0.u[0]);
    if ((cf||zf)) goto L_7dc396;
    s1 = ld(e.srf(esp + 0x40u));
    x0 = X{{e.r32(0xce6630u), 0u, 0u, 0u}};
    s1 = xmul<PC>(s1, s1);
    edx = esp + 0x40u;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x40u, x0.u[0]);
    s1 = xmul<PC>(s1, ld(e.rf(0xf873c0u)));
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0x7dc390u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dc390u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    e.swf(esp + 0x14u, st32(s0));
    goto L_7dc3a1;
L_7dc396:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
L_7dc3a1:;
    s0 = ld(e.srf(esp + 0x60u));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = xdiv<PC>(s0, e.r64f(0xce3dc0u));
    ecx = esp + 0x40u;
    e.sw32(esp + 0x40u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    ecx = esp + 0x64u;
    e.sw32(esp + 0x40u, x0.u[0]);
    e.swf(esp + 0x64u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc3d8u); CallRet r = e.call(0x415620u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7dc3d8u, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_Math_ClampFloatByRef
    s1 = 1.0;
    s0 = xsub<PC>(s1, s0);
    ecx = e.sr32(esp + 0x68u);
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x30u)));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7dc460;
    s1 = ld(e.rf(0xf873fcu));
    eax = e.r32(esi + 0x10u);
    s1 = xmul<PC>(s1, e.r64f(0xcf9058u));
    eax = (u32)(eax + 0x28u);
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(ecx));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(ecx + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x44u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0x8u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.rf(eax)));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.wf(eax + 0x8u, st32(s0));
    goto L_7dc462;
L_7dc460:;
L_7dc462:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc4c2;
    s0 = ld(e.rf(0xf873fcu));
    eax = e.r32(esi + 0x10u);
    s0 = xmul<PC>(s0, e.r64f(0xcf9058u));
    eax = (u32)(eax + 0x10u);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(ecx)));
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(ecx + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x44u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(ecx + 0x8u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.rf(eax));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.wf(eax + 0x8u, st32(s0));
L_7dc4c2:;
    s0 = e.r64f(0xce6638u);
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc695;
    edi = e.r32(esi + 0xcu);
    x1 = X{{e.r32(edi + 0x198u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_7dc4f8;
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xadd<PC>(s0, e.r64f(0xd7a280u));
    e.swf(esp + 0x24u, st32(s0));
L_7dc4f8:;
    x1 = X{{e.r32(edi + 0x508u), 0u, 0u, 0u}};
    e.sw32(esp + 0x64u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc533;
    x0 = X{{e.r32(0xce3958u), 0u, 0u, 0u}};
    edx = esp + 0x64u;
    ecx = esp + 0x60u;
    e.sw32(esp + 0x60u, x0.u[0]);
    { e.retslot(esp - 4, 0x7dc52cu); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dc52cu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.swf(esp + 0x64u, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
L_7dc533:;
    s0 = ld(e.srf(esp + 0x64u));
    x1 = X{{e.r32(0xcf4848u), 0u, 0u, 0u}};
    s1 = s0;
    edx = esp + 0x60u;
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x24u)));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x6cu;
    ecx = esp + 0x68u;
    s0 = xdiv<PC>(s1, s0);
    e.sw32(esp + 0x64u, x1.u[0]);
    e.sw32(esp + 0x6cu, x0.u[0]);
    e.swf(esp + 0x68u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc569u); CallRet r = e.call(0x415620u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7dc569u, 1); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 4; }   // BSP_Math_ClampFloatByRef
    e.swf(esp + 0x64u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x64u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc692;
    edx = 0xf873dcu;
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x7dc58bu); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7dc58bu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.swf(esp + 0x18u, st32(s0));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x64u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc5b2;
    s0 = ld(e.srf(esp + 0x64u));
    s1 = 1.0;
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s0 = xsub<PC>(s1, s0);
    e.swf(esp + 0x64u, st32(s0));
L_7dc5b2:;
    s0 = ld(e.srf(esp + 0x64u));
    eax = e.r32(esi + 0x10u);
    s1 = s0;
    x1 = X{{0u, 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x18u));
    eax = (u32)(eax + 0x34u);
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s1 = xmul<PC>(s1, s2);
    s1 = xmul<PC>(s1, ld(e.rf(edi + 0x1a0u)));
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = ld(e.srf(esp + 0x64u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x40u, st32(s2));
    s2 = e.r64f(0xd7a258u);
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x44u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(eax));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.wf(eax, st32(s1));
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x8u)));
    e.wf(eax + 0x8u, st32(s1));
    x0 = X{{e.r32(ebx), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc625;
    eax = (u32)(eax | 0xffffffffu);
    goto L_7dc633;
L_7dc625:;
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dc631;
    eax = 0x1u;
    goto L_7dc633;
L_7dc631:;
    eax = 0u;
L_7dc633:;
    s1 = ld(e.rf(ebx));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(0xf873c8u)));
    e.swf(esp + 0x60u, st32(s1));
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    e.sw32(esp + 0x64u, eax);
    s0 = xmul<PC>(s0, (double)(i32)e.sr32(esp + 0x64u));
    { u32 V = 0xf873c8u; esp -= 4; e.sw32(esp, V); }
    s1 = ld(e.srf(esp + 0x64u));
    edx = esp + 0x64u;
    s2 = s1;
    ecx = esp + 0x68u;
    s0 = xmul<PC>(s0, s2);
    e.sw32(esp + 0x64u, x0.u[0]);
    s0 = xmul<PC>(s0, s1);
    s0 = xmul<PC>(s0, ld(e.rf(0xf873c4u)));
    e.swf(esp + 0x68u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc67fu); CallRet r = e.call(0x415690u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7dc67fu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Math_ClampInPlace
    eax = e.r32(esi + 0x10u);
    s0 = ld(e.srf(esp + 0x64u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s0));
    goto L_7dc692;
L_7dc68e:;
    s0 = s1;
L_7dc692:;
    x0 = X{{0u, 0u, 0u, 0u}};
L_7dc695:;
    edi = e.sr32(esp); esp += 4;
L_7dc696:;
    eax = e.r32(esi + 0x10u);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0xfu));
    e.w8(eax + 0xc4u, (u8)ecx);
    eax = e.r32(esi + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7dc6c2;
    edx = e.r32(eax + 0x72cu);
    ecx = eax + 0x72cu;
    eax = e.r32(edx + 0x38u);
    { e.retslot(esp - 4, 0x7dc6bbu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dc6bbu, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_7dc6cd;
    x0 = X{{0u, 0u, 0u, 0u}};
L_7dc6c2:;
    ecx = e.r32(esi + 0x10u);
    e.w32(ecx + 0xc0u, x0.u[0]);
L_7dc6cd:;
    eax = e.r32(esi + 0x8u);
    s0 = ld(e.srf(esp + 0x58u));
    edx = esi + 0xb0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x74u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x10u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7dc6ebu); CallRet r = e.call(0x7d8470u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7dc6ebu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PlaneDynamics_IntegrateStep
    eax = e.r32(esi + 0x10u);
    s0 = ld(e.rf(eax + 0x64u));
    eax = (u32)(eax + 0x64u);
    e.wf(ebx, st32(s0));
    ecx = esi + 0x18u;
    s0 = ld(e.rf(eax + 0x4u));
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.wf(ebx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ebx + 0x8u, st32(s0));
    eax = e.r32(esi + 0x10u);
    s0 = ld(e.rf(eax + 0x4cu));
    eax = (u32)(eax + 0x4cu);
    e.wf(ecx, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(ecx + 0x8u, st32(s0));
    eax = e.r32(esi + 0x10u);
    s0 = ld(e.rf(eax + 0x58u));
    eax = (u32)(eax + 0x58u);
    e.wf(esi + 0x54u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x58u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x5cu, st32(s0));
    eax = e.r32(esi + 0x10u);
    s0 = ld(e.rf(eax + 0x7cu));
    eax = (u32)(eax + 0x7cu);
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce3868u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    e.wf(esi + 0x60u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x64u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x68u, st32(s0));
    if (cf) goto L_7dc762;
    eax = ecx;
    goto L_7dc7fb;
L_7dc762:;
    s0 = ld(e.rf(ecx));
    eax = esp + 0x48u;
    s1 = ld(e.srf(esp + 0x58u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.rf(ecx + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(ecx + 0x8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x44u, st32(s1));
    s0 = xsub<PC>(e.r64f(0xd7a348u), s0);
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.rf(esi + 0x30u));
    s1 = ld(e.srf(esp + 0x60u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(esi + 0x34u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = e.r64f(0xd7a328u);
    s0 = xmul<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x50u, st32(s0));
L_7dc7fb:;
    s0 = ld(e.rf(eax));
    ecx = esi;
    e.wf(esi + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x38u, st32(s0));
    { e.retslot(esp - 4, 0x7dc813u); CallRet r = e.call(0x7d9c80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dc813u, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneFlightController_BodyToWorldVelocity
    s0 = ld(e.srf(esp + 0x58u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7dc822u); CallRet r = e.call(0x7d80c0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7dc822u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_PlaneFlightController_UpdateRateOf44
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x48u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x73bf80 BSP_ShaderCache_PreloadFromScript: 189 lenh exe, ret 0x0
template <int PC, class E> CallRet l_73bf80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc868adu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x528u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x73bfabu); CallRet r = e.call(0xb3a600u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73bfabu, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderBinaryCache_CreatePublished
    ecx = esp + 0x68u;
    { e.retslot(esp - 4, 0x73bfb4u); CallRet r = e.call(0xb66bd0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73bfb4u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Construct
    ebx = 0u;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    e.sw32(esp + 0x540u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73bfc8u); CallRet r = e.call(0xb6a020u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73bfc8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_Open
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1au; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, ebx);
    e.sw32(esp + 0x1cu, ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73bfddu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73bfddu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73bffb;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcff100u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73bff8u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73bff8u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_73bffb:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x70u;
    e.sw8(esp + 0x544u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73c012u); CallRet r = e.call(0xb69d40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73c012u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaStateOwner_RunScriptWithOverrides
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x53cu, (u8)ebx);
    if (zf) goto L_73c038;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73c031u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73c031u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73c038u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73c038u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_73c038:;
    eax = esp + 0x54u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73c046u); CallRet r = e.call(0xb67980u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73c046u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_LuaStateOwner_GetGlobals
    { u32 V = 0xcff0f4u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    e.sw8(esp + 0x544u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73c05fu); CallRet r = e.call(0xb67800u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73c05fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_GetByName
    ecx = esp + 0x54u;
    e.sw8(esp + 0x53cu, 0x4u);
    { e.retslot(esp - 4, 0x73c070u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c070u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    { e.retslot(esp - 4, 0x73c079u); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c079u, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    ecx = esp + 0x18u;
    e.sw8(esp + 0x53cu, 0x5u);
    { e.retslot(esp - 4, 0x73c08au); CallRet r = e.call(0xb65f50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c08au, 0); edx = r.edx; eax = r.eax; }   // BSP_LuaObject_Construct
    { u32 V = 0xcff0d4u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x540u, 0x6u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73c09cu); CallRet r = e.call(0x4254b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73c09cu, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x44u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73c0b2u); CallRet r = e.call(0xb67080u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73c0b2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateFirst
    ecx = esp + 0x18u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73c0c0u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73c0c0u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_73c1b1;
    esi = (u32)(esi + 0x8u);
    goto L_73c0d0;
L_73c0d0:;
    ecx = esp + 0x18u;
    { e.retslot(esp - 4, 0x73c0d9u); CallRet r = e.call(0xb662b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c0d9u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_GetString
    edi = eax;
    e.sw32(esp + 0x10u, ebx);
    e.sw32(esp + 0x14u, ebx);
    edx = eax + 0x1u;
L_73c0e6:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_73c0e6; }
    eax = (u32)(eax - edx);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73c0fdu); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73c0fdu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73c117;
    edx = e.sr32(esp + 0x10u);
    edx = (u32)(edx + 0x1u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73c114u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73c114u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_73c117:;
    ecx = e.r32(0xf8d394u);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x48u);
    edx = esp + 0x10u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x540u, 0x7u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73c131u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x73c131u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edi = eax;
    eax = e.r32(esi + 0x8u);
    { u32 A = e.r32(esi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_73c14f;
    eax = (u32)(eax + eax);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_73c147;
    eax = 0x1u;
L_73c147:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73c14fu); CallRet r = e.call(0x735ec0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73c14fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_AppPointerVector_Reserve
L_73c14f:;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(esi);
    eax = edx + ecx * 4;
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_73c15d;
    e.w32(eax, edi);
L_73c15d:;
    eax = e.sr32(esp + 0x14u);
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x53cu, 0x6u);
    if (zf) goto L_73c188;
    ecx = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73c181u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73c181u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x73c188u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x73c188u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_73c188:;
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x44u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x73c19bu); CallRet r = e.call(0xb67190u, ecx, A, 2, RET_EAX, edx); e.popchk(0x73c19bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_LuaObject_IterateNext
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73c1a9u); CallRet r = e.call(0xb66420u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73c1a9u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_LuaObject_IsUnbound
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_73c0d0; }
L_73c1b1:;
    { u32 V = 0xcff0b8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x73c1bbu); CallRet r = e.call(0x4254b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x73c1bbu, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    { e.retslot(esp - 4, 0x73c1c3u); CallRet r = e.call(0xb3b140u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c1c3u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderBinaryCache_ReleasePublished
    ecx = esp + 0x18u;
    e.sw8(esp + 0x53cu, 0x5u);
    { e.retslot(esp - 4, 0x73c1d4u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c1d4u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x40u;
    e.sw8(esp + 0x53cu, 0x4u);
    { e.retslot(esp - 4, 0x73c1e5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c1e5u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x2cu;
    e.sw8(esp + 0x53cu, (u8)ebx);
    { e.retslot(esp - 4, 0x73c1f5u); CallRet r = e.call(0xb67700u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c1f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaObject_Destruct
    ecx = esp + 0x68u;
    e.sw32(esp + 0x53cu, 0xffffffffu);
    { e.retslot(esp - 4, 0x73c209u); CallRet r = e.call(0xb669a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x73c209u, 0); eax = r.eax; edx = r.edx; }   // BSP_LuaStateOwner_Close_00b669a0
    ecx = e.sr32(esp + 0x534u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6c2400 BSP_AirOpsHolder_DebugDrawRunwayDistances: 1610 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6c2400(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x88u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = 0x1u;
    { u8 A = e.r8(0xe19914u), B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_6c2447;
    e.w32(0xe19914u, (u32)(e.r32(0xe19914u) | eax));
    e.w32(0xe19904u, x0.u[0]);
    e.w32(0xe19908u, x0.u[0]);
    e.w32(0xe1990cu, x0.u[0]);
    e.w32(0xe19910u, x0.u[0]);
L_6c2447:;
    { u8 A = e.r8(0xe19928u), B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = e.r32(0xe19904u);
    edx = e.r32(0xe19908u);
    x1 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x60u, ecx);
    ecx = e.r32(0xe1990cu);
    e.sw32(esp + 0x64u, edx);
    edx = e.r32(0xe19910u);
    e.sw32(esp + 0x68u, ecx);
    e.sw32(esp + 0x6cu, edx);
    if (!zf) goto L_6c24a0;
    e.w32(0xe19928u, (u32)(e.r32(0xe19928u) | eax));
    e.w32(0xe19918u, x0.u[0]);
    e.w32(0xe1991cu, x1.u[0]);
    e.w32(0xe19920u, x1.u[0]);
    e.w32(0xe19924u, x0.u[0]);
L_6c24a0:;
    { u8 A = e.r8(0xe1993cu), B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ecx = e.r32(0xe19918u);
    edx = e.r32(0xe1991cu);
    e.sw32(esp + 0x74u, ecx);
    ecx = e.r32(0xe19920u);
    e.sw32(esp + 0x78u, edx);
    edx = e.r32(0xe19924u);
    e.sw32(esp + 0x7cu, ecx);
    e.sw32(esp + 0x80u, edx);
    if (!zf) goto L_6c24f9;
    e.w32(0xe1993cu, (u32)(e.r32(0xe1993cu) | eax));
    e.w32(0xe1992cu, x1.u[0]);
    e.w32(0xe19930u, x0.u[0]);
    e.w32(0xe19934u, x1.u[0]);
    e.w32(0xe19938u, x0.u[0]);
L_6c24f9:;
    s0 = ld(e.rf(esi + 0xb4u));
    eax = e.r32(0xe19938u);
    edi = e.r32(0xe1992cu);
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.rf(esi + 0xb0u));
    ebx = e.r32(0xe19930u);
    s1 = e.r64f(0xd7a280u);
    ebp = e.r32(0xe19934u);
    s0 = xmul<PC>(s0, s1);
    e.sw32(esp + 0x94u, eax);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x54u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x5cu, st32(s0));
    { e.retslot(esp - 4, 0x6c2542u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c2542u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x508u));
    e.swf(esp + 0x84u, st32(s0));
    { e.retslot(esp - 4, 0x6c2554u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6c2554u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x50cu));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x84u));
    s3 = s2;
    s1 = xadd<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x50u));
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    s2 = ld(e.srf(esp + 0x54u));
    s3 = ld(e.srf(esp + 0x5cu));
    if ((cf||zf)) goto L_6c2c68;
    s2 = s3;
    ecx = e.sr32(esp + 0x60u);
    s3 = s2;
    edx = e.sr32(esp + 0x64u);
    s0 = xsub<PC>(s3, s0);
    esp = (u32)(esp - 0x10u);
    { double T = s2; s2 = s0; s0 = T; }
    eax = esp;
    e.w32(eax, ecx);
    e.swf(esp + 0x60u, st32(s2));
    e.w32(eax + 0x4u, edx);
    s2 = ld(e.srf(esp + 0x60u));
    edx = e.sr32(esp + 0x78u);
    e.swf(esp + 0x68u, st32(s2));
    e.w32(eax + 0x8u, edx);
    s2 = ld(e.srf(esp + 0x68u));
    edx = e.sr32(esp + 0x7cu);
    s3 = s2;
    e.w32(eax + 0xcu, edx);
    s3 = xmul<PC>(s3, ld(e.rf(esi + 0x28u)));
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.swf(esp + 0x48u, st32(s3));
    ecx = e.sr32(esp + 0x84u);
    s3 = ld(e.rf(esi + 0x2cu));
    e.w32(eax + 0x4u, ecx);
    s3 = xmul<PC>(s3, s2);
    ecx = e.sr32(esp + 0x88u);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    e.swf(esp + 0x4cu, st32(s3));
    edx = esp + 0x30u;
    ecx = esp + 0x3cu;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x50u, st32(s2));
    s2 = ld(e.rf(esi + 0x38u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.rf(esi + 0x3cu));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s2));
    s2 = ld(e.rf(esi + 0x40u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s2));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x58u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x44u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c2672u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c2672u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.swf(esp + 0x14u, st32(s1));
    ecx = e.sr32(esp + 0x60u);
    edx = e.sr32(esp + 0x64u);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.swf(esp + 0x48u, st32(s0));
    e.w32(eax + 0x4u, edx);
    s0 = ld(e.srf(esp + 0x48u));
    edx = e.sr32(esp + 0x78u);
    e.swf(esp + 0x28u, st32(s0));
    e.w32(eax + 0x8u, edx);
    s0 = ld(e.srf(esp + 0x60u));
    edx = e.sr32(esp + 0x7cu);
    e.swf(esp + 0x44u, st32(s0));
    e.w32(eax + 0xcu, edx);
    s0 = ld(e.srf(esp + 0x44u));
    esp = (u32)(esp - 0x10u);
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.sw32(esp + 0x50u, x0.u[0]);
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x84u);
    e.w32(eax + 0x4u, ecx);
    ecx = e.sr32(esp + 0x88u);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x64u;
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c27eeu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c27eeu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    ecx = e.sr32(esp + 0x60u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    edx = e.sr32(esp + 0x64u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.w32(eax + 0x4u, edx);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    edx = e.sr32(esp + 0x78u);
    e.w32(eax + 0x8u, edx);
    edx = e.sr32(esp + 0x7cu);
    e.swf(esp + 0x20u, st32(s0));
    e.w32(eax + 0xcu, edx);
    s0 = ld(e.srf(esp + 0x30u));
    esp = (u32)(esp - 0x10u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x84u);
    e.swf(esp + 0x34u, st32(s0));
    e.w32(eax + 0x4u, ecx);
    s0 = ld(e.srf(esp + 0x44u));
    ecx = e.sr32(esp + 0x88u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x64u;
    ecx = esp + 0x30u;
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c296eu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c296eu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x34u, st32(s0));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(esi + 0x2cu));
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x14u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x4cu, st32(s1));
    e.swf(esp + 0x34u, st32(s0));
    ecx = e.sr32(esp + 0x60u);
    s0 = ld(e.srf(esp + 0x34u));
    edx = e.sr32(esp + 0x64u);
    s1 = s0;
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.swf(esp + 0x20u, st32(s1));
    e.w32(eax + 0x4u, edx);
    s1 = ld(e.rf(esi + 0x2cu));
    edx = e.sr32(esp + 0x78u);
    s1 = xmul<PC>(s1, s0);
    e.w32(eax + 0x8u, edx);
    edx = e.sr32(esp + 0x7cu);
    e.w32(eax + 0xcu, edx);
    e.swf(esp + 0x24u, st32(s1));
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.swf(esp + 0x38u, st32(s0));
    ecx = e.sr32(esp + 0x84u);
    s0 = ld(e.srf(esp + 0x30u));
    e.w32(eax + 0x4u, ecx);
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x38u)));
    ecx = e.sr32(esp + 0x88u);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.w32(eax + 0x8u, ecx);
    e.swf(esp + 0x3cu, st32(s0));
    e.w32(eax + 0xcu, edx);
    s0 = ld(e.rf(esi + 0x3cu));
    edx = esp + 0x64u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    ecx = esp + 0x30u;
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c2ae6u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c2ae6u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x34u, st32(s0));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(esi + 0x2cu));
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x14u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(esi + 0x38u));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x10u)));
    ecx = e.sr32(esp + 0x60u);
    edx = e.sr32(esp + 0x64u);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x2cu, st32(s1));
    eax = esp;
    s1 = ld(e.rf(esi + 0x3cu));
    e.w32(eax, ecx);
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x78u);
    e.w32(eax + 0x8u, edx);
    e.swf(esp + 0x30u, st32(s1));
    edx = e.sr32(esp + 0x7cu);
    s1 = ld(e.rf(esi + 0x40u));
    e.w32(eax + 0xcu, edx);
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x28u)));
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    e.swf(esp + 0x44u, st32(s1));
    ecx = e.sr32(esp + 0x84u);
    s1 = ld(e.srf(esp + 0x3cu));
    e.w32(eax + 0x4u, ecx);
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x48u)));
    ecx = e.sr32(esp + 0x88u);
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.swf(esp + 0x64u, st32(s1));
    e.w32(eax + 0x8u, ecx);
    s1 = ld(e.srf(esp + 0x40u));
    e.w32(eax + 0xcu, edx);
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x4cu)));
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    edx = esp + 0x64u;
    e.swf(esp + 0x68u, st32(s1));
    ecx = esp + 0x30u;
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x50u)));
    e.sw32(esp + 0x50u, x0.u[0]);
    e.swf(esp + 0x6cu, st32(s1));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c2c5eu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c2c5eu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = ld(e.srf(esp + 0x54u));
    goto L_6c2c6c;
L_6c2c68:;
    s0 = s3;
    s1 = s2;
L_6c2c6c:;
    s2 = ld(e.rf(esi + 0x8u));
    ecx = e.sr32(esp + 0x94u);
    s2 = xmul<PC>(s2, s1);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, edi);
    e.swf(esp + 0x38u, st32(s2));
    e.w32(eax + 0x4u, ebx);
    s2 = ld(e.rf(esi + 0xcu));
    e.w32(eax + 0x8u, ebp);
    s2 = xmul<PC>(s2, s1);
    e.w32(eax + 0xcu, ecx);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.swf(esp + 0x4cu, st32(s2));
    e.w32(eax, edi);
    s2 = ld(e.rf(esi + 0x10u));
    e.w32(eax + 0x4u, ebx);
    s2 = xmul<PC>(s2, s1);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    edx = esp + 0x64u;
    e.swf(esp + 0x50u, st32(s2));
    ecx = esp + 0x3cu;
    s1 = xsub<PC>(s0, s1);
    e.swf(esp + 0x70u, st32(s1));
    s1 = ld(e.srf(esp + 0x70u));
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.rf(esi + 0x2cu));
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x34u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.rf(esi + 0x38u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x68u, st32(s1));
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.rf(esi + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c2d65u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c2d65u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    ecx = e.sr32(esp + 0x94u);
    esp = (u32)(esp - 0x10u);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    eax = esp;
    e.w32(eax, edi);
    e.w32(eax + 0x4u, ebx);
    e.swf(esp + 0x40u, st32(s0));
    e.w32(eax + 0x8u, ebp);
    s0 = ld(e.srf(esp + 0x60u));
    e.w32(eax + 0xcu, ecx);
    e.swf(esp + 0x44u, st32(s0));
    esp = (u32)(esp - 0x10u);
    s0 = ld(e.srf(esp + 0x54u));
    eax = esp;
    s1 = s0;
    e.w32(eax, edi);
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    e.swf(esp + 0x30u, st32(s1));
    edx = esp + 0x64u;
    s1 = ld(e.rf(esi + 0x2cu));
    ecx = esp + 0x3cu;
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x7cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c2e66u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c2e66u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0x5cu));
    s1 = s0;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x84u)));
    e.swf(esp + 0x58u, st32(s1));
    s1 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(esi + 0x2cu));
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x14u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x30u)));
    ecx = e.sr32(esp + 0x94u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.swf(esp + 0x28u, st32(s1));
    e.w32(eax, edi);
    s1 = ld(e.rf(esi + 0x38u));
    e.w32(eax + 0x4u, ebx);
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x64u, st32(s1));
    eax = esp;
    s1 = ld(e.rf(esi + 0x3cu));
    e.w32(eax, edi);
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x34u)));
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    e.swf(esp + 0x68u, st32(s1));
    edx = esp + 0x64u;
    s1 = ld(e.rf(esi + 0x40u));
    ecx = esp + 0x3cu;
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x6cu, st32(s1));
    s1 = ld(e.rf(esi + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c2f2bu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c2f2bu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x94u);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x34u, st32(s0));
    eax = esp;
    s0 = ld(e.srf(esp + 0x2cu));
    e.w32(eax, edi);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.w32(eax + 0x4u, ebx);
    e.swf(esp + 0x54u, st32(s0));
    e.w32(eax + 0x8u, ebp);
    s0 = ld(e.srf(esp + 0x30u));
    e.w32(eax + 0xcu, ecx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x68u, st32(s0));
    eax = esp;
    s0 = ld(e.srf(esp + 0x44u));
    e.w32(eax, edi);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.sw32(esp + 0x50u, x0.u[0]);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.swf(esp + 0x6cu, st32(s0));
    e.w32(eax + 0xcu, ecx);
    s0 = ld(e.rf(esi + 0x28u));
    edx = esp + 0x64u;
    s1 = ld(e.srf(esp + 0x7cu));
    ecx = esp + 0x30u;
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c3090u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c3090u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x34u));
    ecx = e.sr32(esp + 0x94u);
    s2 = s1;
    esp = (u32)(esp - 0x10u);
    s0 = xmul<PC>(s0, s2);
    eax = esp;
    { double T = s1; s1 = s0; s0 = T; }
    e.w32(eax, edi);
    e.w32(eax + 0x4u, ebx);
    e.swf(esp + 0x20u, st32(s1));
    e.w32(eax + 0x8u, ebp);
    s1 = ld(e.rf(esi + 0x2cu));
    e.w32(eax + 0xcu, ecx);
    s1 = xmul<PC>(s1, s0);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, edi);
    e.swf(esp + 0x34u, st32(s1));
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.w32(eax + 0xcu, ecx);
    edx = esp + 0x64u;
    ecx = esp + 0x30u;
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.sw32(esp + 0x50u, x0.u[0]);
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x7cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c31f5u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c31f5u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    esp = (u32)(esp - 0x10u);
    s2 = s1;
    eax = esp;
    s0 = xmul<PC>(s0, s2);
    e.w32(eax, edi);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x4cu));
    x0 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x3cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x6cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(esi + 0x30u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x3cu)));
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    e.swf(esp + 0x58u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.sw32(esp + 0x40u, x0.u[0]);
    e.swf(esp + 0x5cu, st32(s1));
    s1 = ld(e.rf(esi + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x28u, st32(s0));
    ecx = e.sr32(esp + 0xa4u);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, edi);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    edx = esp + 0x64u;
    ecx = esp + 0x30u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c334cu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c334cu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x34u, st32(s0));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(esi + 0x2cu));
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x14u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s1 = xadd<PC>(s1, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x2cu)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x4cu, st32(s1));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x38u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    ecx = e.sr32(esp + 0x94u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, edi);
    e.swf(esp + 0x34u, st32(s0));
    e.w32(eax + 0x4u, ebx);
    s0 = ld(e.srf(esp + 0x2cu));
    e.w32(eax + 0x8u, ebp);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.w32(eax + 0xcu, ecx);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.swf(esp + 0x30u, st32(s0));
    e.w32(eax, edi);
    s0 = ld(e.srf(esp + 0x40u));
    e.w32(eax + 0x4u, ebx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    edx = esp + 0x64u;
    e.swf(esp + 0x34u, st32(s0));
    ecx = esp + 0x30u;
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c34adu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c34adu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0x5cu));
    edi = e.sr32(esp + 0x74u);
    s1 = s0;
    ebx = e.sr32(esp + 0x78u);
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x70u)));
    ebp = e.sr32(esp + 0x7cu);
    ecx = e.sr32(esp + 0x80u);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x60u, st32(s1));
    eax = esp;
    s1 = ld(e.srf(esp + 0x60u));
    e.w32(eax, edi);
    e.swf(esp + 0x44u, st32(s1));
    e.w32(eax + 0x4u, ebx);
    s1 = ld(e.rf(esi + 0x28u));
    e.w32(eax + 0x8u, ebp);
    s2 = ld(e.srf(esp + 0x44u));
    e.w32(eax + 0xcu, ecx);
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.rf(esi + 0x2cu));
    s2 = xmul<PC>(s2, s1);
    e.swf(esp + 0x24u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0x38u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x58u, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x5cu, st32(s1));
    s1 = ld(e.rf(esi + 0x28u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x34u, st32(s0));
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, edi);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    edx = esp + 0x64u;
    ecx = esp + 0x3cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c357fu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c357fu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x5cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    ecx = e.sr32(esp + 0x80u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.swf(esp + 0x34u, st32(s0));
    e.w32(eax, edi);
    s0 = ld(e.srf(esp + 0x2cu));
    e.w32(eax + 0x4u, ebx);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x30u, st32(s0));
    eax = esp;
    s0 = ld(e.srf(esp + 0x40u));
    e.w32(eax, edi);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    e.swf(esp + 0x34u, st32(s0));
    edx = esp + 0x64u;
    s0 = ld(e.srf(esp + 0x44u));
    ecx = esp + 0x30u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c36e4u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c36e4u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x2cu)));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x5cu));
    s2 = s1;
    ecx = e.sr32(esp + 0x80u);
    s0 = xmul<PC>(s0, s2);
    esp = (u32)(esp - 0x10u);
    { double T = s1; s1 = s0; s0 = T; }
    eax = esp;
    e.w32(eax, edi);
    e.swf(esp + 0x20u, st32(s1));
    e.w32(eax + 0x4u, ebx);
    s1 = ld(e.rf(esi + 0x2cu));
    e.w32(eax + 0x8u, ebp);
    s1 = xmul<PC>(s1, s0);
    e.w32(eax + 0xcu, ecx);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.swf(esp + 0x34u, st32(s1));
    e.w32(eax, edi);
    e.w32(eax + 0x4u, ebx);
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    edx = esp + 0x64u;
    e.swf(esp + 0x38u, st32(s0));
    ecx = esp + 0x30u;
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c3845u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c3845u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(esi + 0x28u));
    s1 = ld(e.srf(esp + 0x5cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.rf(esi + 0x30u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(esi + 0x38u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x28u)));
    ecx = e.sr32(esp + 0x80u);
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.swf(esp + 0x44u, st32(s1));
    esp = (u32)(esp - 0x10u);
    s1 = ld(e.srf(esp + 0x30u));
    eax = esp;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x3cu)));
    e.w32(eax, edi);
    e.w32(eax + 0x4u, ebx);
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.swf(esp + 0x58u, st32(s1));
    x0 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x34u));
    e.w32(eax + 0x8u, ebp);
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.w32(eax + 0xcu, ecx);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.swf(esp + 0x6cu, st32(s1));
    e.w32(eax, edi);
    s1 = ld(e.rf(esi + 0x28u));
    e.sw32(esp + 0x50u, x0.u[0]);
    s1 = xmul<PC>(s1, s0);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    e.swf(esp + 0x30u, st32(s1));
    edx = esp + 0x64u;
    s1 = ld(e.rf(esi + 0x2cu));
    ecx = esp + 0x30u;
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c399cu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c399cu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(esi + 0x8u));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x2cu, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    e.swf(esp + 0x34u, st32(s0));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(esi + 0x2cu));
    s2 = xmul<PC>(s2, s1);
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0x80u);
    esp = (u32)(esp - 0x10u);
    e.swf(esp + 0x24u, st32(s2));
    eax = esp;
    e.w32(eax, edi);
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x30u)));
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ecx);
    e.swf(esp + 0x28u, st32(s1));
    esp = (u32)(esp - 0x10u);
    s1 = ld(e.rf(esi + 0x38u));
    eax = esp;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.w32(eax, edi);
    e.w32(eax + 0x4u, ebx);
    e.w32(eax + 0x8u, ebp);
    e.swf(esp + 0x3cu, st32(s1));
    e.w32(eax + 0xcu, ecx);
    s1 = ld(e.rf(esi + 0x3cu));
    edx = esp + 0x64u;
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x34u)));
    ecx = esp + 0x30u;
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(esi + 0x40u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x48u)));
    e.sw32(esp + 0x48u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x4cu)));
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.swf(esp + 0x68u, st32(s1));
    s1 = ld(e.srf(esp + 0x44u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x50u)));
    e.sw32(esp + 0x50u, x0.u[0]);
    e.swf(esp + 0x6cu, st32(s1));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(esi + 0x38u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(esi + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(esi + 0x40u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x6c3afdu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x6c3afdu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x88u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6e2570 BSP_ProjectileShot_IsInWater: 4 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6e2570(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u8 A = e.r8(ecx + 0x44u), B = (u8)((u8)eax); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    eax = (eax & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6dae20 BSP_MarkerManager_AddGuiHighlight: 29 lenh exe, ret 0xc
template <int PC, class E> CallRet l_6dae20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u8 A = e.sr8(esp + 0x14u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6dae57;
    eax = esp + 0x10u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x4u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x38u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6dae3cu); CallRet r = e.call(0x6da5b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6dae3cu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.r32(0xe188a8u);
    x0 = X{{e.r32(eax + 0x64cu), 0u, 0u, 0u}};
    e.w32(0xe19970u, x0.u[0]);
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_6dae57:;
    { u8 A = e.sr8(esp + 0x18u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    edx = esp + 0x10u;
    eax = esp;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_6dae6c;
    ecx = (u32)(ecx + 0x44u);
    goto L_6dae6f;
L_6dae6c:;
    ecx = (u32)(ecx + 0x2cu);
L_6dae6f:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6dae74u); CallRet r = e.call(0x6da5b0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6dae74u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(0xe188a8u);
    x0 = X{{e.r32(ecx + 0x64cu), 0u, 0u, 0u}};
    e.w32(0xe19970u, x0.u[0]);
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x7906e0 BSP_Camera_DebugDrawOrbitSector: 617 lenh exe, ret 0x18
template <int PC, class E> CallRet l_7906e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xb4u);
    s0 = ld(e.rf(0xce3d34u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ecx;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    ecx = esp + 0x48u;
    s0 = ld(e.srf(esp + 0xe0u));
    edi = edx;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0xd8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x79071au); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x79071au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce3d34u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xe4u));
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xd8u));
    edx = edi;
    e.swf(esp, st32(s0));
    ecx = esp + 0x48u;
    e.sw32(esp + 0x30u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790768u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790768u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    s0 = ld(e.rf(0xce3d34u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xe0u));
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xdcu));
    edx = edi;
    e.swf(esp, st32(s0));
    ecx = esp + 0x48u;
    e.sw32(esp + 0x3cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x7907b6u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x7907b6u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    s0 = ld(e.rf(0xce3d34u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x74u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xe4u));
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x78u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xdcu));
    edx = edi;
    e.swf(esp, st32(s0));
    ecx = esp + 0x48u;
    e.sw32(esp + 0x7cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790804u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790804u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x70u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x74u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x3cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x80u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x790834u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x790834u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    x0 = X{{e.sr32(esp + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4cu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x3cu), 0u, 0u, 0u}};
    edx = e.sr32(esp + 0xd8u);
    e.sw32(esp + 0x50u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    ecx = esp + 0x4cu;
    e.sw32(esp + 0x54u, x0.u[0]);
    { e.retslot(esp - 4, 0x790868u); CallRet r = e.call(0x861260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x790868u, 0); eax = r.eax; edx = r.edx; }   // BSP_DebugDraw_TextAtWorldPoint
    esi = e.sr32(esp + 0xdcu);
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x38u;
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x7908b2u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x7908b2u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x44u;
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x7908f5u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x7908f5u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x84u;
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x79093bu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x79093bu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x90u;
    ecx = esp + 0x6cu;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x790981u); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x790981u, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0xccu));
    s1 = s0;
    s2 = ld(e.srf(esp + 0xc8u));
    s3 = s2;
    s1 = xsub<PC>(s1, s3);
    s3 = e.r64f(0xd04380u);
    s1 = xmul<PC>(s1, s3);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x34u, st32(s3));
    { double A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s2;
    s2 = e.r64f(0xcedcd0u);
    if ((cf||zf)) goto L_7909b9;
    s3 = ld(e.srf(esp + 0x34u));
    s3 = xadd<PC>(s3, s2);
    e.swf(esp + 0x34u, st32(s3));
L_7909b9:;
    s3 = ld(e.srf(esp + 0xd4u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0xd0u));
    s6 = s5;
    s4 = xsub<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    s1 = xmul<PC>(s1, s5);
    { double T = s4; s4 = s1; s1 = T; }
    e.swf(esp + 0x30u, st32(s4));
    { double T = s3; s3 = s1; s1 = T; }
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s3;
    if ((cf||zf)) goto L_7909ef;
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x30u)));
    ebp = 0u;
    e.sw32(esp + 0x10u, ebp);
    e.swf(esp + 0x30u, st32(s2));
    goto L_790a0e;
L_7909ef:;
    ebp = 0u;
    e.sw32(esp + 0x10u, ebp);
    goto L_790a0e;
L_790a00:;
    s0 = ld(e.srf(esp + 0xc8u));
    s1 = ld(e.srf(esp + 0xd0u));
L_790a0e:;
    s2 = (double)(i32)e.sr32(esp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    edx = edi;
    e.swf(esp + 0x24u, st32(s2));
    ecx = esp + 0x48u;
    s2 = ld(e.srf(esp + 0x24u));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x40u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x54u));
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790a48u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790a48u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ebp = (u32)(ebp + 0x1u);
    e.sw32(esp + 0x10u, ebp);
    s0 = (double)(i32)e.sr32(esp + 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x40u)));
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    edx = edi;
    ecx = esp + 0x8cu;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xe0u)));
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0xd8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790ab8u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790ab8u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x790b1bu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x790b1bu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(0xce3d34u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    edx = edi;
    s0 = ld(e.srf(esp + 0x54u));
    ecx = esp + 0xc8u;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0xdcu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790b49u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790b49u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce3d34u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x58u));
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xdcu));
    edx = edi;
    e.swf(esp, st32(s0));
    ecx = esp + 0xa4u;
    e.sw32(esp + 0x30u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790b97u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790b97u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x790bfau); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x790bfau, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0x14u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    edx = edi;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xd8u)));
    ecx = esp + 0xbcu;
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0xe0u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790c3bu); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790c3bu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    s0 = ld(e.srf(esp + 0x10u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.sw32(esp + 0x28u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xd8u)));
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.swf(esp + 0x20u, st32(s0));
    e.sw32(esp + 0x30u, x0.u[0]);
    s0 = ld(e.rf(0xce3d34u));
    edx = edi;
    e.swf(esp + 0x8u, st32(s0));
    ecx = esp + 0x98u;
    s0 = ld(e.srf(esp + 0xe0u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790c9cu); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790c9cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x790cffu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x790cffu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.rf(0xce3d34u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    edx = edi;
    s0 = ld(e.srf(esp + 0xe4u));
    ecx = esp + 0xb0u;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790d2du); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790d2du, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce3d34u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0xe4u));
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x20u));
    edx = edi;
    e.swf(esp, st32(s0));
    ecx = esp + 0x68u;
    e.sw32(esp + 0x30u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790d78u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790d78u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x790ddbu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x790ddbu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    { u32 A = ebp, B = (u32)(0x8u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, ebp);
    if ((sf!=of)) { e.tick(); goto L_790a00; }
    s0 = ld(e.srf(esp + 0x30u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, e.r64f(0xd7a328u));
    esp = (u32)(esp - 0xcu);
    edx = edi;
    ecx = esp + 0x68u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xe0u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a2b0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xd8u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790e3au); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790e3au, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    s0 = ld(e.rf(0xce3d34u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x28u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x20u));
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.swf(esp + 0x4u, st32(s0));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s0 = ld(e.srf(esp + 0x44u));
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, e.r64f(0xd7a370u));
    edx = edi;
    ecx = esp + 0x68u;
    e.sw32(esp + 0x30u, x0.u[0]);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xd8u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790e97u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790e97u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x790efau); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x790efau, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    s0 = ld(e.srf(esp + 0x34u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a328u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xd8u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(0xce3d34u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s0 = xmul<PC>(s0, e.r64f(0xd7a2b0u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xe0u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    edx = edi;
    e.swf(esp + 0x4u, st32(s0));
    ecx = esp + 0x68u;
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790f4cu); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790f4cu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    s0 = ld(e.rf(0xce3d34u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esp = (u32)(esp - 0xcu);
    e.swf(esp + 0x8u, st32(s0));
    e.sw32(esp + 0x28u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x40u));
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    s0 = xmul<PC>(s0, e.r64f(0xd7a370u));
    e.sw32(esp + 0x2cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    edx = edi;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0xe0u)));
    ecx = esp + 0x68u;
    e.sw32(esp + 0x30u, x0.u[0]);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x790fa9u); CallRet r = e.call(0x7905b0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x790fa9u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Camera_OrbitPointFromAngles
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    ecx = e.r32(esi);
    edx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x24u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    ecx = e.r32(esi);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(esi + 0x4u);
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.r32(esi + 0x8u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(eax + 0xcu, edx);
    edx = esp + 0x44u;
    ecx = esp + 0x38u;
    e.sw32(esp + 0x4cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24), e.sr32(esp + 28)}; e.retslot(esp - 4, 0x79100cu); CallRet r = e.call(0x85f990u, ecx, A, 8, RET_EAX, edx); e.popchk(0x79100cu, 8); eax = r.eax; edx = r.edx; esp += 32; }   // BSP_DebugDraw_LineRgbaFloats
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xb4u);
    e.ret_esp(esp + 28u); return CallRet{eax, 0.0, edx};
}

// 0x7d7ea0 BSP_PlaneFlightController_Construct: 72 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7d7ea0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    esp = (u32)(esp - 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    e.w32(esi, 0xd06848u);
    e.w8(esi + 0x4u, (u8)ebx);
    e.w8(esi + 0x5u, (u8)ebx);
    e.w32(esi + 0x8u, eax);
    eax = e.r32(eax + 0x538u);
    { u32 V = 0xd0u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0xcu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7d7ecfu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x7d7ecfu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    x0 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7d7f35;
    e.w32(eax, 0xd06844u);
    e.w8(eax + 0xa4u, (u8)ebx);
    e.w32(eax + 0xc0u, x0.u[0]);
    e.w8(eax + 0xc4u, (u8)ebx);
    x1 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    e.w32(eax + 0x88u, x1.u[0]);
    x1 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    e.w32(eax + 0x8cu, x1.u[0]);
    x1 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    e.w32(eax + 0x90u, x1.u[0]);
    e.w32(eax + 0xccu, x0.u[0]);
    e.w32(eax + 0xc8u, x0.u[0]);
    goto L_7d7f37;
L_7d7f35:;
    eax = 0u;
L_7d7f37:;
    x1 = X{{e.r32(0xd059a0u), 0u, 0u, 0u}};
    e.w32(esi + 0x90u, x1.u[0]);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x10u, eax);
    e.w8(esi + 0x14u, (u8)ebx);
    e.w32(esi + 0x8cu, x0.u[0]);
    e.w32(esi + 0x98u, x1.u[0]);
    e.w32(esi + 0x9cu, x1.u[0]);
    e.w32(esi + 0xacu, x0.u[0]);
    s0 = ld(e.rf(0xf87334u));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = 0x1u;
    s0 = ld(e.rf(0xf87330u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7d7f95u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7d7f95u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    ecx = esp + 0xcu;
    e.swf(esp + 0x1cu, st32(s0));
    { e.retslot(esp - 4, 0x7d7fa2u); CallRet r = e.call(0x439950u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d7fa2u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vector3f_SetRandomUnitDirection
    s0 = ld(e.rf(eax + 0x4u));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(eax + 0x8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax)));
    eax = esi;
    e.wf(esi + 0xf0u, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.wf(esi + 0xf4u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    e.wf(esi + 0xf8u, st32(s0));
    e.w32(esi + 0xfcu, ebx);
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x443d60 BSP_WeatherFloatMap_LowerBound: 36 lenh exe, ret 0x4
template <int PC, class E> CallRet l_443d60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(ecx + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + 0x4u);
    { u8 A = e.r8(esi + 0x19u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebx = eax;
    if (!zf) goto L_443dae;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x10u);
L_443d75:;
    { u32 A = e.r32(esi + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_443d83;
    eax = e.r32(edi);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    goto L_443d98;
L_443d83:;
    { u32 A = e.r32(edi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_443da1;
    eax = e.r32(edi + 0x4u);
    ecx = e.r32(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x443d95u); CallRet r = e.call(0xbf7fbfu, ecx, A, 2, RET_EAX, edx); e.popchk(0x443d95u, 0); eax = r.eax; edx = r.edx; }   // __stricmp
    esp = (u32)(esp + 0x8u);
L_443d98:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf==of)) goto L_443da1;
    esi = e.r32(esi + 0x8u);
    goto L_443da5;
L_443da1:;
    ebx = esi;
    esi = e.r32(esi);
L_443da5:;
    { u8 A = e.r8(esi + 0x19u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_443d75; }
    eax = ebx;
    edi = e.sr32(esp); esp += 4;
L_443dae:;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7100a0 BSP_LogicalVertexStream_ReadUV: 129 lenh exe, ret 0x8
template <int PC, class E> CallRet l_7100a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x50u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_710244;
    eax = e.r32(esi + 0x2cu);
    eax = (u32)(eax + 0xffffffffu);
    { u32 A = eax, B = (u32)(0xeu); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_710207;
    eax = (u32)e.r8(eax + 0x710280u);
    switch (e.r32(eax * 4 + 0x710268u)) { case 0x7100cdu: goto L_7100cd; case 0x7100f5u: goto L_7100f5; case 0x710137u: goto L_710137; case 0x7101a0u: goto L_7101a0; case 0x7101ecu: goto L_7101ec; case 0x710207u: goto L_710207; default: return e.trap(0x7100c6u); }
L_7100cd:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x1cu);
    eax = (u32)(eax + e.r32(esi + 0x28u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    x1 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4u, x0.u[0]);
    e.sw32(esp + 0x8u, x1.u[0]);
    goto L_710207;
L_7100f5:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x1cu);
    eax = (u32)(eax + e.r32(esi + 0x28u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(i32)(int16_t)(u16)ecx;
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    x0.u[0] = bitsf((float)(i32)(edx));
    ecx = (u32)(i32)(int16_t)(u16)ecx;
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = (u32)(i32)(int16_t)(u16)eax;
    x0.u[0] = bitsf((float)(i32)(ecx));
    e.sw32(esp + 0x8u, x0.u[0]);
    x0.u[0] = bitsf((float)(i32)(edx));
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_710207;
L_710137:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x1cu);
    eax = (u32)(eax + e.r32(esi + 0x28u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(i32)(int16_t)(u16)ecx;
    e.sw32(esp + 0x1cu, edx);
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    ecx = (u32)(i32)(int16_t)(u16)ecx;
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x1cu, ecx);
    e.swf(esp + 0x4u, st32(s0));
    edx = (u32)(i32)(int16_t)(u16)eax;
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x1cu, edx);
    e.swf(esp + 0x8u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = e.r64f(0xce5f98u);
L_710184:;
    s0 = xdiv<PC>(s0, s1);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x8u));
    s1 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xdiv<PC>(ld(e.srf(esp + 0xcu)), s0);
    e.swf(esp + 0xcu, st32(s0));
    goto L_710207;
L_7101a0:;
    eax = e.r32(esi + 0xcu);
    eax = eax * e.sr32(esp + 0x1cu);
    eax = (u32)(eax + e.r32(esi + 0x28u));
    eax = (u32)(eax + e.r32(esi + 0x8u));
    ecx = e.r32(eax);
    eax = e.r32(eax + 0x4u);
    edx = (u32)(u16)ecx;
    e.sw32(esp + 0x1cu, edx);
    { u32 A = ecx; u32 R = A >> 16; ecx = R; }
    eax = (u32)(u16)eax;
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x1cu, ecx);
    e.swf(esp + 0x4u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x1cu, eax);
    e.swf(esp + 0x8u, st32(s0));
    s0 = (double)(i32)e.sr32(esp + 0x1cu);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s1 = e.r64f(0xce5f90u);
    e.tick(); goto L_710184;
L_7101ec:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + e.r32(esi + 0x28u));
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    edx = esp + 0x8u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x710207u); CallRet r = e.call(0xa4c2aeu, ecx, A, 3, RET_EAX, edx); e.popchk(0x710207u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
L_710207:;
    eax = e.r32(esi + 0x30u);
    ecx = e.r32(esi + 0x50u);
    { u32 A = eax; u32 R = A << 5; eax = R; }
    s0 = ld(e.rf(eax + ecx));
    eax = (u32)(eax + ecx);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    esi = e.sr32(esp); esp += 4;
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x10u)));
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x4u)));
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x14u)));
    eax = e.sr32(esp + 0x14u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_710244:;
    ecx = e.r32(esi + 0xcu);
    ecx = ecx * e.sr32(esp + 0x1cu);
    ecx = (u32)(ecx + e.r32(esi + 0x28u));
    eax = e.sr32(esp + 0x18u);
    ecx = (u32)(ecx + e.r32(esi + 0x8u));
    esi = e.sr32(esp); esp += 4;
    s0 = ld(e.rf(ecx));
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ecx + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x535430 BSP_InterfaceView_DrawTargetOrtho: 132 lenh exe, ret 0x0
template <int PC, class E> CallRet l_535430(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x60u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u8 A = e.r8(esi + 0x4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_535611;
    eax = e.r32(esi + 0x138u);
    edi = e.r32(eax + 0x14u);
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_53545c;
    ecx = edi;
    { e.retslot(esp - 4, 0x53545cu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53545cu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_53545c:;
    ebx = edi + 0xccu;
    eax = ebx;
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(esi + 0x17cu, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_53547d;
    ecx = edi;
    { e.retslot(esp - 4, 0x53547du); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53547du, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_53547d:;
    x1 = X{{e.r32(esi + 0x17cu), 0u, 0u, 0u}};
    ecx = e.r32(esi + 0x178u);
    eax = ebx;
    x0 = X{{e.r32(eax + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x1.u[0]);
    x1 = X{{e.r32(esi + 0x18cu), 0u, 0u, 0u}};
    e.w32(esi + 0x180u, x0.u[0]);
    e.sw32(esp + 0x1cu, x1.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x30u);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5354c0u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x5354c0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    x0 = X{{e.r32(esi + 0x17cu), 0u, 0u, 0u}};
    ecx = e.r32(esi + 0x174u);
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x188u), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    x0 = X{{e.r32(esi + 0x180u), 0u, 0u, 0u}};
    e.sw32(esp + 0x20u, x0.u[0]);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x30u);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5354fcu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x5354fcu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_53550c;
    ecx = edi;
    { e.retslot(esp - 4, 0x53550cu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53550cu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_53550c:;
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    ebp = ebx;
    if (!zf) goto L_53551e;
    ecx = edi;
    { e.retslot(esp - 4, 0x53551eu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x53551eu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_53551e:;
    s0 = ld(e.rf(ebx + 0x20u));
    x1 = X{{0u, 0u, 0u, 0u}};
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.wf(eax, st32(s0));
    ecx = esp + 0x24u;
    s0 = ld(e.rf(ebx + 0x24u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.wf(eax + 0x4u, st32(s0));
    edx = esp + 0x34u;
    s0 = ld(e.rf(ebx + 0x28u));
    ecx = esp + 0x40u;
    e.wf(eax + 0x8u, st32(s0));
    x0 = X{{e.r32(ebp + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x1.u[0]);
    x1 = X{{e.r32(ebp + 0x38u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    x0 = X{{e.r32(0xce3d64u), 0u, 0u, 0u}};
    e.sw32(esp + 0x30u, x1.u[0]);
    e.sw32(esp + 0x38u, x0.u[0]);
    e.sw32(esp + 0x3cu, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x53557fu); CallRet r = e.call(0xb63f10u, ecx, A, 4, RET_EAX, edx); e.popchk(0x53557fu, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_Matrix_BuildLookAt
    ecx = e.r32(esi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x535588u); CallRet r = e.call(0xb71490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x535588u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Camera_SetViewMatrix
    s0 = ld(e.rf(esi + 0x34u));
    e.swf(esp + 0x10u, st32(s0));
    esp = (u32)(esp - 0x18u);
    s0 = ld(e.rf(esi + 0x30u));
    ecx = e.r32(esi + 0x10u);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(0xced55cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = s0;
    s2 = e.r64f(0xd7a280u);
    s1 = xmul<PC>(s1, s2);
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x28u, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0xcu, st32(s2));
    { double T = s1; s1 = s0; s0 = T; }
    s1 = -s1;
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s2 = xmul<PC>(s2, s0);
    e.swf(esp + 0x2cu, st32(s2));
    s2 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x4u, st32(s2));
    s1 = -s1;
    s0 = xmul<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0x535602u); CallRet r = e.call(0xaa2020u, ecx, A, 6, RET_EAX, edx); e.popchk(0x535602u, 6); eax = r.eax; edx = r.edx; esp += 24; }   // BSP_Camera_SetGuiOrthoProjection
    ecx = esi + 0x8u;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x60u);
    { e.ret_esp(esp + 4u); return e.call(0x93d250u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_Simple3dScene_SubmitRender
L_535611:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x60u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7d9ce0 BSP_PlaneFlightController_ReparentVelocity: 133 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7d9ce0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x18u);
    ebx = ecx;
    eax = e.r32(ebx + 0x8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax + 0x3cu);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7d9e70;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_7d9d99;
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7d9d13;
    ecx = edi;
    { e.retslot(esp - 4, 0x7d9d13u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d9d13u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7d9d13:;
    eax = edi + 0xccu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esi = ebx + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = esp + 0x18u;
    e.sw32(esp + 0x28u, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7d9d2eu); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7d9d2eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    s0 = ld(e.rf(eax));
    e.wf(esi, st32(s0));
    ecx = edi;
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    eax = esp + 0x10u;
    e.wf(esi + 0x8u, st32(s0));
    edx = e.r32(edi);
    edx = e.r32(edx + 0x34u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7d9d4cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7d9d4cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(eax));
    s0 = xadd<PC>(s0, ld(e.rf(esi)));
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x8u)));
    e.wf(esi + 0x8u, st32(s0));
    { u8 A = e.r8(edi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7d9d74;
    ecx = edi;
    { e.retslot(esp - 4, 0x7d9d74u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d9d74u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7d9d74:;
    eax = e.sr32(esp + 0x20u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esi = ebx + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7d9d89u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7d9d89u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    s0 = ld(e.rf(eax));
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x8u, st32(s0));
L_7d9d99:;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7d9e5d;
    eax = e.r32(ebp);
    edx = e.r32(eax + 0x34u);
    ecx = esp + 0x10u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7d9db0u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7d9db0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    s0 = ld(e.rf(ebx + 0x18u));
    s0 = xsub<PC>(s0, ld(e.rf(eax)));
    esi = ebx + 0x18u;
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(esi + 0x4u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + 0x8u)));
    e.wf(esi + 0x8u, st32(s0));
    { u8 A = e.r8(ebp + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7d9df4;
    ecx = ebp;
    { e.retslot(esp - 4, 0x7d9ddcu); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d9ddcu, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = ebp + 0xccu;
    ecx = ebp + 0x110u;
    e.w8(ebp + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x7d9df4u); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d9df4u, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_7d9df4:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    edi = ebp + 0x110u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7d9e08u); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7d9e08u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    s0 = ld(e.rf(eax));
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x8u, st32(s0));
    { u8 A = e.r8(ebp + 0x10cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7d9e3c;
    ecx = ebp;
    { e.retslot(esp - 4, 0x7d9e28u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d9e28u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
    edx = ebp + 0xccu;
    ecx = edi;
    e.w8(ebp + 0x10cu, 0x1u);
    { e.retslot(esp - 4, 0x7d9e3cu); CallRet r = e.call(0xb63d50u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d9e3cu, 0); edx = r.edx; }   // BSP_Matrix_BuildOrthogonalScaledAffineInverse
L_7d9e3c:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    esi = ebx + 0x24u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esi;
    ecx = esp + 0x18u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7d9e4du); CallRet r = e.call(0x42d0d0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7d9e4du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vector3f_TransformDirectionOptionalNormalize
    s0 = ld(e.rf(eax));
    e.wf(esi, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.wf(esi + 0x4u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x8u, st32(s0));
L_7d9e5d:;
    s0 = ld(e.rf(ebx + 0x18u));
    esi = e.sr32(esp); esp += 4;
    e.wf(ebx + 0x30u, st32(s0));
    s0 = ld(e.rf(ebx + 0x1cu));
    e.wf(ebx + 0x34u, st32(s0));
    s0 = ld(e.rf(ebx + 0x20u));
    e.wf(ebx + 0x38u, st32(s0));
L_7d9e70:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7c4850 BSP_PlaneClass_DeriveFlightConstants: 295 lenh exe, ret 0x0
template <int PC, class E> CallRet l_7c4850(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x4cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x20cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((!zf&&sf==of)) goto L_7c4873;
    { u32 V = 0xd05b08u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c4869u); CallRet r = e.call(0x4254b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c4869u, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_7c4873:;
    x1 = X{{e.r32(esi + 0x15cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c489b;
    { u32 V = 0xd05ae8u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c4891u); CallRet r = e.call(0x4254b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c4891u, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_7c489b:;
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x1f0u)); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7c48b8;
    { u32 V = 0xd05ad0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c48aeu); CallRet r = e.call(0x4254b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c48aeu, 0); edx = r.edx; }   // 
    esp = (u32)(esp + 0x4u);
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_7c48b8:;
    x1 = X{{e.r32(esi + 0x170u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c48d9;
    e.w32(esi + 0x170u, x1.u[0]);
L_7c48d9:;
    x2 = X{{e.r32(esi + 0x174u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c48f2;
    e.w32(esi + 0x174u, x1.u[0]);
L_7c48f2:;
    x1 = X{{e.r32(esi + 0x178u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c4913;
    x1 = X{{e.r32(0xcec724u), 0u, 0u, 0u}};
    e.w32(esi + 0x178u, x1.u[0]);
L_7c4913:;
    x1 = X{{e.r32(esi + 0x1bcu), 0u, 0u, 0u}};
    s0 = e.r64f(0xd7a308u);
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c4938;
    s1 = ld(e.rf(esi + 0x1a8u));
    s1 = xmul<PC>(s1, s0);
    e.wf(esi + 0x1bcu, st32(s1));
L_7c4938:;
    x1 = X{{e.r32(esi + 0x1c0u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c4957;
    s1 = ld(e.rf(esi + 0x1acu));
    s1 = xmul<PC>(s1, s0);
    e.wf(esi + 0x1c0u, st32(s1));
L_7c4957:;
    x1 = X{{e.r32(esi + 0x1c4u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_7c4976;
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x1b0u)));
    e.wf(esi + 0x1c4u, st32(s0));
    goto L_7c4978;
L_7c4976:;
L_7c4978:;
    s0 = ld(e.rf(esi + 0x188u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xcu, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x164u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = xdiv<PC>(s0, s2);
    s0 = xdiv<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x50cu, st32(s0));
    s1 = ld(e.rf(esi + 0x1dcu));
    s1 = xadd<PC>(s1, e.r64f(0xd7a210u));
    s0 = xmul<PC>(s0, s1);
    s0 = xdiv<PC>(e.r64f(0xcf9058u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x10u, st32(s0));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x10u));
    e.w32(esi + 0x524u, x0.u[0]);
    e.wf(esi + 0x504u, st32(s0));
    e.w32(esi + 0x520u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1ccu), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0xcu, st32(s0));
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x510u, x0.u[0]);
    x0 = X{{e.r32(esi + 0x1d0u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x1f0u));
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    e.w32(esi + 0x514u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c4a44u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7c4a44u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    e.wf(esi + 0x518u, st32(s0));
    s0 = ld(e.rf(esi + 0x1f0u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = xmul<PC>(s0, e.r64f(0xceffa0u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c4a67u); CallRet r = e.call(0x412e20u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7c4a67u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_TangentX87Float
    x0 = X{{e.r32(esi + 0x200u), 0u, 0u, 0u}};
    e.wf(esi + 0x51cu, st32(s0));
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x10u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0xcu, st32(s0));
    x0 = X{{e.r32(esi + 0x200u), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x10u, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
    x2 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x528u, x0.u[0]);
    e.w32(esi + 0x52cu, x2.u[0]);
    e.w32(esi + 0x530u, x1.u[0]);
    x1 = X{{e.r32(esi + 0x204u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x1.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0xcu, st32(s0));
    x2 = X{{e.r32(esi + 0x204u), 0u, 0u, 0u}};
    x1 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x2.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x10u, st32(s0));
    x2 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(esi + 0x53cu, x1.u[0]);
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x534u, x0.u[0]);
    e.w32(esi + 0x538u, x2.u[0]);
    e.w32(esi + 0x4fcu, 0x0u);
    e.sw32(esp + 0x18u, x1.u[0]);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x20u, x0.u[0]);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x28u, x0.u[0]);
    e.sw32(esp + 0x2cu, x1.u[0]);
    e.sw32(esp + 0x30u, x0.u[0]);
    e.sw32(esp + 0x34u, x0.u[0]);
    eax = esp + 0x18u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x27cu;
    e.sw32(esp + 0x3cu, x0.u[0]);
    e.sw32(esp + 0x40u, x0.u[0]);
    e.sw32(esp + 0x44u, x1.u[0]);
    e.sw32(esp + 0x48u, x0.u[0]);
    e.sw32(esp + 0x4cu, x0.u[0]);
    e.sw32(esp + 0x50u, x0.u[0]);
    e.sw32(esp + 0x54u, x0.u[0]);
    e.sw32(esp + 0x58u, x1.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c4b9au); CallRet r = e.call(0x4134f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c4b9au, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Matrix_Copy4x4X87
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x2acu, x0.u[0]);
    x0 = X{{e.r32(0xceb4b4u), 0u, 0u, 0u}};
    e.w32(esi + 0x2b0u, x0.u[0]);
    x0 = X{{e.r32(0xce3854u), 0u, 0u, 0u}};
    e.w32(esi + 0x2b4u, x0.u[0]);
    { e.retslot(esp - 4, 0x7c4bcau); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c4bcau, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x24cu));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x184u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c4be9u); CallRet r = e.call(0x7d98f0u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7c4be9u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_PlaneClass_SolveMaxClimbAngle
    e.wf(esi + 0x1e4u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x18cu));
    ecx = esi;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c4c00u); CallRet r = e.call(0x7d98f0u, ecx, A, 1, RET_ST0, edx); e.popchk(0x7c4c00u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_PlaneClass_SolveMaxClimbAngle
    e.wf(esi + 0x1e8u, st32(s0));
    ecx = esi;
    s0 = ld(e.rf(esi + 0x1e4u));
    s0 = xmul<PC>(s0, e.r64f(0xceff98u));
    e.wf(esi + 0x1ecu, st32(s0));
    { e.retslot(esp - 4, 0x7c4c1fu); CallRet r = e.call(0x7db4d0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4c1fu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LeaderTurnRadius
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi + 0x26cu, st32(s0));
    s0 = xmul<PC>(s0, e.r64f(0xce3df0u));
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0x7c4c3cu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c4c3cu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    ecx = eax + 0x54cu;
    edx = esp + 0x14u;
    { e.retslot(esp - 4, 0x7c4c4bu); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4c4bu, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.wf(esi + 0x268u, st32(s0));
    x0 = X{{e.r32(esi + 0x198u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    ecx = esi;
    if (pf) goto L_7c4c75;
    { e.retslot(esp - 4, 0x7c4c6du); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4c6du, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    s0 = xmul<PC>(s0, e.r64f(0xd05ac8u));
    goto L_7c4c80;
L_7c4c75:;
    { e.retslot(esp - 4, 0x7c4c7au); CallRet r = e.call(0x7c47f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4c7au, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneClass_LevelFlightSpeed
    s0 = xmul<PC>(s0, e.r64f(0xce3d78u));
L_7c4c80:;
    edi = esi + 0x19cu;
    e.swf(esp + 0x14u, st32(s0));
    edx = esp + 0x14u;
    ecx = edi;
    { e.retslot(esp - 4, 0x7c4c95u); CallRet r = e.call(0x415510u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4c95u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MinFloatByRef
    e.wf(edi, st32(s0));
    { e.retslot(esp - 4, 0x7c4c9cu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c4c9cu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x24cu));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x184u)));
    e.swf(esp + 0x10u, st32(s0));
    { e.retslot(esp - 4, 0x7c4cb1u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7c4cb1u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(esi + 0x164u));
    edi = e.r32(esi + 0x50u);
    s1 = ld(e.rf(eax + 0x24cu));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s1 = xmul<PC>(s1, ld(e.rf(esi + 0x184u)));
    edi = (u32)(edi + 0x28u);
    edx = edi + 0xcu;
    ecx = esp + 0x14u;
    e.swf(esp + 0x14u, st32(s1));
    ebx = esi + 0x500u;
    s1 = ld(e.srf(esp + 0x14u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x10u)));
    s1 = xmul<PC>(s1, e.r64f(0xd05ac0u));
    s0 = xdiv<PC>(s0, s1);
    e.wf(esi + 0x1a0u, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    s0 = -s0;
    s0 = xsub<PC>(s0, ld(e.rf(esi + 0x194u)));
    e.wf(esi + 0x508u, st32(s0));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(edi)));
    e.sw32(esp + 0x14u, x0.u[0]);
    { e.retslot(esp - 4, 0x7c4d18u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4d18u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.wf(ebx, st32(s0));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(edi + 0x4u)));
    edx = edi + 0x10u;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x14u, x0.u[0]);
    { e.retslot(esp - 4, 0x7c4d39u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4d39u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.swf(esp + 0x14u, st32(s0));
    edx = esp + 0x14u;
    ecx = ebx;
    { e.retslot(esp - 4, 0x7c4d48u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4d48u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.wf(ebx, st32(s0));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(edi + 0x8u)));
    edx = edi + 0x14u;
    ecx = esp + 0x14u;
    e.sw32(esp + 0x14u, x0.u[0]);
    { e.retslot(esp - 4, 0x7c4d69u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4d69u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.swf(esp + 0x14u, st32(s0));
    edx = esp + 0x14u;
    ecx = ebx;
    { e.retslot(esp - 4, 0x7c4d78u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7c4d78u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    e.wf(ebx, st32(s0));
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = esi;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x4cu);
    { e.ret_esp(esp + 4u); return e.call(0x951f20u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_VehicleClass_DeriveConstantsDefault
}

// 0x4b62e0 BSP_Light_SetBaseDiffuse: 36 lenh exe, ret 0x4
template <int PC, class E> CallRet l_4b62e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    eax = e.sr32(esp + 0x14u);
    s0 = ld(e.rf(ecx + 0x1d8u));
    edx = e.r32(eax);
    e.swf(esp + 0x14u, st32(s0));
    e.w32(ecx + 0x1a4u, edx);
    edx = e.r32(eax + 0x4u);
    e.w32(ecx + 0x1a8u, edx);
    edx = e.r32(eax + 0x8u);
    e.w32(ecx + 0x1acu, edx);
    edx = e.r32(eax + 0xcu);
    e.w32(ecx + 0x1b0u, edx);
    s0 = ld(e.rf(eax));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4u, st32(s1));
    edx = e.sr32(esp + 0x4u);
    s1 = ld(e.rf(eax + 0x8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x8u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0xcu)));
    eax = e.sr32(esp);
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

// 0x7c1430 BSP_Plane_SetFlightState: 70 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7c1430(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 A = eax, B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    if (!zf) goto L_7c1444;
    e.w32(ecx + 0x9f0u, x0.u[0]);
L_7c1444:;
    edx = e.r32(ecx + 0x900u);
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7c1453;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7c1453:;
    x1 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(ecx + 0x900u, eax);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0xfffffffdu);
    ebx = 0u;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w32(ecx + 0xc04u, x1.u[0]);
    if (!(cf||zf)) goto L_7c1542;
    switch (e.r32(eax * 4 + 0x7c1550u)) { case 0x7c147fu: goto L_7c147f; case 0x7c14d0u: goto L_7c14d0; case 0x7c150au: goto L_7c150a; case 0x7c1532u: goto L_7c1532; default: return e.trap(0x7c1478u); }
L_7c147f:;
    eax = e.r32(ecx + 0x538u);
    x1 = X{{e.r32(eax + 0x198u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_7c1542;
    x0 = X{{e.r32(ecx + 0x908u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xce3850u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7c14b2;
    eax = 0x1u;
    goto L_7c14b4;
L_7c14b2:;
    eax = 0u;
L_7c14b4:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.w8(ecx + 0x904u, (u8)eax);
    e.w32(ecx + 0xc18u, 0x3u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c14cau); CallRet r = e.call(0x7c11e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c14cau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_NotifyFlightState
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7c14d0:;
    { u8 A = e.r8(ecx + 0x904u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.w8(ecx + 0x910u, (u8)ebx);
    if (zf) goto L_7c14e4;
    e.w8(ecx + 0x904u, (u8)ebx);
L_7c14e4:;
    { u32 A = edx, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c14f6;
    { u32 A = edx, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7c14f6;
    x0 = X{{e.r32(0xcfdeb0u), 0u, 0u, 0u}};
L_7c14f6:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.w32(ecx + 0x908u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c1504u); CallRet r = e.call(0x7c11e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c1504u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_NotifyFlightState
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7c150a:;
    { u8 A = e.r8(ecx + 0x904u), B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.w8(ecx + 0x910u, (u8)ebx);
    if (zf) goto L_7c151e;
    e.w8(ecx + 0x904u, (u8)ebx);
L_7c151e:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.w32(ecx + 0x90cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c152cu); CallRet r = e.call(0x7c11e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c152cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_NotifyFlightState
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7c1532:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(ecx + 0x9f0u, x0.u[0]);
L_7c1542:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7c1548u); CallRet r = e.call(0x7c11e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7c1548u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_NotifyFlightState
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x445940 BSP_WeatherConfig_Destroy: 86 lenh exe, ret 0x0
template <int PC, class E> CallRet l_445940(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5fe21u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    e.sw32(esp + 0xcu, edi);
    e.w32(edi, 0xce4934u);
    eax = e.r32(edi + 0x6cu);
    ecx = e.r32(eax);
    esi = edi + 0x68u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x20u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x34u, 0x2u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x445987u); CallRet r = e.call(0x444b10u, ecx, A, 5, RET_EAX, edx); e.popchk(0x445987u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // STL_StringScalarTree_EraseRange_N1C_00444B10
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445990u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x445990u, 0); eax = r.eax; edx = r.edx; }   // _free
    ebx = 0u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x60u);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x5cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x20u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x4459b8u); CallRet r = e.call(0x444b10u, ecx, A, 5, RET_EAX, edx); e.popchk(0x4459b8u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // STL_StringScalarTree_EraseRange_N1C_00444B10
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4459c1u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4459c1u, 0); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x3cu);
    ecx = e.r32(eax);
    esp = (u32)(esp + 0x4u);
    esi = edi + 0x38u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0x34u, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x4459e6u); CallRet r = e.call(0x444b10u, ecx, A, 5, RET_EAX, edx); e.popchk(0x4459e6u, 5); eax = r.eax; edx = r.edx; esp += 20; }   // STL_StringScalarTree_EraseRange_N1C_00444B10
    eax = e.r32(esi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4459efu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4459efu, 0); eax = r.eax; edx = r.edx; }   // _free
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    eax = e.r32(edi + 0x30u);
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_445a1d;
    edi = e.r32(edi + 0x2cu);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0x1u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445a16u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445a16u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445a1du); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445a1du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_445a1d:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x18u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x445a30 BSP_WeatherConfig_SetCurrentWeather: 59 lenh exe, ret 0x8
template <int PC, class E> CallRet l_445a30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5fe38u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = e.sr32(esp + 0x24u);
    ebp = e.sr32(esp + 0x20u);
    edi = esi + 0x2cu;
    eax = esp + 0x20u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0x0u);
    if (zf) goto L_445a84;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x445a70u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x445a70u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_445a84;
    eax = e.r32(edi);
    ecx = e.r32(edi + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445a81u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445a81u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_445a84:;
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445a91u); CallRet r = e.call(0x444be0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445a91u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeatherFloatMap_LookupOrInsert
    s0 = ld(e.rf(eax));
    e.wf(esi + 0x34u, st32(s0));
    eax = e.r32(0xe188a8u);
    eax = e.r32(eax + 0x1ed4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x445aa9u); CallRet r = e.call(0x445790u, ecx, A, 1, RET_EAX, edx); e.popchk(0x445aa9u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_WeatherConfig_ApplyCameraShake
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, 0xffffffffu);
    if (zf) goto L_445ac8;
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ebp = (u32)(ebp + 0x1u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445ac1u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445ac1u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x445ac8u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x445ac8u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_445ac8:;
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x475a20 BSP_cloud_mark_dirty_00475a20: 2 lenh exe, ret 0x0
template <int PC, class E> CallRet l_475a20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    e.w8(ecx + 0x1a8u, 0x1u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x476180 BSP_LogicalVertexStream_ReadColour: 66 lenh exe, ret 0x8
template <int PC, class E> CallRet l_476180(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool sf = false, of = false;
    u16 cw = PC == PC24 ? 0x007F : 0x027F;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.r32(ecx + 0xcu);
    edx = edx * e.sr32(esp + 0x8u);
    eax = e.r32(ecx + 0x34u);
    edx = (u32)(edx + e.r32(ecx + 0x8u));
    esp = (u32)(esp - 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((sf!=of)) goto L_4761a4;
    ecx = e.r32(edx + eax);
    eax = e.sr32(esp + 0xcu);
    e.w32(eax, ecx);
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_4761a4:;
    eax = e.r32(ecx + 0x38u);
    e.sw16(esp + 0x10u, cw);
    s0 = ld(e.rf(eax + edx));
    eax = (u32)e.sr16(esp + 0x10u);
    s1 = e.r64f(0xce4b48u);
    eax = (u32)(eax | 0xc00u);
    s0 = xmul<PC>(s0, s1);
    e.sw32(esp, eax);
    { double T = s1; s1 = s0; s0 = T; }
    cw = e.sr16(esp);
    e.sw32(esp, (u32)fist32rc(s1, cw));
    eax = (u32)e.sr8(esp);
    e.sw8(esp + 0x2u, (u8)eax);
    eax = e.r32(ecx + 0x3cu);
    cw = e.sr16(esp + 0x10u);
    s1 = ld(e.rf(eax + edx));
    e.sw16(esp + 0x10u, cw);
    s1 = xmul<PC>(s1, s0);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x4u, eax);
    cw = e.sr16(esp + 0x4u);
    e.sw32(esp + 0x4u, (u32)fist32rc(s1, cw));
    eax = (u32)e.sr8(esp + 0x4u);
    e.sw8(esp + 0x1u, (u8)eax);
    eax = e.r32(ecx + 0x40u);
    cw = e.sr16(esp + 0x10u);
    ecx = e.r32(ecx + 0x44u);
    s1 = ld(e.rf(eax + edx));
    e.sw16(esp + 0x10u, cw);
    s1 = xmul<PC>(s1, s0);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x4u, eax);
    cw = e.sr16(esp + 0x4u);
    e.sw32(esp + 0x4u, (u32)fist32rc(s1, cw));
    eax = (u32)e.sr8(esp + 0x4u);
    e.sw8(esp, (u8)eax);
    cw = e.sr16(esp + 0x10u);
    s0 = xmul<PC>(s0, ld(e.rf(ecx + edx)));
    e.sw16(esp + 0x10u, cw);
    eax = (u32)e.sr16(esp + 0x10u);
    eax = (u32)(eax | 0xc00u);
    e.sw32(esp + 0x4u, eax);
    eax = e.sr32(esp + 0xcu);
    cw = e.sr16(esp + 0x4u);
    e.sw32(esp + 0x4u, (u32)fist32rc(s0, cw));
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x4u));
    e.sw8(esp + 0x3u, (u8)edx);
    ecx = e.sr32(esp);
    cw = e.sr16(esp + 0x10u);
    e.w32(eax, ecx);
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x4becc0 BSP_RenderAliasIterator_Previous: 15 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4becc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4beccd;
    { e.retslot(esp - 4, 0x4beccdu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4beccdu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4beccd:;
    eax = e.r32(esi + 0x4u);
    eax = e.r32(eax + 0x4u);
    ecx = e.r32(esi);
    e.w32(esi + 0x4u, eax);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4bece2;
    { e.retslot(esp - 4, 0x4bece2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4bece2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4bece2:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4ccbd0 BSP_Game_RenderFoliageAndShadows: 52 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4ccbd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi + 0x19f0u);
    eax = e.r32(eax + 0xa8u);
    { u8 A = e.r8(eax + 0xccu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4ccbf0;
    eax = e.r32(eax + 0xd0u);
    goto L_4ccbf6;
L_4ccbf0:;
    eax = e.r32(eax + 0xc8u);
L_4ccbf6:;
    ecx = e.r32(esi + 0x19fcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xf8c274u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4ccc09u); CallRet r = e.call(0xaf0c50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4ccc09u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FoliageGroups_BuildVisibleSet
    eax = e.r32(0xf8c274u);
    e.w32(eax + 0x20u, (u32)(e.r32(eax + 0x20u) + 0x1u));
    { u32 A = e.r32(esi + 0x34u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ccc3c;
    { e.retslot(esp - 4, 0x4ccc1du); CallRet r = e.call(0x4c11f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ccc1du, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCommandQueue_GetSingleton
    ecx = eax;
    { e.retslot(esp - 4, 0x4ccc24u); CallRet r = e.call(0xb1bf90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ccc24u, 0); edx = r.edx; eax = r.eax; }   // BSP_RenderCommandQueue_GetRetentionControl
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4ccc3c;
    ecx = e.r32(0xf8d394u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0xcu);
    { e.retslot(esp - 4, 0x4ccc35u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ccc35u, 0); eax = r.eax; edx = r.edx; }   // 
    e.w32(esi + 0x34u, 0x1u);
L_4ccc3c:;
    ecx = e.r32(0xf88c20u);
    s0 = 0.0;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0xcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ccc4fu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x4ccc4fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(0xf88c20u);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x4u);
    { e.retslot(esp - 4, 0x4ccc5cu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ccc5cu, 0); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi + 0x19fcu);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(esi + 0x19f8u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ccc6eu); CallRet r = e.call(0xb7aab0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4ccc6eu, 0); edx = r.edx; eax = r.eax; }   // BSP_Light_GetShadowMapOwner
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ccc75u); CallRet r = e.call(0xa8f3b0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4ccc75u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ShadowMap_UpdateViewFromCamera
    ecx = e.r32(0xe198c4u);
    { e.retslot(esp - 4, 0x4ccc80u); CallRet r = e.call(0x68a0d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ccc80u, 0); eax = r.eax; edx = r.edx; }   // BSP_Game_SubmitMainSceneRender
    ecx = esi;
    { e.retslot(esp - 4, 0x4ccc87u); CallRet r = e.call(0x4ca1f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ccc87u, 0); eax = r.eax; edx = r.edx; }   // BSP_Game_FinishRenderFrame
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x4ce6f0 BSP_NativeRenderResourceAliasNode_AllocateCopy: 39 lenh exe, ret 0xc
template <int PC, class E> CallRet l_4ce6f0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc65a70u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(ebp - 0x10u, esp);
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4ce718u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x4ce718u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esi = eax;
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(ebp - 0x14u, esi);
    e.sw32(ebp - 0x4u, 0x0u);
    if (zf) goto L_4ce730;
    eax = e.sr32(ebp + 0x8u);
    e.w32(esi, eax);
L_4ce730:;
    eax = esi + 0x4u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4ce73c;
    ecx = e.sr32(ebp + 0xcu);
    e.w32(eax, ecx);
L_4ce73c:;
    edx = e.sr32(ebp + 0x10u);
    ecx = esi + 0x8u;
    { e.retslot(esp - 4, 0x4ce747u); CallRet r = e.call(0x44bcb0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4ce747u, 0); eax = r.eax; edx = r.edx; }   // BSP_NativeString_ConstructCopy
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0x4d26a0 BSP_RenderAliasList_InsertRange: 63 lenh exe, ret 0x1c
template <int PC, class E> CallRet l_4d26a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc65eb0u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x10u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(ebp + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x10u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(ebp + 0x14u);
    e.sw32(ebp - 0x10u, esp);
    e.sw32(ebp - 0x14u, ecx);
    e.sw32(ebp - 0x1cu, esi);
    e.sw32(ebp - 0x18u, edi);
    e.sw32(ebp - 0x4u, 0x0u);
    ebx = ebx;
L_4d26e0:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4d26e9;
    { u32 A = esi, B = (u32)(e.sr32(ebp + 0x18u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d26ee;
L_4d26e9:;
    { e.retslot(esp - 4, 0x4d26eeu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4d26eeu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4d26ee:;
    { u32 A = edi, B = (u32)(e.sr32(ebp + 0x1cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4d27a1;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_4d2700;
    { e.retslot(esp - 4, 0x4d2700u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4d2700u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4d2700:;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4d270a;
    { e.retslot(esp - 4, 0x4d270au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4d270au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4d270a:;
    ecx = e.sr32(ebp - 0x14u);
    eax = edi + 0x8u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ebx + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4d271bu); CallRet r = e.call(0x4ce6f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4d271bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_NativeRenderResourceAliasNode_AllocateCopy
    ecx = e.sr32(ebp - 0x14u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4d2727u); CallRet r = e.call(0x4ce780u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4d2727u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeAliasList_GrowCount
    edx = e.sr32(ebp + 0x10u);
    e.w32(ebx + 0x4u, esi);
    ecx = e.r32(esi + 0x4u);
    e.w32(ecx, esi);
    { u32 A = edi, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4d273c;
    { e.retslot(esp - 4, 0x4d273cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x4d273cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_4d273c:;
    edi = e.r32(edi);
    esi = e.sr32(ebp + 0x10u);
    e.sw32(ebp + 0x14u, edi);
    e.tick(); goto L_4d26e0;
L_4d27a1:;
    ecx = e.sr32(ebp - 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 32u); return CallRet{eax, 0.0, edx};
}

// 0x4e7220 BSP_SceneRecord_LoadCloudAreas: 132 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4e7220(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x44u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ebx = edx;
    ebp = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, ecx);
    e.w32(ebx + 0xc84u, ebp);
L_4e7235:;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x18u;
    { u32 V = 0xce8b98u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4e7245u); CallRet r = e.call(0x4e60e0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4e7245u, 0); eax = r.eax; edx = r.edx; }   // BSP_FormatString64
    esp = (u32)(esp + 0xcu);
    ecx = esp + 0x14u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e7256u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e7256u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4e73ee;
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e73ee;
    esi = e.r32(eax + 0xcu);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4e73ee;
    { u32 V = 0xce8b94u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e727fu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e727fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_4e73ee;
    eax = e.r32(ebx + 0xc84u);
    edx = eax + eax * 4;
    eax = (u32)(eax + 0x1u);
    { u32 V = 0xce8b8cu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    edi = ebx + edx * 8 + 0xc88u;
    e.w32(ebx + 0xc84u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e72aeu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e72aeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e72bb;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e72c0;
L_4e72bb:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e72c0:;
    { u32 V = 0xce8b84u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e72d0u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e72d0u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e72dd;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e72e2;
L_4e72dd:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e72e2:;
    { u32 V = 0xce8b7cu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e72f3u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e72f3u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e7300;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e7305;
L_4e7300:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e7305:;
    { u32 V = 0xce8b74u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x8u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e7316u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e7316u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e7323;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e7328;
L_4e7323:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e7328:;
    { u32 V = 0xce8b6cu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0xcu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e7339u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e7339u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e7346;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e734b;
L_4e7346:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e734b:;
    { u32 V = 0xce8b64u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x10u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e735cu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e735cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e7369;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e736e;
L_4e7369:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e736e:;
    { u32 V = 0xce8b94u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x14u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e737fu); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e737fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    eax = e.r32(eax + 0xcu);
    { u32 V = 0xce8b58u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x18u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e7391u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e7391u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e739e;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e73a3;
L_4e739e:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e73a3:;
    { u32 V = 0xce8b48u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x1cu, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e73b4u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e73b4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e73c1;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e73c6;
L_4e73c1:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e73c6:;
    { u32 V = 0xce8b3cu; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.w32(edi + 0x20u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x4e73d7u); CallRet r = e.call(0x8f2260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x4e73d7u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ScenePropertyBag_Find
    { u32 A = e.r32(eax + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_4e73e4;
    x0.u[0] = bitsf((float)(i32)(e.r32(eax + 0xcu)));
    goto L_4e73e9;
L_4e73e4:;
    x0 = X{{e.r32(eax + 0xcu), 0u, 0u, 0u}};
L_4e73e9:;
    e.w32(edi + 0x24u, x0.u[0]);
L_4e73ee:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(0x5u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_4e7235; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ecx = ebx;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x44u);
    { e.ret_esp(esp + 4u); return e.call(0x4ba870u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp BSP_SceneRecord_ScatterClouds
}

// 0x542380 BSP_DebugTextList_Render: 123 lenh exe, ret 0x0
template <int PC, class E> CallRet l_542380(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x24u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if ((zf||sf!=of)) goto L_542397;
    eax = e.r32(esi + 0x20u);
    ecx = e.r32(eax);
    { u32 V = 0xcedd34u; esp -= 4; e.sw32(esp, V); }
    goto L_5423a1;
L_542397:;
    ecx = e.r32(esi + 0x20u);
    ecx = e.r32(ecx);
    { u32 V = 0xcedd28u; esp -= 4; e.sw32(esp, V); }
L_5423a1:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x5423a6u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x5423a6u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    { u8 A = e.r8(esi + 0x2cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_5423bc;
    edx = e.r32(esi + 0x20u);
    ecx = e.r32(edx);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5423bau); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x5423bau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_5423ca;
L_5423bc:;
    eax = e.r32(esi + 0x20u);
    ecx = e.r32(eax);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x34u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5423cau); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x5423cau, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_5423ca:;
    ecx = e.r32(esi + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = 0x1u;
    ecx = (u32)(ecx - edi);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_54242d;
L_5423e0:;
    edx = e.r32(esi + 0x24u);
    eax = edi + edx;
    ecx = eax - 0x1u;
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_54242d;
    edx = e.r32(esi + 0xcu);
    eax = edx + eax * 8 - 0x8u;
    eax = e.r32(eax + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_542401;
    eax = 0xe192f0u;
L_542401:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(esi + 0x20u);
    ecx = e.r32(eax + edi * 4);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x54240fu); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x54240fu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    ecx = e.r32(esi + 0x20u);
    ecx = e.r32(ecx + edi * 4);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x50u);
    eax = esi + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x542420u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x542420u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = e.r32(esi + 0x4u);
    edi = (u32)(edi + 0x1u);
    eax = (u32)(eax - 0x1u);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_5423e0; }
L_54242d:;
    ecx = e.r32(esi + 0x24u);
    edx = edi + ecx - 0x1u;
    { u32 A = edx, B = (u32)(e.r32(esi + 0x10u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if ((sf==of)) goto L_542448;
    eax = e.r32(esi + 0x20u);
    ecx = e.r32(eax + edi * 4);
    { u32 V = 0xcedd1cu; esp -= 4; e.sw32(esp, V); }
    goto L_542453;
L_542448:;
    ecx = e.r32(esi + 0x20u);
    ecx = e.r32(ecx + edi * 4);
    { u32 V = 0xcedd28u; esp -= 4; e.sw32(esp, V); }
L_542453:;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x542458u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x542458u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    { u8 A = e.r8(esi + 0x2cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_54246f;
    edx = e.r32(esi + 0x20u);
    ecx = e.r32(edx + edi * 4);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x54246du); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x54246du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    goto L_54247e;
L_54246f:;
    eax = e.r32(esi + 0x20u);
    ecx = e.r32(eax + edi * 4);
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x34u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x54247eu); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x54247eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_54247e:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) goto L_5424a0;
L_542486:;
    ecx = e.r32(esi + 0x20u);
    ecx = e.r32(ecx + edi * 4);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce3a0cu; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x542498u); CallRet r = e.call(0xabbe50u, ecx, A, 2, RET_EAX, edx); e.popchk(0x542498u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GuiText_SetLocalisedCString
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_542486; }
L_5424a0:;
    { u32 A = e.r32(esi + 0x10u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    if ((zf||sf!=of)) goto L_5424c5;
    { u32 A = e.r32(esi + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_5424c5;
    edx = e.r32(esi + 0x28u);
    edx = (u32)(edx - e.r32(esi + 0x24u));
    eax = e.r32(esi + 0x20u);
    ecx = e.r32(eax + edx * 4 + 0x4u);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x50u);
    eax = esi + 0x40u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5424c5u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x5424c5u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_5424c5:;
    ecx = e.r32(esi + 0x18u);
    eax = e.r32(ecx);
    edx = e.r32(eax + 0x34u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x5424d1u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x5424d1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6f0c30 BSP_FogCloudModel_ScalarDeletingDestructor: 11 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6f0c30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x6f0c38u); CallRet r = e.call(0xb750c0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f0c38u, 0); eax = r.eax; edx = r.edx; }   // BSP_Model_Destroy
    { u8 A = e.sr8(esp + 0x8u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6f0c4a;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    ecx = 0xe199b0u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f0c4au); CallRet r = e.call(0x6f03a0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f0c4au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FogCloudModelPool_ReturnSlot
L_6f0c4a:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x6fd660 BSP_DepthChargeShot_WaterEntry: 175 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6fd660(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = 1.0;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    eax = e.r32(edi);
    edx = e.r32(eax + 0x20u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd676u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd676u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u8 A = e.r8(edi + 0x44u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fd89a;
    esi = e.r32(edi + 0x4u);
    ecx = edi + 0x8u;
    { e.retslot(esp - 4, 0x6fd68bu); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x6fd68bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0xecu));
    s1 = ld(e.srf(esp + 0x10u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_6fd746;
    s0 = ld(e.rf(edi + 0xcu));
    s1 = ld(e.rf(esi + 0xf0u));
    s1 = -s1;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_6fd746;
    eax = e.sr32(esp + 0x28u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd6c4u); CallRet r = e.call(0x6e6450u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd6c4u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ProjectileShot_SetWaterMode
    ecx = e.r32(esi + 0xe8u);
    ebx = esi + 0xe8u;
    { u32 A = ecx; u32 R = (u32)(0u - A); cf = A != 0; ecx = R; }
    ecx = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = ecx, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6fd89a;
    { u8 A = e.r8(edi - 0x248u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = edi - 0x310u;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_6fd6fa;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6fd6fau); CallRet r = e.call(0x414db0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6fd6fau, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fd6fa:;
    edx = e.r32(0xe188a8u);
    eax = esi + 0xccu;
    esi = e.r32(edx + 0x19ecu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp;
    e.sw32(esp + 0x20u, esp);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd71au); CallRet r = e.call(0x440490u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd71au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = esi;
    ecx = esp + 0x38u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6fd725u); CallRet r = e.call(0x868420u, ecx, A, 4, RET_EAX, edx); e.popchk(0x6fd725u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PointEffect_CreateFromMatrix
    esi = e.r32(eax);
    ecx = esp + 0x28u;
    { e.retslot(esp - 4, 0x6fd730u); CallRet r = e.call(0x440a30u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fd730u, 0); eax = r.eax; edx = r.edx; }   // BSP_RefPtrSlot_Release
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6fd89a;
    e.w8(esi + 0x9u, 0x1u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_6fd746:;
    eax = e.r32(esi + 0x24u);
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    { u32 A = eax, B = (u32)(0xe17bf8u); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    ebx = 0x1u;
    if (zf) goto L_6fd869;
    { u8 A = e.r8(edi - 0x248u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    esi = edi - 0x310u;
    if (!zf) goto L_6fd773;
    ecx = esi;
    { e.retslot(esp - 4, 0x6fd773u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fd773u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fd773:;
    s0 = ld(e.rf(esi + 0xfcu));
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.wf(eax, st32(s0));
    e.sw32(esp + 0x1cu, esp);
    s0 = ld(e.rf(esi + 0x100u));
    esp = (u32)(esp - 0xcu);
    e.wf(eax + 0x4u, st32(s0));
    ecx = esp + 0x30u;
    s0 = ld(e.rf(esi + 0x104u));
    e.sw32(esp + 0x28u, esp);
    e.wf(eax + 0x8u, st32(s0));
    eax = esp;
    s0 = ld(e.rf(edi + 0x60u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(edi + 0x64u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(edi + 0x68u));
    e.wf(eax + 0x8u, st32(s0));
    edx = e.r32(0xe188a8u);
    ecx = e.r32(edx + 0x19f0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20), e.sr32(esp + 24)}; e.retslot(esp - 4, 0x6fd7c6u); CallRet r = e.call(0x78d1b0u, ecx, A, 7, RET_EAX, edx); e.popchk(0x6fd7c6u, 7); eax = r.eax; edx = r.edx; esp += 28; }   // BSP_GameWorld_BisectWaterCrossing
    e.w8(esi + 0xc8u, (u8)ebx);
    e.w8(esi + 0x10cu, 0x0u);
    s0 = ld(e.rf(eax));
    e.wf(esi + 0xfcu, st32(s0));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x4u));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.wf(esi + 0x100u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    e.wf(esi + 0x104u, st32(s0));
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fd801;
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6fd801u); CallRet r = e.call(0x414db0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6fd801u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_6fd801:;
    eax = esi + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(0xe188a8u);
    esi = e.r32(eax + 0x19ecu);
    eax = e.r32(edi + 0x4u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x24u);
    ecx = esp;
    e.w32(ecx, 0x0u);
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x24u, esp);
    if (zf) goto L_6fd838;
    e.w32(ecx, eax);
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd838u); CallRet r = e.call(e.r32(0xce221cu), ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd838u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_6fd838:;
    edx = esi;
    ecx = esp + 0x20u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6fd843u); CallRet r = e.call(0x868420u, ecx, A, 4, RET_EAX, edx); e.popchk(0x6fd843u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_PointEffect_CreateFromMatrix
    esi = e.r32(eax);
    eax = e.sr32(esp + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6fd866;
    ebp = eax;
    eax = (u32)(eax + 0x4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd859u); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd859u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6fd866;
    edx = e.r32(ebp);
    eax = e.r32(edx);
    ecx = ebp;
    { e.retslot(esp - 4, 0x6fd866u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fd866u, 0); eax = r.eax; edx = r.edx; }   // 
L_6fd866:;
    e.w8(esi + 0x9u, (u8)ebx);
L_6fd869:;
    ecx = e.r32(0xe188a8u);
    { u32 A = e.r32(ecx + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6fd88e;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = edi - 0x310u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd884u); CallRet r = e.call(0x926d90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd884u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_MissionEntity_Kill
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_6fd88e:;
    edx = e.sr32(esp + 0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fd89au); CallRet r = e.call(0x6e6450u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fd89au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_ProjectileShot_SetWaterMode
L_6fd89a:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x708120 FishSchoolModel_Render_00708120: 419 lenh exe, ret 0x10
template <int PC, class E> CallRet l_708120(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x80u);
    eax = e.sr32(esp + 0x84u);
    eax = e.r32(eax + 0x8u);
    { u32 A = e.r32(eax + 0x198u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = ecx;
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x18u, eax);
    if (zf) goto L_7086b4;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.r32(0xe188a8u);
    s0 = ld(e.rf(ecx + 0x21f0u));
    ecx = e.r32(ebp + 0x184u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x708163u); CallRet r = e.call(0x707b00u, ecx, A, 1, RET_EAX, edx); e.popchk(0x708163u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FishSchoolModel_UpdateCameraFade
    x0 = X{{e.r32(ebp + 0xacu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_7086b4;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x708188u); CallRet r = e.call(0xb74640u, ecx, A, 1, RET_EAX, edx); e.popchk(0x708188u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_GeneratedModel_GetGeometry
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x708191u); CallRet r = e.call(0xb73260u, ecx, A, 1, RET_EAX, edx); e.popchk(0x708191u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Geometry_GetVertexStream
    esi = eax;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x10u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7081a2u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0x7081a2u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    eax = e.r32(ebp + 0x184u);
    x0 = X{{e.r32(eax + 0x2cu), 0u, 0u, 0u}};
    edx = e.r32(eax + 0x4u);
    edi = e.r32(eax + 0x64u);
    e.sw32(esp + 0x20u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x34u), 0u, 0u, 0u}};
    ebx = 0u;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, edx);
    if ((zf||sf!=of)) goto L_7083a5;
    x1 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x78u, x1.u[0]);
    e.sw32(esp + 0x7cu, x0.u[0]);
    e.sw32(esp + 0x80u, x1.u[0]);
    ebp = edx;
L_7081f4:;
    s0 = ld(e.srf(esp + 0x20u));
    ecx = esp + 0x3cu;
    s1 = ld(e.rf(edi + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = xmul<PC>(s1, s0);
    edx = esp + 0x7cu;
    ecx = esp + 0x88u;
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(edi + 0x1cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x44u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x20u)));
    e.swf(esp + 0x48u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x708226u); CallRet r = e.call(0x4f9b30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x708226u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_Cross
    edx = esp + 0x84u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x40u;
    ecx = esp + 0x34u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x70823bu); CallRet r = e.call(0x4f9b30u, ecx, A, 1, RET_EAX, edx); e.popchk(0x70823bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_Vector3f_Cross
    ecx = esp + 0x30u;
    { e.retslot(esp - 4, 0x708244u); CallRet r = e.call(0x42b260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x708244u, 0); eax = r.eax; edx = r.edx; }   // BSP_Geometry_NormalizeVectorWithFloor
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x28u));
    eax = e.r32(esi + 0xcu);
    s2 = s1;
    eax = eax * ebx;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xmul<PC>(s1, s0);
    eax = (u32)(eax + e.r32(esi + 0x10u));
    e.swf(esp + 0x34u, st32(s1));
    ebx = (u32)(ebx + 0x1u);
    eax = (u32)(eax + e.r32(esi + 0x8u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.rf(edi));
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    e.wf(eax + 0x8u, st32(s0));
    eax = e.r32(esi + 0xcu);
    s0 = ld(e.rf(edi));
    eax = eax * ebx;
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = s1;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(edi + 0x4u));
    s2 = ld(e.srf(esp + 0x40u));
    eax = (u32)(eax + e.r32(esi + 0x10u));
    s3 = s2;
    s1 = xadd<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    eax = (u32)(eax + e.r32(esi + 0x8u));
    e.swf(esp + 0x4cu, st32(s2));
    ebx = (u32)(ebx + 0x1u);
    s2 = ld(e.rf(edi + 0x8u));
    s3 = ld(e.srf(esp + 0x44u));
    s4 = s3;
    s2 = xadd<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x50u, st32(s3));
    s3 = ld(e.srf(esp + 0x48u));
    e.wf(eax, st32(s3));
    s3 = ld(e.srf(esp + 0x4cu));
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.srf(esp + 0x50u));
    e.wf(eax + 0x8u, st32(s3));
    s3 = ld(e.rf(edi));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x54u, st32(s2));
    s1 = xadd<PC>(s1, ld(e.rf(edi + 0x4u)));
    e.swf(esp + 0x58u, st32(s1));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0x8u)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s1 = ld(e.srf(esp + 0x30u));
    eax = e.r32(esi + 0xcu);
    s2 = s1;
    eax = eax * ebx;
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x60u, st32(s1));
    s1 = ld(e.srf(esp + 0x58u));
    s2 = ld(e.srf(esp + 0x34u));
    s3 = s2;
    eax = (u32)(eax + e.r32(esi + 0x10u));
    s1 = xadd<PC>(s1, s3);
    { double T = s2; s2 = s1; s1 = T; }
    ebx = (u32)(ebx + 0x1u);
    eax = (u32)(eax + e.r32(esi + 0x8u));
    e.swf(esp + 0x64u, st32(s2));
    edi = (u32)(edi + 0x28u);
    s2 = ld(e.srf(esp + 0x5cu));
    s3 = ld(e.srf(esp + 0x38u));
    s4 = s3;
    s2 = xadd<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x68u, st32(s3));
    s3 = ld(e.srf(esp + 0x60u));
    e.wf(eax, st32(s3));
    s3 = ld(e.srf(esp + 0x64u));
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.srf(esp + 0x68u));
    e.wf(eax + 0x8u, st32(s3));
    eax = e.r32(esi + 0xcu);
    s3 = ld(e.rf(edi - 0x28u));
    eax = eax * ebx;
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x6cu, st32(s2));
    s1 = xadd<PC>(s1, ld(e.rf(edi - 0x24u)));
    eax = (u32)(eax + e.r32(esi + 0x10u));
    e.swf(esp + 0x70u, st32(s1));
    ebx = (u32)(ebx + 0x1u);
    eax = (u32)(eax + e.r32(esi + 0x8u));
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    s0 = xadd<PC>(s0, ld(e.rf(edi - 0x20u)));
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x74u));
    e.wf(eax + 0x8u, st32(s0));
    if (!zf) { e.tick(); goto L_7081f4; }
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = e.sr32(esp + 0x1cu);
    ebp = e.sr32(esp + 0x2cu);
L_7083a5:;
    ecx = e.sr32(esp + 0x24u);
    { u8 A = e.r8(ecx + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_7083c0;
    { e.retslot(esp - 4, 0x7083b4u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7083b4u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    edx = e.sr32(esp + 0x1cu);
L_7083c0:;
    eax = e.r32(ebp + 0x184u);
    eax = e.r32(eax + 0x64u);
    ecx = 0u;
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_70866e;
    s0 = e.r64f(0xcfd408u);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0xffu);
    s1 = e.r64f(0xce4b48u);
    e.sw8(esp + 0x13u, (u8)ebx);
    e.sw8(esp + 0x17u, (u8)ebx);
    e.sw8(esp + 0x1bu, (u8)ebx);
    e.sw8(esp + 0x1fu, (u8)ebx);
    ebp = eax + 0x20u;
    e.sw32(esp + 0x28u, edx);
L_7083f8:;
    eax = e.sr32(esp + 0x24u);
    s2 = ld(e.rf(ebp - 0x4u));
    s2 = xmul<PC>(s2, ld(e.rf(eax + 0x114u)));
    edi = e.r32(esi + 0xcu);
    s3 = ld(e.rf(ebp - 0x8u));
    edx = e.r32(esi + 0x34u);
    edi = edi * ecx;
    s3 = xmul<PC>(s3, ld(e.rf(eax + 0x110u)));
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x118u));
    s3 = xmul<PC>(s3, ld(e.rf(ebp)));
    s2 = xadd<PC>(s2, s3);
    edi = (u32)(edi + e.r32(esi + 0x8u));
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    s2 = xmul<PC>(s2, s2);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    s2 = xmul<PC>(s2, s0);
    s2 = xsub<PC>(s1, s2);
    e.swf(esp + 0x20u, st32(s2));
    eax = (u32)ftol_sse(ld(fbits(e.sr32(esp + 0x20u))));
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x12u, (u8)eax);
    e.sw8(esp + 0x11u, (u8)eax);
    e.sw8(esp + 0x10u, (u8)ebx);
    if ((sf!=of)) goto L_708462;
    ebx = e.sr32(esp + 0x10u);
    e.w32(edi + edx, ebx);
    goto L_7084bd;
L_708462:;
    edx = (u32)(u8)eax;
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x38u);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = (u32)e.sr8(esp + 0x11u);
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x3cu);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = (u32)(u8)ebx;
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x40u);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = e.r32(esi + 0x44u);
    e.w32(edi + edx, x0.u[0]);
L_7084bd:;
    edi = e.r32(esi + 0xcu);
    edx = e.r32(esi + 0x34u);
    ecx = (u32)(ecx + 0x1u);
    edi = edi * ecx;
    edi = (u32)(edi + e.r32(esi + 0x8u));
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x16u, (u8)eax);
    e.sw8(esp + 0x15u, (u8)eax);
    e.sw8(esp + 0x14u, (u8)ebx);
    if ((sf!=of)) goto L_7084e7;
    ebx = e.sr32(esp + 0x14u);
    e.w32(edi + edx, ebx);
    goto L_708542;
L_7084e7:;
    edx = (u32)(u8)eax;
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x38u);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = (u32)e.sr8(esp + 0x15u);
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x3cu);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = (u32)(u8)ebx;
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x40u);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = e.r32(esi + 0x44u);
    e.w32(edi + edx, x0.u[0]);
L_708542:;
    edi = e.r32(esi + 0xcu);
    edx = e.r32(esi + 0x34u);
    ecx = (u32)(ecx + 0x1u);
    edi = edi * ecx;
    edi = (u32)(edi + e.r32(esi + 0x8u));
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x1au, (u8)eax);
    e.sw8(esp + 0x19u, (u8)eax);
    e.sw8(esp + 0x18u, (u8)ebx);
    if ((sf!=of)) goto L_70856c;
    ebx = e.sr32(esp + 0x18u);
    e.w32(edi + edx, ebx);
    goto L_7085c7;
L_70856c:;
    edx = (u32)(u8)eax;
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x38u);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = (u32)e.sr8(esp + 0x19u);
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x3cu);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = (u32)(u8)ebx;
    e.sw32(esp + 0x20u, edx);
    edx = e.r32(esi + 0x40u);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edi + edx, st32(s2));
    edx = e.r32(esi + 0x44u);
    e.w32(edi + edx, x0.u[0]);
L_7085c7:;
    edx = e.r32(esi + 0x34u);
    ecx = (u32)(ecx + 0x1u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    e.sw8(esp + 0x1eu, (u8)eax);
    e.sw8(esp + 0x1du, (u8)ebx);
    e.sw8(esp + 0x1cu, (u8)eax);
    if ((sf!=of)) goto L_7085f1;
    eax = e.r32(esi + 0xcu);
    edi = e.sr32(esp + 0x1cu);
    eax = eax * ecx;
    eax = (u32)(eax + e.r32(esi + 0x8u));
    e.w32(eax + edx, edi);
    goto L_708655;
L_7085f1:;
    eax = (u32)(u8)eax;
    e.sw32(esp + 0x20u, eax);
    edx = e.r32(esi + 0xcu);
    eax = e.r32(esi + 0x38u);
    edx = edx * ecx;
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    edx = (u32)(edx + e.r32(esi + 0x8u));
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edx + eax, st32(s2));
    eax = (u32)(u8)ebx;
    e.sw32(esp + 0x20u, eax);
    eax = e.r32(esi + 0x3cu);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edx + eax, st32(s2));
    eax = (u32)e.sr8(esp + 0x1cu);
    e.sw32(esp + 0x20u, eax);
    eax = e.r32(esi + 0x40u);
    s2 = (double)(i32)e.sr32(esp + 0x20u);
    s2 = xdiv<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.wf(edx + eax, st32(s2));
    eax = e.r32(esi + 0x44u);
    e.w32(edx + eax, x0.u[0]);
L_708655:;
    ecx = (u32)(ecx + 0x1u);
    ebp = (u32)(ebp + 0x28u);
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x28u, R); (void)R; }
    if (!zf) { e.tick(); goto L_7083f8; }
    ebp = e.sr32(esp + 0x2cu);
L_70866e:;
    edx = e.r32(esi);
    eax = e.r32(edx + 0x14u);
    ecx = esi;
    { e.retslot(esp - 4, 0x708677u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x708677u, 0); eax = r.eax; edx = r.edx; }   // 
    s0 = (double)(i32)e.sr32(esp + 0xa0u);
    ecx = e.sr32(esp + 0xa0u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    if ((sf==of)) goto L_708691;
    s0 = xadd<PC>(s0, ld(e.rf(0xce3978u)));
L_708691:;
    edx = e.sr32(esp + 0x98u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = ebp;
    s0 = ld(e.srf(esp + 0xa4u));
    e.swf(esp, st32(s0));
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x7086b1u); CallRet r = e.call(0xb748e0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x7086b1u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_NativeGeneratedModel_Render
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_7086b4:;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x80u);
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x78d5d0 BSP_OceanEnvironment_Destruct: 62 lenh exe, ret 0x0
template <int PC, class E> CallRet l_78d5d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8ac48u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xcu, esi);
    e.w32(esi, 0xd04390u);
    edi = e.r32(esi + 0xb4u);
    ebx = 0u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ebx);
    if (zf) goto L_78d621;
    eax = edi + 0x4u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78d60fu); CallRet r = e.call(e.r32(0xce2220u), ecx, A, 1, RET_EAX, edx); e.popchk(0x78d60fu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_78d61b;
    edx = e.r32(edi);
    eax = e.r32(edx);
    ecx = edi;
    { e.retslot(esp - 4, 0x78d61bu); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x78d61bu, 0); eax = r.eax; edx = r.edx; }   // 
L_78d61b:;
    e.w32(esi + 0xb4u, ebx);
L_78d621:;
    eax = e.r32(esi + 0xa8u);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_78d63e;
    edx = e.r32(eax + 0x4u);
    ecx = eax + 0x4u;
    eax = e.r32(edx + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78d638u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x78d638u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0xa8u, ebx);
L_78d63e:;
    ecx = e.r32(esi + 0xacu);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_78d657;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78d651u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x78d651u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0xacu, ebx);
L_78d657:;
    ecx = e.r32(esi + 0xb0u);
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_78d670;
    edx = e.r32(ecx);
    eax = e.r32(edx + 0x4u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x78d66au); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x78d66au, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(esi + 0xb0u, ebx);
L_78d670:;
    ecx = esi;
    e.sw32(esp + 0x18u, 0xffffffffu);
    { e.retslot(esp - 4, 0x78d67fu); CallRet r = e.call(0xbd30f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x78d67fu, 0); edx = r.edx; }   // BSP_RefCounted_DestroyBase_00bd30f0
    ecx = e.sr32(esp + 0x10u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7cba50 BSP_Plane_WaterSurfaceStep: 361 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7cba50(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc8ca78u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x4cu);
    s0 = ld(e.srf(esp + 0x5cu));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    ebx = e.r32(esi + 0x538u);
    edx = e.r32(eax + 0x1ecu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x24u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7cba89u); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x7cba89u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { e.retslot(esp - 4, 0x7cba8eu); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7cba8eu, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    edi = eax;
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(esi + 0x5du));
    edi = (u32)(edi + 0x210u);
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, edi);
    if (zf) goto L_7cbbe7;
    eax = e.r32(0xe188a8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbabb;
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbbe7;
L_7cbabb:;
    { u8 A = e.r8(esi + 0x911u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbbe7;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbad8;
    ecx = esi;
    { e.retslot(esp - 4, 0x7cbad8u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7cbad8u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7cbad8:;
    x0 = X{{e.r32(0xce3854u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(esi + 0x100u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7cbbe7;
    eax = e.r32(esi);
    edx = e.r32(eax + 0x204u);
    ecx = esi;
    { e.retslot(esp - 4, 0x7cbaf9u); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7cbaf9u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    s1 = ld(e.rf(ebx + 0x19cu));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7cbb90;
    s0 = ld(e.rf(esi + 0xaccu));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.rf(edi + 0xa4u));
    s1 = -s1;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7cbb90;
    x0 = X{{e.r32(esi + 0xc64u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x14u));
    e.sw32(esp + 0xcu, x0.u[0]);
    s1 = ld(e.rf(edi + 0xa8u));
    s1 = -s1;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7cbb90;
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edi + 0xacu));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7cbb90;
    x0 = X{{e.r32(esi + 0xc68u), 0u, 0u, 0u}};
    s0 = ld(e.rf(edi + 0xb0u));
    e.sw32(esp + 0x14u, x0.u[0]);
    eax = e.sr32(esp + 0x14u);
    eax = (u32)(eax & 0x7fffffffu);
    e.sw32(esp + 0x14u, eax);
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7cbbe7;
L_7cbb90:;
    { u32 V = 0xd05a10u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x1cu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7cbb9eu); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x7cbb9eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(esi);
    edx = e.r32(edx + 0x194u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x1cu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x68u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7cbbb9u); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x7cbbb9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x1cu);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, 0xffffffffu);
    if (zf) goto L_7cbbe0;
    eax = e.sr32(esp + 0x18u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7cbbd9u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7cbbd9u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7cbbe0u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7cbbe0u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_7cbbe0:;
    e.w8(esi + 0x911u, 0x1u);
L_7cbbe7:;
    { u8 A = e.r8(esi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbc17;
    ebx = esi + 0xab0u;
    ecx = ebx;
    { e.retslot(esp - 4, 0x7cbbfau); CallRet r = e.call(0x7d7a80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7cbbfau, 0); edx = r.edx; eax = r.eax; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbc17;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    ecx = ebx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7cbc07u); CallRet r = e.call(0x7d8180u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7cbc07u, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_PlaneFlightController_SetGravityTerm94
    x0 = X{{e.r32(0xd059a0u), 0u, 0u, 0u}};
    e.w32(esi + 0xc10u, x0.u[0]);
L_7cbc17:;
    s0 = ld(e.rf(esi + 0x90cu));
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    ecx = esi + 0xab0u;
    s0 = ld(e.srf(esp + 0x70u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7cbc36u); CallRet r = e.call(0x7dcdd0u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7cbc36u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_PlaneFlight_WaterSurfaceLaw
    ecx = e.r32(esi + 0x538u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s0 = -s0;
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s1 = ld(e.rf(ecx + 0x508u));
    s1 = xadd<PC>(s1, e.r64f(0xce3d78u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7cbc6a;
    e.sw8(esp + 0x68u, 0x1u);
    goto L_7cbd6e;
L_7cbc6a:;
    { u8 A = e.r8(esi + 0x770u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x68u, 0x0u);
    if (zf) goto L_7cbd6e;
    eax = e.r32(ecx + 0x5bcu);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbc8d;
    ebx = 0u;
    goto L_7cbca5;
L_7cbc8d:;
    ecx = e.r32(ecx + 0x5c0u);
    ecx = (u32)(ecx - eax);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    ebx = edx;
    { u32 A = ebx; u32 R = A >> 31; ebx = R; }
    ebx = (u32)(ebx + edx);
L_7cbca5:;
    { u32 A = ebx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_7cbd5a;
    e.sw32(esp + 0x10u, ebp);
L_7cbcb1:;
    { u8 A = e.r8(esi + 0xc8u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbcc1;
    ecx = esi;
    { e.retslot(esp - 4, 0x7cbcc1u); CallRet r = e.call(0x414db0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7cbcc1u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_RefreshWorld
L_7cbcc1:;
    edi = e.r32(esi + 0x538u);
    eax = e.r32(edi + 0x5bcu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbced;
    ecx = e.r32(edi + 0x5c0u);
    ecx = (u32)(ecx - eax);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_7cbcf2;
L_7cbced:;
    { e.retslot(esp - 4, 0x7cbcf2u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7cbcf2u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_7cbcf2:;
    ecx = e.r32(edi + 0x5bcu);
    ecx = (u32)(ecx + e.sr32(esp + 0x10u));
    eax = esi + 0xccu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x30u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7cbd0du); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x7cbd0du, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    s0 = ld(e.srf(esp + 0x34u));
    ecx = e.r32(0xe188a8u);
    ecx = e.r32(ecx + 0x19f0u);
    esp = (u32)(esp - 0x8u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7cbd30u); CallRet r = e.call(0x78cf20u, ecx, A, 2, RET_ST0, edx); e.popchk(0x7cbd30u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_GameWorld_SampleWaterHeight
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7cbe6c;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) + 0xcu));
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_7cbcb1; }
    edi = e.sr32(esp + 0x14u);
L_7cbd5a:;
    edx = e.r32(esi + 0x72cu);
    eax = e.r32(edx + 0x24u);
    ecx = esi + 0x72cu;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7cbd6du); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x7cbd6du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_7cbd6d:;
    ebp = e.sr32(esp); esp += 4;
L_7cbd6e:;
    ebx = e.r32(esi + 0x538u);
    { e.retslot(esp - 4, 0x7cbd79u); CallRet r = e.call(0x42e740u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7cbd79u, 0); eax = r.eax; edx = r.edx; }   // BSP_GameTuning_GetSingleton
    s0 = ld(e.rf(eax + 0x24cu));
    s0 = xmul<PC>(s0, ld(e.rf(ebx + 0x184u)));
    edx = e.r32(esi);
    eax = e.r32(edx + 0x204u);
    ecx = esi;
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0x7cbd95u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7cbd95u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce3800u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(edi + 0xb8u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7cbdc2u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7cbdc2u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0xc4u));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.srf(esp + 0x14u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7cbe7a;
    eax = e.r32(0xe188a8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbe7a;
    eax = e.r32(eax + 0x1fe4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbe02;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbe7a;
L_7cbe02:;
    { u32 V = 0xd059f8u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x24u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7cbe12u); CallRet r = e.callx(0x41e870u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0x7cbe12u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_NativeString_Assign
    edx = e.r32(esi);
    edx = e.r32(edx + 0x194u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x24u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x68u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x7cbe2du); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x7cbe2du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    eax = e.sr32(esp + 0x24u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x60u, 0xffffffffu);
    if (zf) goto L_7cbf80;
    ecx = e.sr32(esp + 0x20u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7cbe51u); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7cbe51u, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7cbe58u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7cbe58u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x4cu);
    ;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7cbe6c:;
    edi = e.sr32(esp + 0x14u);
    e.sw8(esp + 0x6cu, 0x1u);
    e.tick(); goto L_7cbd6d;
L_7cbe7a:;
    s0 = xadd<PC>(s0, e.r64f(0xd7a280u));
    eax = e.r32(esi);
    edx = e.r32(eax + 0x38u);
    ecx = esi;
    e.swf(esp + 0x18u, st32(s0));
    { e.retslot(esp - 4, 0x7cbe8du); CallRet r = e.call(edx, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7cbe8du, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // 
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_7cbed7;
    eax = e.sr32(esp + 0x20u);
    s1 = ld(e.rf(eax + 0x198u));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = ld(e.srf(esp + 0x20u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7cbed3;
    s1 = xdiv<PC>(s1, s2);
    s2 = 1.0;
    s1 = xsub<PC>(s2, s1);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x90cu)));
    e.wf(esi + 0x90cu, st32(s0));
    goto L_7cbed9;
L_7cbed3:;
    s1 = s2;
L_7cbed7:;
L_7cbed9:;
    { u8 A = e.sr8(esp + 0x68u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbf80;
    eax = e.r32(esi + 0x900u);
    { u32 A = eax, B = (u32)(0x7u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbf80;
    ecx = e.r32(0xe188a8u);
    edi = 0x2u;
    { u32 A = e.r32(ecx + 0x1fe4u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbf68;
    { u32 V = 0xc3u; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x38u;
    ebx = (ebx & 0xFFFFFF00u) | (u8)((u8)eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7cbf16u); CallRet r = e.call(0x75b430u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7cbf16u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_SessionMessage_ConstructBase
    e.sw16(esp + 0x4cu, 0x0u);
    e.sw8(esp + 0x4eu, 0x0u);
    e.sw32(esp + 0x38u, 0x1u);
    e.sw8(esp + 0x50u, 0x0u);
    e.sw32(esp + 0x34u, 0xd03504u);
    e.sw8(esp + 0x54u, (u8)ebx);
    e.sw8(esp + 0x55u, 0x7u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x3cu;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw32(esp + 0x6cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7cbf54u); CallRet r = e.call(0x77c2a0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7cbf54u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_Session_RouteMessage
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp + 0x4cu);
    ;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7cbf68:;
    { u32 A = eax, B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbf77;
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_7cbf77;
    { u32 A = eax, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7cbf80;
L_7cbf77:;
    { u32 V = 0x7u; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x7cbf80u); CallRet r = e.call(0x7c1430u, ecx, A, 1, RET_EAX, edx); e.popchk(0x7cbf80u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_Plane_SetFlightState
L_7cbf80:;
    ecx = e.sr32(esp + 0x58u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7d81b0 BSP_PlaneFlight_TickContactTimers: 29 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7d81b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (!zf) goto L_7d81cf;
    ecx = e.r32(esi + 0x10u);
    e.w32(ecx + 0xc0u, x0.u[0]);
L_7d81cf:;
    eax = e.r32(esi + 0x10u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7d821e;
    x1 = X{{e.r32(eax + 0xc8u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7d821e;
    s0 = ld(e.rf(eax + 0xc8u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.wf(eax + 0xc8u, st32(s0));
    eax = e.r32(esi + 0x8u);
    edx = e.r32(eax + 0x72cu);
    ecx = eax + 0x72cu;
    eax = e.r32(edx + 0x38u);
    { e.retslot(esp - 4, 0x7d8207u); CallRet r = e.call(eax, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7d8207u, 0); eax = r.eax; edx = r.edx; }   // 
    { u8 A = (u8)eax, B = (u8)((u8)eax); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_7d821e;
    ecx = e.r32(esi + 0x10u);
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    e.w32(ecx + 0xc8u, x0.u[0]);
L_7d821e:;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7d8330 BSP_PlaneFlightController_WriteStateRecord: 44 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7d8330(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(eax + 0x2cu, x0.u[0]);
    e.w32(eax + 0x28u, x0.u[0]);
    edx = (edx & 0xFFFFFF00u) | (u8)(0u);
    e.w8(eax + 0x25u, (u8)edx);
    e.w8(eax + 0x24u, (u8)edx);
    e.w8(eax + 0x26u, (u8)edx);
    s0 = ld(e.rf(ecx + 0x18u));
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ecx + 0x1cu));
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(ecx + 0x20u));
    e.wf(eax + 0x8u, st32(s0));
    s0 = ld(e.rf(ecx + 0x3cu));
    e.wf(eax + 0xcu, st32(s0));
    s0 = ld(e.rf(ecx + 0x40u));
    e.wf(eax + 0x10u, st32(s0));
    s0 = ld(e.rf(ecx + 0x44u));
    e.wf(eax + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x24u));
    e.wf(eax + 0x18u, st32(s0));
    s0 = ld(e.rf(ecx + 0x28u));
    e.wf(eax + 0x1cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x2cu));
    e.wf(eax + 0x20u, st32(s0));
    edx = e.r32(ecx + 0x10u);
    s0 = ld(e.rf(edx + 0xb4u));
    edx = (u32)(edx + 0xb4u);
    e.wf(eax + 0x30u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.wf(eax + 0x34u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.wf(eax + 0x38u, st32(s0));
    edx = e.r32(ecx + 0x10u);
    s0 = ld(e.rf(edx + 0xc0u));
    e.wf(eax + 0x2cu, st32(s0));
    edx = (u32)e.r8(ecx + 0x4u);
    e.w8(eax + 0x25u, (u8)edx);
    edx = (u32)e.r8(ecx + 0x5u);
    e.w8(eax + 0x24u, (u8)edx);
    s0 = ld(e.rf(ecx + 0xacu));
    e.wf(eax + 0x28u, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7da710 BSP_PlaneFlight_ControlRateLaw: 594 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7da710(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{}, x4{}, x5{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    bool cf = false, zf = false, sf = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x54u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = esp + 0xbu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x20u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x7da72du); CallRet r = e.call(0x7da380u, ecx, A, 3, RET_EAX, edx); e.popchk(0x7da72du, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_PlaneFlight_ControllerModeFactors
    edi = e.r32(esi + 0x8u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    s0 = ld(e.rf(edi + 0x838u));
    s0 = xadd<PC>(s0, ld(e.rf(edi + 0xbb8u)));
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.swf(esp + 0x10u, st32(s0));
    if (zf) goto L_7da7b9;
    { u32 A = e.r32(edi + 0x900u), B = (u32)(0x6u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_7da7b9;
    x0 = X{{e.r32(edi + 0xc68u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7da774;
    e.sw32(esp + 0x1cu, x0.u[0]);
    goto L_7da786;
L_7da774:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0x1cu, x1.u[0]);
L_7da786:;
    s0 = ld(e.srf(esp + 0x1cu));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xce3cb4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xd06868u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7da7b5u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7da7b5u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x1cu, st32(s0));
L_7da7b9:;
    { u8 A = e.r8(edi + 0x5du), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(esi + 0xcu);
    s0 = ld(e.rf(ebp + 0x1a8u));
    ebx = ebp + 0x1a8u;
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x20u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x24u)));
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x18u, st32(s0));
    if (zf) goto L_7da8d9;
    s0 = ld(e.rf(edi + 0xc3cu));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xf87340u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xf8733cu));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7da81du); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7da81du, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    { u8 A = e.r8(edi + 0xc36u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    e.swf(esp + 0x18u, st32(s0));
    if (zf) goto L_7da8d9;
    { u8 A = e.r8(edi + 0xc37u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    s0 = ld(e.srf(esp + 0x1cu));
    s0 = xmul<PC>(s0, e.r64f(0xd7a328u));
    x0 = X{{e.r32(0xcf6560u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.swf(esp + 0x24u, st32(s0));
    s0 = 1.0;
    s1 = ld(e.srf(esp + 0x24u));
    if (zf) goto L_7da896;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7da86d;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_7da873;
L_7da86d:;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
L_7da873:;
    edx = ebx;
    ecx = esp + 0x2cu;
    e.sw32(esp + 0x24u, x0.u[0]);
    { e.retslot(esp - 4, 0x7da884u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7da884u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, ld(e.rf(0xf87338u)));
    s0 = xmul<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x18u)));
    goto L_7da8d5;
L_7da896:;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7da8a6;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_7da8ac;
L_7da8a6:;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
L_7da8ac:;
    s0 = ld(e.srf(esp + 0x18u));
    edx = ebx;
    ecx = esp + 0x2cu;
    e.sw64f(esp + 0x38u, s0);
    e.sw32(esp + 0x24u, x0.u[0]);
    { e.retslot(esp - 4, 0x7da8c5u); CallRet r = e.call(0x415550u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7da8c5u, 0); edx = r.edx; s0 = r.st0; }   // BSP_Math_MaxFloatByRef
    s1 = ld(e.srf(esp + 0x24u));
    s1 = xmul<PC>(s1, ld(e.rf(0xf87338u)));
    s0 = xmul<PC>(s0, s1);
    s0 = xsub<PC>(e.sr64f(esp + 0x38u), s0);
L_7da8d5:;
    e.swf(esp + 0x18u, st32(s0));
L_7da8d9:;
    { u32 A = e.r32(esi + 0xfcu), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    x2 = X{{0u, 0u, 0u, 0u}};
    if (!zf) goto L_7da8eb;
    e.sw32(esp + 0x18u, x2.u[0]);
L_7da8eb:;
    s0 = ld(e.rf(ebp + 0x1acu));
    x0 = X{{e.r32(edi + 0xbb4u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = ld(e.srf(esp + 0x20u));
    s2 = s1;
    e.sw32(esp + 0x2cu, x0.u[0]);
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x2cu));
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x1cu, st32(s1));
    if ((cf||zf)) goto L_7da926;
    s1 = ld(e.rf(ebp + 0x1d8u));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x1cu, st32(s1));
L_7da926:;
    s1 = ld(e.rf(ebp + 0x1b0u));
    x0 = X{{e.r32(edi + 0xbc4u), 0u, 0u, 0u}};
    s1 = xmul<PC>(s1, ld(e.rf(edi + 0xbb0u)));
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x2cu)));
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x68u));
    if (!pf) goto L_7da9ed;
    x0 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7da9ed;
    x0 = X{{e.r32(edi + 0xbc4u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x14u, x0.u[0]);
    if ((cf||zf)) goto L_7da9c6;
    s2 = ld(e.srf(esp + 0x14u));
    { double T = s2; s2 = s1; s1 = T; }
    s2 = xmul<PC>(s2, e.r64f(0xd7a280u));
    s1 = xsub<PC>(s1, s2);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = 1.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7da9b6;
    x0 = x1;
    e.w32(edi + 0xbc4u, x0.u[0]);
    goto L_7da9ef;
L_7da9b6:;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.w32(edi + 0xbc4u, x0.u[0]);
    goto L_7da9ef;
L_7da9c6:;
    s1 = xmul<PC>(s1, e.r64f(0xd7a280u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x14u, st32(s1));
    s1 = 1.0;
    s2 = ld(e.srf(esp + 0x14u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) { e.tick(); goto L_7da9b6; }
    x0 = x1;
    e.w32(edi + 0xbc4u, x0.u[0]);
    goto L_7da9ef;
L_7da9ed:;
L_7da9ef:;
    ebx = (ebx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x13u));
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_7daa7c;
    eax = e.r32(esi + 0x8u);
    x0 = X{{e.r32(eax + 0xc68u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x28u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    ecx = e.r32(esi + 0x8u);
    e.swf(esp + 0x38u, st32(s0));
    x0 = X{{e.r32(ecx + 0xc64u), 0u, 0u, 0u}};
    e.sw32(esp + 0x34u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x34u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    eax = e.r32(esi + 0xcu);
    s1 = ld(e.rf(eax + 0x1b8u));
    s1 = xmul<PC>(s1, ld(e.rf(eax + 0x1b0u)));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x38u)));
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x28u)));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.rf(eax + 0x1b4u));
    s0 = xmul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x18u));
    s0 = xadd<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s1));
L_7daa7c:;
    eax = e.r32(esi + 0xcu);
    s1 = ld(e.rf(eax + 0x1c0u));
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x24u)));
    s1 = xmul<PC>(s1, s0);
    ecx = esi;
    e.sw32(esp + 0x5cu, x0.u[0]);
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.rf(eax + 0x1c4u));
    s2 = ld(e.srf(esp + 0x30u));
    s2 = -s2;
    s1 = xmul<PC>(s1, s2);
    e.swf(esp + 0x50u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x1bcu)));
    e.swf(esp + 0x54u, st32(s0));
    { e.retslot(esp - 4, 0x7daac2u); CallRet r = e.call(0x7d99c0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x7daac2u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_PlaneFlight_ForwardSpeed
    edx = e.r32(esi + 0xcu);
    s0 = xdiv<PC>(s0, ld(e.rf(edx + 0x184u)));
    eax = e.r32(esi + 0x8u);
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(eax + 0xc64u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xf87318u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xf87314u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dab03u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dab03u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    esp = (u32)(esp - 0x14u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(0xf87310u));
    e.swf(esp + 0x8u, st32(s0));
    s0 = 1.0;
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.rf(0xf8730cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7dab36u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7dab36u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x34u)));
    x1 = X{{e.sr32(esp + 0x4cu), 0u, 0u, 0u}};
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x38u, st32(s0));
    x4 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = s0;
    s1 = xsub<PC>(s1, ld(e.rf(esi + 0x48u)));
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x5cu));
    s2 = s1;
    s2 = xsub<PC>(s2, ld(e.rf(esi + 0x4cu)));
    e.swf(esp + 0x44u, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
    s3 = s2;
    s3 = xsub<PC>(s3, ld(e.rf(esi + 0x50u)));
    e.swf(esp + 0x48u, st32(s3));
    if ((cf||zf)) goto L_7dab83;
    e.sw32(esp + 0x2cu, x1.u[0]);
    goto L_7dab90;
L_7dab83:;
    x2 = x4;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x2cu, x2.u[0]);
L_7dab90:;
    x2 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7daba3;
    e.sw32(esp + 0x30u, x2.u[0]);
    goto L_7dabb0;
L_7daba3:;
    x1 = x4;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x2.u[0]));
    e.sw32(esp + 0x30u, x1.u[0]);
L_7dabb0:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s3 = ld(e.rf(0xf872fcu));
    s4 = ld(e.srf(esp + 0x40u));
    x5 = X{{e.r32(0xce3d30u), 0u, 0u, 0u}};
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    s3 = xmul<PC>(s3, s4);
    s4 = ld(e.srf(esp + 0x30u));
    s4 = xmul<PC>(s4, ld(e.rf(0xf87300u)));
    s3 = xadd<PC>(s3, s4);
    s3 = xadd<PC>(s3, ld(e.rf(0xf87304u)));
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x38u));
    if (zf) goto L_7dac48;
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7dabf9;
    x1 = X{{e.r32(esi + 0x48u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_7dac08;
L_7dabf9:;
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7dac59;
    x1 = X{{e.r32(esi + 0x48u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7dac59;
L_7dac08:;
    e.sw32(esp + 0x38u, x1.u[0]);
    ecx = e.sr32(esp + 0x38u);
    ecx = (u32)(ecx & 0x7fffffffu);
    e.sw32(esp + 0x38u, ecx);
    s4 = ld(e.srf(esp + 0x38u));
    s4 = xmul<PC>(s4, e.r64f(0xce3d78u));
    s4 = xmul<PC>(s4, s3);
    e.swf(esp + 0x30u, st32(s4));
    s4 = ld(e.srf(esp + 0x30u));
    s5 = ld(e.srf(esp + 0x14u));
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7dac59;
    x1 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x1.u[0]);
    goto L_7dac59;
L_7dac48:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x5.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7dac59;
    e.sw32(esp + 0x14u, x5.u[0]);
L_7dac59:;
    s4 = ld(e.rf(esi + 0x48u));
    x3 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.swf(esp + 0x30u, st32(s4));
    s4 = ld(e.srf(esp + 0x30u));
    { double A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dac76;
    x1 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
    goto L_7dac79;
L_7dac76:;
    x1 = x3;
L_7dac79:;
    s4 = ld(e.rf(esi + 0x48u));
    e.sw32(esp + 0x2cu, x1.u[0]);
    e.swf(esp + 0x30u, st32(s4));
    s4 = ld(e.srf(esp + 0x30u));
    { double T = s4; s4 = s0; s0 = T; }
    { double A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s3;
    if ((cf||zf)) goto L_7dac98;
    x3 = X{{e.sr32(esp + 0x30u), 0u, 0u, 0u}};
L_7dac98:;
    ecx = (u32)(ecx | 0xffffffffu);
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x30u, x3.u[0]);
    if ((cf||zf)) goto L_7dacac;
    e.sw32(esp + 0x24u, ecx);
    goto L_7dacc1;
L_7dacac:;
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x24u, 0x1u);
    if (!(cf||zf)) goto L_7dacc1;
    e.sw32(esp + 0x24u, 0x0u);
L_7dacc1:;
    s3 = (double)(i32)e.sr32(esp + 0x24u);
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x14u)));
    s4 = ld(e.srf(esp + 0x68u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    s5 = ld(e.rf(esi + 0x48u));
    s3 = xadd<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x68u, st32(s4));
    s4 = ld(e.srf(esp + 0x68u));
    s5 = ld(e.srf(esp + 0x30u));
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dacef;
    x1 = x3;
    goto L_7dad01;
L_7dacef:;
    s5 = ld(e.srf(esp + 0x2cu));
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7dad01;
    x1 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
L_7dad01:;
    e.w32(esi + 0x48u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dad19;
    e.sw32(esp + 0x30u, x1.u[0]);
    goto L_7dad26;
L_7dad19:;
    x2 = x4;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x30u, x2.u[0]);
L_7dad26:;
    x2 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dad39;
    e.sw32(esp + 0x68u, x2.u[0]);
    goto L_7dad46;
L_7dad39:;
    x1 = x4;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x2.u[0]));
    e.sw32(esp + 0x68u, x1.u[0]);
L_7dad46:;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s4 = ld(e.srf(esp + 0x44u));
    s5 = s4;
    s5 = xmul<PC>(s5, ld(e.rf(0xf872fcu)));
    s4 = xmul<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x68u));
    s5 = xmul<PC>(s5, ld(e.rf(0xf87300u)));
    s4 = xadd<PC>(s4, s5);
    s4 = xadd<PC>(s4, ld(e.rf(0xf87304u)));
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x14u, st32(s4));
    if (zf) goto L_7dadcc;
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7dad81;
    x1 = X{{e.r32(esi + 0x4cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) goto L_7dad90;
L_7dad81:;
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7dade1;
    x1 = X{{e.r32(esi + 0x4cu), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_7dade1;
L_7dad90:;
    e.sw32(esp + 0x68u, x1.u[0]);
    edx = e.sr32(esp + 0x68u);
    edx = (u32)(edx & 0x7fffffffu);
    e.sw32(esp + 0x68u, edx);
    s4 = ld(e.srf(esp + 0x68u));
    s0 = xmul<PC>(s0, s4);
    { double T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x68u, st32(s3));
    s3 = ld(e.srf(esp + 0x68u));
    s4 = ld(e.srf(esp + 0x14u));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7dade3;
    x1 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x1.u[0]);
    goto L_7dade3;
L_7dadcc:;
    x1 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    s0 = s3;
    { float A = fbits(x1.u[0]), B = fbits(x5.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7dade3;
    e.sw32(esp + 0x14u, x5.u[0]);
    goto L_7dade3;
L_7dade1:;
    s0 = s3;
L_7dade3:;
    s3 = ld(e.rf(esi + 0x4cu));
    e.swf(esp + 0x68u, st32(s3));
    s3 = ld(e.srf(esp + 0x68u));
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dadfa;
    x3 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    goto L_7dae00;
L_7dadfa:;
    x3 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
L_7dae00:;
    s3 = ld(e.rf(esi + 0x4cu));
    e.sw32(esp + 0x2cu, x3.u[0]);
    e.swf(esp + 0x68u, st32(s3));
    s3 = ld(e.srf(esp + 0x68u));
    { double T = s3; s3 = s1; s1 = T; }
    { double A = s3, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_7dae21;
    x1 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
    goto L_7dae27;
L_7dae21:;
    x1 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
L_7dae27:;
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x30u, x1.u[0]);
    if ((cf||zf)) goto L_7dae38;
    e.sw32(esp + 0x68u, ecx);
    goto L_7dae4d;
L_7dae38:;
    { float A = fbits(x2.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x68u, 0x1u);
    if (!(cf||zf)) goto L_7dae4d;
    e.sw32(esp + 0x68u, 0x0u);
L_7dae4d:;
    s2 = (double)(i32)e.sr32(esp + 0x68u);
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x14u)));
    s2 = xmul<PC>(s2, s0);
    s2 = xadd<PC>(s2, ld(e.rf(esi + 0x4cu)));
    e.swf(esp + 0x68u, st32(s2));
    s2 = ld(e.srf(esp + 0x68u));
    s3 = ld(e.srf(esp + 0x30u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dae6e;
    goto L_7dae85;
L_7dae6e:;
    s3 = ld(e.srf(esp + 0x2cu));
    { double T = s3; s3 = s2; s2 = T; }
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dae7f;
    x1 = x3;
    goto L_7dae85;
L_7dae7f:;
    x1 = X{{e.sr32(esp + 0x68u), 0u, 0u, 0u}};
L_7dae85:;
    e.w32(esi + 0x4cu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dae9d;
    e.sw32(esp + 0x30u, x1.u[0]);
    goto L_7daeaa;
L_7dae9d:;
    x2 = x4;
    x2.u[0] = bitsf(fbits(x2.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x30u, x2.u[0]);
L_7daeaa:;
    x1 = X{{e.sr32(esp + 0x48u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7daebd;
    e.sw32(esp + 0x68u, x1.u[0]);
    goto L_7daec7;
L_7daebd:;
    x4.u[0] = bitsf(fbits(x4.u[0]) - fbits(x1.u[0]));
    e.sw32(esp + 0x68u, x4.u[0]);
L_7daec7:;
    s2 = ld(e.srf(esp + 0x48u));
    ebp = e.sr32(esp); esp += 4;
    s3 = s2;
    { u8 A = (u8)ebx, B = (u8)((u8)ebx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    s3 = xmul<PC>(s3, ld(e.rf(0xf872fcu)));
    ebx = e.sr32(esp); esp += 4;
    s2 = xmul<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x60u));
    s3 = xmul<PC>(s3, ld(e.rf(0xf87300u)));
    s2 = xadd<PC>(s2, s3);
    s2 = xadd<PC>(s2, ld(e.rf(0xf87304u)));
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0xcu, st32(s2));
    if (!zf) goto L_7daf06;
    x2 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    { float A = fbits(x2.u[0]), B = fbits(x5.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_7daf06;
    e.sw32(esp + 0xcu, x5.u[0]);
L_7daf06:;
    s2 = ld(e.rf(esi + 0x50u));
    e.swf(esp + 0x60u, st32(s2));
    s2 = ld(e.srf(esp + 0x60u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7daf1d;
    x3 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    goto L_7daf23;
L_7daf1d:;
    x3 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_7daf23:;
    s2 = ld(e.rf(esi + 0x50u));
    e.sw32(esp + 0x24u, x3.u[0]);
    e.swf(esp + 0x60u, st32(s2));
    s2 = ld(e.srf(esp + 0x60u));
    { double T = s2; s2 = s1; s1 = T; }
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7daf44;
    x2 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    goto L_7daf4a;
L_7daf44:;
    x2 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
L_7daf4a:;
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x28u, x2.u[0]);
    if ((cf||zf)) goto L_7daf5b;
    e.sw32(esp + 0x60u, ecx);
    goto L_7daf70;
L_7daf5b:;
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x60u, 0x1u);
    if (!(cf||zf)) goto L_7daf70;
    e.sw32(esp + 0x60u, 0x0u);
L_7daf70:;
    s1 = (double)(i32)e.sr32(esp + 0x60u);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0xcu)));
    s0 = xmul<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x50u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s1 = ld(e.srf(esp + 0x28u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7daf9f;
    x0 = x2;
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x50u, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7daf9f:;
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7dafbb;
    x0 = x3;
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x50u, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_7dafbb:;
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x50u, x0.u[0]);
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x811150 BSP_Unit_WakePointAtDistance: 12 lenh exe, ret 0x10
template <int PC, class E> CallRet l_811150(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x10u);
    s0 = ld(e.srf(esp + 0x4u));
    edx = e.sr32(esp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.sr32(esp + 0xcu);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = (u32)(ecx + 0xbd0u);
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x811172u); CallRet r = e.call(0x810630u, ecx, A, 4, RET_EAX, edx); e.popchk(0x811172u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_UnitWake_SampleAtDistance
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0x85ebc0 BSP_WaterMine_Activate: 63 lenh exe, ret 0x0
template <int PC, class E> CallRet l_85ebc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { e.retslot(esp - 4, 0x85ebcbu); CallRet r = e.call(0x6e2e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x85ebcbu, 0); eax = r.eax; edx = r.edx; }   // BSP_BombProjectile_Activate
    { u8 A = e.r8(esi + 0x354u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_85ebef;
    eax = e.r32(esi + 0x310u);
    s0 = ld(e.rf(0xce3868u));
    edx = e.r32(eax + 0x20u);
    ecx = esi + 0x310u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x85ebefu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0x85ebefu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_85ebef:;
    eax = e.r32(0xe188a8u);
    { u32 A = e.r32(eax + 0x1fe4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_85ec99;
    ecx = e.r32(esi + 0x314u);
    x0 = X{{e.r32(ecx + 0xd8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x4u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x4u));
    esp = (u32)(esp - 0x8u);
    s1 = 1.0;
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = xadd<PC>(s0, s1);
    ecx = 0x1u;
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x4u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x85ec4du); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x85ec4du, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.rf(esi + 0x318u));
    s1 = ld(e.srf(esp + 0x8u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(esi + 0x31cu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x320u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(esi + 0x318u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(esi + 0x31cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(esi + 0x320u, st32(s0));
L_85ec99:;
    edx = e.r32(esi + 0x310u);
    eax = e.r32(edx + 0x34u);
    ecx = esi + 0x310u;
    { u32 V = 0xf87574u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xf87574u; esp -= 4; e.sw32(esp, V); }
    e.w8(esi + 0x46cu, 0x0u);
    e.w32(esi + 0x468u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x85ecc5u); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x85ecc5u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x41f130 BSP_TerrainGrid_SaveLayers: 85 lenh exe, ret 0x4
template <int PC, class E> CallRet l_41f130(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc5e298u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = 0u;
    { u32 V = 0xbu; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x18u;
    e.sw32(esp + 0x18u, edi);
    e.sw32(esp + 0x1cu, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f165u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f165u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_41f183;
    ecx = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + 0x1u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce38e8u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41f180u); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x41f180u, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_41f183:;
    ebx = e.sr32(esp + 0x28u);
    ecx = e.r32(ebx);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0x64u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = esp + 0x14u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x28u, edi);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f19au); CallRet r = e.call(edx, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f19au, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.sr32(esp + 0x14u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, 0xffffffffu);
    if (zf) goto L_41f1c1;
    eax = e.sr32(esp + 0x10u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax + 0x1u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41f1bau); CallRet r = e.call(0x419cc0u, ecx, A, 3, RET_EAX, edx); e.popchk(0x41f1bau, 0); eax = r.eax; edx = r.edx; }   // BSP_SizedStoragePool_GetSingleton
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x41f1c1u); CallRet r = e.call(0xbd1510u, ecx, A, 3, RET_EAX, edx); e.popchk(0x41f1c1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_SizedStoragePool_ReturnBlock
L_41f1c1:;
    ecx = e.r32(ebx);
    eax = e.r32(ecx);
    edx = e.r32(esi + 0xcu);
    eax = e.r32(eax + 0x54u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x41f1cfu); CallRet r = e.call(eax, ecx, A, 2, RET_EAX, edx); e.popchk(0x41f1cfu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    ecx = e.r32(esi + 0x8u);
    edi = e.r32(ecx);
    esi = (u32)(esi + 0x4u);
    ebp = ecx;
L_41f1e0:;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_41f1e9;
    { e.retslot(esp - 4, 0x41f1e9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x41f1e9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_41f1e9:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_41f20e;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_41f1f7;
    { e.retslot(esp - 4, 0x41f1f7u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x41f1f7u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_41f1f7:;
    ecx = e.r32(edi + 0x8u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x41f200u); CallRet r = e.call(0x41ef90u, ecx, A, 1, RET_EAX, edx); e.popchk(0x41f200u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_TerrainGridLayer_Serialize
    { u32 A = edi, B = (u32)(e.r32(esi + 0x4u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_41f20a;
    { e.retslot(esp - 4, 0x41f20au); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x41f20au, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_41f20a:;
    edi = e.r32(edi);
    e.tick(); goto L_41f1e0;
L_41f20e:;
    ecx = e.sr32(esp + 0x18u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4b6800 BSP_LightingConfiguration_ConstructDefault: 70 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4b6800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xce3800u), 0u, 0u, 0u}};
    eax = ecx;
    e.sw32(esp, x1.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax, ecx);
    e.sw32(esp + 0x4u, x1.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x4u, edx);
    e.sw32(esp + 0x8u, x1.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.w32(eax + 0x8u, ecx);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0xcu, edx);
    e.sw32(esp, x1.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax + 0x10u, ecx);
    e.sw32(esp + 0x4u, x1.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x14u, edx);
    e.sw32(esp + 0x8u, x1.u[0]);
    ecx = e.sr32(esp + 0x8u);
    x1 = X{{e.r32(0xce74f4u), 0u, 0u, 0u}};
    e.w32(eax + 0x18u, ecx);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0x1cu, edx);
    e.sw32(esp, x0.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax + 0x80u, ecx);
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x84u, edx);
    e.sw32(esp + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.w32(eax + 0x88u, ecx);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0x8cu, edx);
    e.sw32(esp, x0.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax + 0x90u, ecx);
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0x94u, edx);
    e.sw32(esp + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0x98u, ecx);
    e.w32(eax + 0x9cu, edx);
    e.sw32(esp, x0.u[0]);
    ecx = e.sr32(esp);
    e.w32(eax + 0xa0u, ecx);
    e.sw32(esp + 0x4u, x0.u[0]);
    edx = e.sr32(esp + 0x4u);
    e.w32(eax + 0xa4u, edx);
    e.sw32(esp + 0x8u, x0.u[0]);
    ecx = e.sr32(esp + 0x8u);
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(eax + 0xa8u, ecx);
    e.w32(eax + 0xacu, edx);
    e.w32(eax + 0xbcu, x1.u[0]);
    e.w32(eax + 0xc0u, x1.u[0]);
    e.w32(eax + 0xb4u, x0.u[0]);
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x810160 BSP_UnitWake_CopySample24_Provisional: 15 lenh exe, ret 0x4
template <int PC, class E> CallRet l_810160(E& e, u32 ecx, u32 edx, u32 esp) {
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
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x4180a0 BSP_TerrainGridLayer_CellToWorld: 24 lenh exe, ret 0x8
template <int PC, class E> CallRet l_4180a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x10u);
    eax = e.sr32(esp + 0x18u);
    s0 = ld(e.rf(ecx + 0xcu));
    x0 = X{{e.r32(ecx + 0x4u), 0u, 0u, 0u}};
    e.swf(esp, st32(s0));
    s0 = ld(e.rf(eax));
    e.sw32(esp + 0x8u, x0.u[0]);
    s1 = ld(e.srf(esp));
    e.sw32(esp + 0xcu, x0.u[0]);
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(eax + 0x4u)));
    eax = e.sr32(esp + 0x14u);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x8u)));
    e.wf(eax, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.wf(eax + 0x4u, st32(s0));
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0x4c63e0 BSP_SceneRecordTextureLayer_ConstructDefaultB: 83 lenh exe, ret 0x0
template <int PC, class E> CallRet l_4c63e0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc6519bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x8u;
    e.sw32(esp + 0x8u, esi);
    e.w32(edi, 0x0u);
    e.w32(edi + 0x4u, 0x0u);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x9u; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    e.sw32(esp + 0x2cu, 0x0u);
    e.w32(esi, 0x1f4u);
    e.w32(esi + 0x4u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x4c6436u); CallRet r = e.call(0x41dd40u, ecx, A, 2, RET_EAX, edx); e.popchk(0x4c6436u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_NativeString_Resize
    eax = e.r32(edi + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_4c644e;
    ecx = e.r32(edi);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xce761cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0x4c644bu); CallRet r = e.call(0xbf7680u, ecx, A, 3, RET_EAX, edx); e.popchk(0x4c644bu, 0); eax = r.eax; edx = r.edx; }   // _memcpy
    esp = (u32)(esp + 0xcu);
L_4c644e:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x0.u[0]);
    edx = e.sr32(esp + 0xcu);
    e.w32(esi + 0x10u, edx);
    e.sw32(esp + 0x10u, x0.u[0]);
    eax = e.sr32(esp + 0x10u);
    e.w32(esi + 0x14u, eax);
    eax = 0u;
    e.sw32(esp + 0x14u, x0.u[0]);
    ecx = e.sr32(esp + 0x14u);
    e.w32(esi + 0x18u, ecx);
    e.sw32(esp + 0x18u, x0.u[0]);
    edx = e.sr32(esp + 0x18u);
    e.w32(esi + 0x1cu, edx);
    e.w32(esi + 0x20u, eax);
    e.w32(esi + 0x24u, eax);
    e.w32(esi + 0x28u, eax);
    e.w32(esi + 0x2cu, eax);
    e.w32(esi + 0x30u, eax);
    e.w32(esi + 0x34u, eax);
    e.w32(esi + 0x38u, eax);
    e.w32(esi + 0x3cu, eax);
    e.w32(esi + 0x40u, eax);
    e.w32(esi + 0x44u, eax);
    e.w32(esi + 0x48u, eax);
    e.w32(esi + 0x4cu, eax);
    e.w32(esi + 0x50u, eax);
    e.w32(esi + 0x54u, eax);
    e.w32(esi + 0x58u, eax);
    e.w32(esi + 0x5cu, eax);
    e.w32(esi + 0x60u, eax);
    ecx = e.sr32(esp + 0x1cu);
    e.w32(esi + 0x64u, eax);
    e.w32(esi + 0x68u, eax);
    e.w32(esi + 0x6cu, eax);
    e.w32(esi + 0x70u, eax);
    e.w32(esi + 0x74u, eax);
    e.w32(esi + 0x78u, eax);
    e.w32(esi + 0x7cu, eax);
    e.w32(esi + 0x80u, eax);
    e.w32(esi + 0x84u, eax);
    e.w32(esi + 0x88u, eax);
    e.w32(esi + 0x8cu, eax);
    e.w32(esi + 0x90u, eax);
    e.w32(esi + 0x94u, eax);
    e.w32(esi + 0x98u, eax);
    e.w32(esi + 0x9cu, eax);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6f08c0 BSP_FogCloudModelPool_TrimEmptyChunks: 54 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6f08c0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    edi = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6f0928;
    goto L_6f08d0;
L_6f08d0:;
    eax = e.r32(esi + 0x28u);
    eax = e.r32(eax + edi * 4);
    { u16 A = e.r16(eax + 0x32cu), B = (u16)(0x2u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f0920;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f08e6u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f08e6u, 0); eax = r.eax; edx = r.edx; }   // _free
    edx = e.r32(esi + 0x28u);
    ecx = e.r32(esi + 0x2cu);
    ecx = e.r32(edx + ecx * 4 - 0x4u);
    eax = edx;
    e.w32(eax + edi * 4, ecx);
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0xffffffffu));
    esp = (u32)(esp + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_6f091d;
    edx = e.r32(esi + 0x28u);
    eax = e.r32(edx + edi * 4);
    eax = (u32)(eax + 0x190u);
    ecx = 0x2u;
L_6f0911:;
    e.w32(eax, edi);
    eax = (u32)(eax + 0x194u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_6f0911; }
L_6f091d:;
    edi = (u32)(edi - 0x1u);
L_6f0920:;
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_6f08d0; }
L_6f0928:;
    eax = 0u;
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w32(esi + 0x34u, 0xffffffffu);
    if ((cf||zf)) goto L_6f095d;
    ecx = e.r32(esi + 0x28u);
L_6f0940:;
    edx = e.r32(ecx);
    { u16 A = e.r16(edx + 0x32cu), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f095a;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_6f0940; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_6f095a:;
    e.w32(esi + 0x34u, eax);
L_6f095d:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6f0960 BSP_FogCloudModelPool_AllocateSlot: 109 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6f0960(E& e, u32 ecx, u32 edx, u32 esp) {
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
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f0970u); CallRet r = e.call(e.r32(0xce2218u), ecx, A, 1, RET_EAX, edx); e.popchk(0x6f0970u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
    { u32 A = e.r32(esi + 0x34u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f0a12;
    eax = e.r32(esi + 0x2cu);
    { u32 V = 0x330u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x34u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f0990u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f0990u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6f09a6;
    ecx = e.r32(esi + 0x34u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = eax;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f09a2u); CallRet r = e.call(0x6ef3f0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f09a2u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FogCloudModelPool_ConstructChunk
    ebp = eax;
    goto L_6f09a8;
L_6f09a6:;
    ebp = 0u;
L_6f09a8:;
    eax = e.r32(esi + 0x30u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f09fc;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x30u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f09c4u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f09c4u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x2cu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_6f09e9;
    ecx = edi;
L_6f09d2:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6f09de;
    edx = e.r32(esi + 0x28u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_6f09de:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_6f09d2; }
L_6f09e9:;
    eax = e.r32(esi + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6f09f9;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f09f6u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f09f6u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_6f09f9:;
    e.w32(esi + 0x28u, edi);
L_6f09fc:;
    eax = e.r32(esi + 0x2cu);
    ecx = e.r32(esi + 0x28u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6f0a0b;
    e.w32(eax, ebp);
L_6f0a0b:;
    e.w32(esi + 0x2cu, (u32)(e.r32(esi + 0x2cu) + 0x1u));
    edx = (u32)(edx | 0xffffffffu);
L_6f0a12:;
    ecx = e.r32(esi + 0x28u);
    eax = e.r32(esi + 0x34u);
    eax = e.r32(ecx + eax * 4);
    e.w16(eax + 0x32cu, (u16)(e.r16(eax + 0x32cu) + 0xffffu));
    ecx = (u32)e.r16(eax + 0x32cu);
    edi = (u32)(u16)ecx;
    edi = (u32)e.r16(eax + edi * 2 + 0x328u);
    edi = edi * 0x194u;
    edi = (u32)(edi + eax);
    { u16 A = (u16)ecx, B = (u16)((u16)ecx); u16 R = (u16)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f0a8b;
    eax = e.r32(esi + 0x34u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(esi + 0x34u, edx);
    if (!cf) goto L_6f0a8b;
    ecx = e.r32(esi + 0x28u);
    ecx = ecx + eax * 4;
    goto L_6f0a60;
L_6f0a60:;
    ebp = e.r32(ecx);
    { u16 A = e.r16(ebp + 0x32cu), B = (u16)(0x0u); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_6f0a88;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x2cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_6f0a60; }
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f0a81u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x6f0a81u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_6f0a88:;
    e.w32(esi + 0x34u, eax);
L_6f0a8b:;
    e.w32(ebx + 0x18u, (u32)(e.r32(ebx + 0x18u) + edx));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f0a95u); CallRet r = e.call(e.r32(0xce2210u), ecx, A, 1, RET_EAX, edx); e.popchk(0x6f0a95u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6f1c80 BSP_FogCloudField_Build: 153 lenh exe, ret 0x0
template <int PC, class E> CallRet l_6f1c80(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xc8326bu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x14u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x4cu; esp -= 4; e.sw32(esp, V); }
    edi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f1ca5u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f1ca5u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    ebp = 0u;
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6f1cc1;
    e.w32(eax + 0x4u, ebp);
    e.w32(eax + 0x8u, ebp);
    e.w32(eax + 0xcu, ebp);
    e.w32(eax + 0x28u, ebp);
    e.w32(eax + 0x2cu, ebp);
    esi = eax;
    goto L_6f1cc3;
L_6f1cc1:;
    esi = 0u;
L_6f1cc3:;
    s0 = ld(e.rf(edi));
    eax = edi + 0x10u;
    e.wf(esi + 0x18u, st32(s0));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(edi + 0x4u));
    ecx = esi + 0x28u;
    e.wf(esi + 0x1cu, st32(s0));
    e.sw32(esp + 0x30u, 0xffffffffu);
    s0 = ld(e.rf(edi + 0x8u));
    e.wf(esi + 0x20u, st32(s0));
    s0 = ld(e.rf(edi + 0xcu));
    e.wf(esi + 0x24u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f1ceeu); CallRet r = e.call(0x6f13e0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f1ceeu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_FogCloudRecord_Assign
    ebx = (u32)ftol_sse(ld(fbits(e.r32(edi + 0x8u))));
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6f1cfcu); CallRet r = e.call(0x6f1b90u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6f1cfcu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_6f1e12;
L_6f1d04:;
    ecx = e.r32(esi + 0x4u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6f1d17;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6f1d1c;
L_6f1d17:;
    { e.retslot(esp - 4, 0x6f1d1cu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f1d1cu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f1d1c:;
    s0 = ld(e.rf(edi));
    ecx = e.r32(esi + 0x4u);
    s0 = xadd<PC>(s0, s0);
    esp = (u32)(esp - 0x8u);
    e.w32(ecx + ebp * 4, 0x0u);
    ecx = 0u;
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6f1d45u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x6f1d45u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s1 = ld(e.rf(edi));
    s2 = e.r64f(0xd7a308u);
    esp = (u32)(esp - 0x8u);
    s1 = xmul<PC>(s1, s2);
    ecx = 0u;
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s2 = xmul<PC>(s2, e.r64f(0xd7a280u));
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x4u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6f1d85u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x6f1d85u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s1 = ld(e.rf(edi + 0x4u));
    s2 = e.r64f(0xd7a308u);
    esp = (u32)(esp - 0x8u);
    s1 = xmul<PC>(s1, s2);
    ecx = 0u;
    { double T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s2 = xmul<PC>(s2, e.r64f(0xd7a280u));
    s0 = xsub<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x24u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp + 0x4u, st32(s0));
    s0 = 0.0;
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6f1dc5u); CallRet r = e.call(0xbd2f10u, ecx, A, 2, RET_ST0, edx); e.popchk(0x6f1dc5u, 2); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 8; }   // BSP_Random_UniformFloatRange
    s1 = ld(e.rf(edi));
    ecx = e.r32(esi + 0x4u);
    s1 = xadd<PC>(s1, s1);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = xmul<PC>(s1, e.r64f(0xd7a280u));
    s0 = xsub<PC>(s0, s1);
    e.swf(esp + 0x20u, st32(s0));
    if (zf) goto L_6f1df0;
    eax = e.r32(esi + 0x8u);
    eax = (u32)(eax - ecx);
    { u32 A = eax; u32 R = (u32)((i32)A >> 2); eax = R; }
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6f1df5;
L_6f1df0:;
    { e.retslot(esp - 4, 0x6f1df5u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6f1df5u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
L_6f1df5:;
    edx = e.r32(esi + 0x4u);
    ecx = e.r32(edx + ebp * 4);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0x30u);
    edx = esp + 0x18u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6f1e07u); CallRet r = e.call(eax, ecx, A, 1, RET_EAX, edx); e.popchk(0x6f1e07u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ebp = (u32)(ebp + 0x1u);
    { u32 A = ebp, B = (u32)(ebx); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_6f1d04; }
L_6f1e12:;
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.rf(0xce3850u));
    eax = (eax & 0xFFFFFF00u) | (u8)(0xffu);
    e.sw8(esp + 0x16u, (u8)eax);
    e.sw8(esp + 0x15u, (u8)eax);
    e.sw8(esp + 0x14u, (u8)eax);
    e.sw8(esp + 0x17u, 0x0u);
    ecx = e.sr32(esp + 0x14u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    e.w32(esi + 0x14u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6f1e41u); CallRet r = e.call(0x6f1440u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6f1e41u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_FogCloudModel_Create
    ecx = e.sr32(esp + 0x24u);
    e.w32(esi + 0x10u, eax);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x20u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x6fb030 BSP_ConvexHull_DebugDrawEdges: 191 lenh exe, ret 0x4
template <int PC, class E> CallRet l_6fb030(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xc838a3u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x84u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { e.retslot(esp - 4, 0x6fb059u); CallRet r = e.call(0xc32d20u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fb059u, 0); edx = r.edx; eax = r.eax; }   // DYN_ConvexHull_VertexCount_00C32D20
    ebp = 0u;
    edi = eax;
    e.sw32(esp + 0x44u, edi);
    e.sw32(esp + 0x20u, ebp);
    e.sw32(esp + 0x24u, ebp);
    e.sw32(esp + 0x28u, ebp);
    ecx = e.sr32(esp + 0x38u);
    edx = e.sr32(esp + 0x3cu);
    esp = (u32)(esp - 0xcu);
    eax = esp;
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x4cu);
    e.w32(eax + 0x4u, edx);
    e.w32(eax + 0x8u, ecx);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x2cu;
    e.sw32(esp + 0xacu, ebp);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6fb097u); CallRet r = e.call(0x421ae0u, ecx, A, 4, RET_EAX, edx); e.popchk(0x6fb097u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = e.sr32(esp + 0x20u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6fb0b7;
    edx = e.sr32(esp + 0x24u);
    edx = (u32)(edx - ecx);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(edx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    { u32 A = eax, B = (u32)(edx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_6fb0c0;
L_6fb0b7:;
    { e.retslot(esp - 4, 0x6fb0bcu); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fb0bcu, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ecx = e.sr32(esp + 0x20u);
L_6fb0c0:;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fb0c8u); CallRet r = e.call(0xc32ce0u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fb0c8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    e.sw32(esp + 0x2cu, ebp);
    e.sw32(esp + 0x30u, ebp);
    e.sw32(esp + 0x34u, ebp);
    ecx = esp + 0x2cu;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esi;
    e.sw8(esp + 0xa0u, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fb0e8u); CallRet r = e.call(0xc37430u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fb0e8u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    edi = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x10u, ebp);
    if ((cf||zf)) goto L_6fb2bf;
    ebx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x18u, ebp);
L_6fb100:;
    eax = e.sr32(esp + 0x2cu);
    edx = (u32)(u16)ebp;
    esi = (u32)e.r16(eax + edx * 2);
    ebp = (u32)(ebp + 0x1u);
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6fb12c;
    ecx = ebx;
    ecx = (u32)(ecx - edi);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ecx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = e.sr32(esp + 0x10u), B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6fb139;
L_6fb12c:;
    { e.retslot(esp - 4, 0x6fb131u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fb131u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
L_6fb139:;
    eax = e.sr32(esp + 0x18u);
    x0 = X{{e.r32(eax + edi), 0u, 0u, 0u}};
    ecx = e.sr32(esp + 0xa4u);
    e.sw32(esp + 0x58u, x0.u[0]);
    x0 = X{{e.r32(eax + edi + 0x4u), 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x8cu;
    e.sw32(esp + 0x60u, x0.u[0]);
    x0 = X{{e.r32(eax + edi + 0x8u), 0u, 0u, 0u}};
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x60u;
    e.sw32(esp + 0x68u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6fb179u); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6fb179u, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x64u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x68u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, x0.u[0]);
    if ((zf||sf!=of)) goto L_6fb2a3;
    e.sw32(esp + 0x14u, esi);
L_6fb1a5:;
    ecx = e.sr32(esp + 0x2cu);
    eax = (u32)(u16)ebp;
    esi = (u32)e.r16(ecx + eax * 2);
    { u32 A = esi, B = (u32)(e.sr32(esp + 0x10u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6fb295;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_6fb1d4;
    ebx = (u32)(ebx - edi);
    eax = 0x2aaaaaabu;
    { i64 P = (i64)(i32)eax * (i32)(ebx); eax = (u32)P; edx = (u32)((u64)P >> 32); }
    { u32 A = edx; u32 R = (u32)((i32)A >> 1); edx = R; }
    eax = edx;
    { u32 A = eax; u32 R = A >> 31; eax = R; }
    eax = (u32)(eax + edx);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_6fb1dd;
L_6fb1d4:;
    { e.retslot(esp - 4, 0x6fb1d9u); CallRet r = e.call(0xbf6713u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x6fb1d9u, 0); eax = r.eax; edx = r.edx; }   // LIBCRT_unmatched_00bf6713
    edi = e.sr32(esp + 0x20u);
L_6fb1dd:;
    edx = esi + esi * 2;
    x0 = X{{e.r32(edi + edx * 4), 0u, 0u, 0u}};
    eax = edi + edx * 4;
    e.sw32(esp + 0x38u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x3cu, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    eax = e.sr32(esp + 0xa4u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x80u;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = esp + 0x40u;
    e.sw32(esp + 0x48u, x0.u[0]);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x6fb21du); CallRet r = e.call(0x4142e0u, ecx, A, 2, RET_EAX, edx); e.popchk(0x6fb21du, 2); edx = r.edx; eax = r.eax; esp += 8; }   // BSP_Vector3f_TransformAffinePoint
    x0 = X{{e.r32(eax), 0u, 0u, 0u}};
    e.sw32(esp + 0x70u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x4u), 0u, 0u, 0u}};
    e.sw32(esp + 0x74u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0x78u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x10u);
    eax = esp;
    e.sw32(esp + 0x58u, x0.u[0]);
    edx = e.sr32(esp + 0x58u);
    e.w32(eax, edx);
    e.sw32(esp + 0x5cu, x0.u[0]);
    ecx = e.sr32(esp + 0x5cu);
    e.w32(eax + 0x4u, ecx);
    e.sw32(esp + 0x60u, x0.u[0]);
    edx = e.sr32(esp + 0x60u);
    e.sw32(esp + 0x64u, x0.u[0]);
    ecx = e.sr32(esp + 0x64u);
    e.w32(eax + 0x8u, edx);
    e.w32(eax + 0xcu, ecx);
    edx = esp + 0x80u;
    ecx = esp + 0x74u;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0x6fb28du); CallRet r = e.call(0x85fb30u, ecx, A, 4, RET_EAX, edx); e.popchk(0x6fb28du, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DebugDraw_LineRgbaFloatsOneColour
    ebx = e.sr32(esp + 0x24u);
    edi = e.sr32(esp + 0x20u);
L_6fb295:;
    ebp = (u32)(ebp + 0x1u);
    { u32 A = e.sr32(esp + 0x14u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x14u, R); (void)R; }
    if (!zf) { e.tick(); goto L_6fb1a5; }
L_6fb2a3:;
    eax = e.sr32(esp + 0x10u);
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0xcu));
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.sr32(esp + 0x44u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if (cf) { e.tick(); goto L_6fb100; }
    ebp = 0u;
L_6fb2bf:;
    eax = e.sr32(esp + 0x2cu);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6fb2d4;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fb2cdu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fb2cdu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edi = e.sr32(esp + 0x24u);
    esp = (u32)(esp + 0x4u);
L_6fb2d4:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_6fb2e1;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x6fb2deu); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0x6fb2deu, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_6fb2e1:;
    ecx = e.sr32(esp + 0x94u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x90u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x725550 BSP_GeomMeshComponent_DebugDraw: 17 lenh exe, ret 0x0
template <int PC, class E> CallRet l_725550(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(esi + 0x4u);
    { u8 A = e.r8(edi + 0x5cu), B = (u8)(0x2u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_725564;
    ecx = edi;
    { e.retslot(esp - 4, 0x725564u); CallRet r = e.call(0xb6db70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x725564u, 0); eax = r.eax; edx = r.edx; }   // BSP_Transform_RefreshWorldMatrix
L_725564:;
    ecx = e.r32(esi + 0x8u);
    eax = esi + 0xcu;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edi = (u32)(edi + 0xf0u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0x725577u); CallRet r = e.call(0x724a20u, ecx, A, 2, RET_EAX, edx); e.popchk(0x725577u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_GeomMesh_DebugDrawWireframe
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0x7d9140 BSP_PlaneFlight_DragAccel: 98 lenh exe, ret 0x14 -> st0
template <int PC, class E> CallRet l_7d9140(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0xcu));
    x2 = X{{0u, 0u, 0u, 0u}};
    s1 = 1.0;
    s2 = s1;
    s0 = xsub<PC>(s2, s0);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = 0.0;
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_7d9168;
    e.sw32(esp + 0xcu, x2.u[0]);
    goto L_7d9189;
L_7d9168:;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7d9183;
    e.sw32(esp + 0xcu, x1.u[0]);
    goto L_7d9189;
L_7d9183:;
    e.sw32(esp + 0xcu, x0.u[0]);
L_7d9189:;
    s2 = ld(e.srf(esp + 0xcu));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(x2.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = xmul<PC>(s2, s2);
    s2 = xmul<PC>(s2, ld(e.rf(ecx + 0x208u)));
    e.swf(esp, st32(s2));
    if ((cf||zf)) goto L_7d91ab;
    e.sw32(esp + 0xcu, x0.u[0]);
    goto L_7d91bd;
L_7d91ab:;
    x1 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(x0.u[0]));
    e.sw32(esp + 0xcu, x1.u[0]);
L_7d91bd:;
    s2 = ld(e.rf(ecx + 0x1d4u));
    esp = (u32)(esp - 0x14u);
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x20u)));
    s3 = ld(e.srf(esp + 0x14u));
    s3 = xadd<PC>(s3, s0);
    s2 = xadd<PC>(s2, s3);
    s2 = xmul<PC>(s2, ld(e.rf(ecx + 0x50cu)));
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    s3 = ld(e.rf(ecx + 0x1dcu));
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x28u)));
    s0 = xadd<PC>(s0, s3);
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.rf(ecx + 0x188u));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = s1;
    s2 = xmul<PC>(s2, ld(e.rf(0xf873f0u)));
    e.swf(esp + 0x20u, st32(s2));
    s2 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.rf(0xf873f8u));
    e.swf(esp + 0x8u, st32(s2));
    s1 = xmul<PC>(s1, ld(e.rf(0xf873f4u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x4u, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16)}; e.retslot(esp - 4, 0x7d9242u); CallRet r = e.call(0x419010u, ecx, A, 5, RET_ST0, edx); e.popchk(0x7d9242u, 5); edx = r.edx; eax = r.eax; s0 = r.st0; esp += 20; }   // BSP_Math_InterpolateClamped
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s1 = ld(e.srf(esp + 0xcu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7d9266;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.sw32(esp + 0x8u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x8u));
    goto L_7d926c;
L_7d9266:;
    x0 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
L_7d926c:;
    x1 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7d9279;
    eax = (u32)(eax | 0xffffffffu);
    goto L_7d9287;
L_7d9279:;
    { float A = fbits(x0.u[0]), B = fbits(x1.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_7d9285;
    eax = 0x1u;
    goto L_7d9287;
L_7d9285:;
    eax = 0u;
L_7d9287:;
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    e.sw32(esp + 0x8u, eax);
    s1 = (double)(i32)e.sr32(esp + 0x8u);
    s1 = xmul<PC>(s1, s0);
    s0 = xmul<PC>(s0, s1);
    s0 = xmul<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, s0, edx};
}

// 0x7ed610 BSP_PlaneSquadron_PromoteFlightLeader: 20 lenh exe, ret 0x4
template <int PC, class E> CallRet l_7ed610(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.sr32(esp + 0x4u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_7ed64c;
    { u32 A = e.r32(ecx + 0x3ccu), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_7ed64c;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + edx * 4 + 0x3d0u);
    eax = ecx + edx * 4 + 0x3d0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
L_7ed630:;
    edi = e.r32(eax - 0x4u);
    e.w32(eax, edi);
    edx = (u32)(edx - 0x1u);
    eax = (u32)(eax - 0x4u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((!zf&&sf==of)) { e.tick(); goto L_7ed630; }
    e.w32(ecx + 0x3d0u, esi);
    { e.retslot(esp - 4, 0x7ed64au); CallRet r = e.call(0x7ed260u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7ed64au, 0); eax = r.eax; edx = r.edx; }   // BSP_PlaneSquadron_AssignFormationIndices
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
L_7ed64c:;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x810190 BSP_UnitWake_AppendSample: 303 lenh exe, ret 0xc
template <int PC, class E> CallRet l_810190(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false, pf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x3cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x44u);
    s0 = ld(e.rf(ebx));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    s0 = xadd<PC>(s0, ld(e.rf(esi + 0x3d0u)));
    eax = e.r32(esi + 0x3c8u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x3d0u;
    e.swf(esp + 0x18u, st32(s0));
    eax = eax + eax * 2;
    s0 = ld(e.rf(edi + 0x4u));
    x0 = X{{e.r32(esi + eax * 8 + 0x8u), 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.rf(ebx + 0x4u)));
    eax = esi + eax * 8 + 0x8u;
    e.sw32(esp + 0x30u, x0.u[0]);
    x0 = X{{e.r32(eax + 0x8u), 0u, 0u, 0u}};
    e.swf(esp + 0x1cu, st32(s0));
    e.sw32(esp + 0x38u, x0.u[0]);
    s0 = ld(e.rf(edi + 0x8u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.sw32(esp + 0x28u, x0.u[0]);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s0;
    s0 = xmul<PC>(s0, s2);
    s2 = 0.0;
    s2 = xmul<PC>(s2, s2);
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = ld(e.rf(0xce6454u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_810626;
    s0 = ld(e.rf(0xf87574u));
    s1 = ld(e.rf(edi));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_810271;
    s0 = ld(e.rf(0xf87578u));
    s1 = ld(e.rf(edi + 0x4u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (pf) goto L_810271;
    s0 = ld(e.rf(0xf8757cu));
    s1 = ld(e.rf(edi + 0x8u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; pf = U; sf = false; (void)U; }
    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | (sf ? 0x80u : 0u)) << 8);
    { u8 A = (u8)(eax >> 8), B = (u8)(0x44u); u8 R = (u8)(A & B); pf = par8((u8)R); (void)R; }
    if (!pf) goto L_81032a;
L_810271:;
    ecx = edi;
    { e.retslot(esp - 4, 0x810278u); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x810278u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = std::sqrt(s0);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = xmul<PC>(s0, e.r64f(0xd7a348u));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.srf(esp + 0x4cu));
    { double A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_8102cf;
    x0 = X{{e.r32(0xf87574u), 0u, 0u, 0u}};
    s0 = s1;
    e.w32(edi, x0.u[0]);
    x0 = X{{e.r32(0xf87578u), 0u, 0u, 0u}};
    e.w32(edi + 0x4u, x0.u[0]);
    x0 = X{{e.r32(0xf8757cu), 0u, 0u, 0u}};
    e.w32(edi + 0x8u, x0.u[0]);
    goto L_8102f3;
L_8102cf:;
    s1 = xsub<PC>(s0, s1);
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(edi));
    s1 = ld(e.srf(esp + 0x4cu));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.wf(edi, st32(s1));
    s1 = ld(e.rf(edi + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.wf(edi + 0x4u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edi + 0x8u)));
    e.wf(edi + 0x8u, st32(s0));
L_8102f3:;
    s0 = ld(e.rf(ebx));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = xadd<PC>(s0, ld(e.rf(edi)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x4u));
    s0 = xadd<PC>(s0, ld(e.rf(ebx + 0x4u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    s0 = xadd<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp + 0x20u, st32(s0));
L_81032a:;
    eax = e.r32(esi + 0x3c8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    if ((!zf&&sf==of)) goto L_81033c;
    ebp = 0x27u;
    goto L_810348;
L_81033c:;
    ebp = eax - 0x1u;
    { u32 A = ebp, B = (u32)(ebp); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ecx = 0x27u;
    if ((zf||sf!=of)) goto L_81034b;
L_810348:;
    ecx = ebp - 0x1u;
L_81034b:;
    x1 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    edx = eax + eax * 2;
    e.w32(esi + edx * 8 + 0x8u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.w32(esi + edx * 8 + 0xcu, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(esi + edx * 8 + 0x10u, x1.u[0]);
    x1 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    eax = esi + edx * 8 + 0x8u;
    eax = e.r32(esi + 0x3c8u);
    eax = (u32)(eax + 0x1u);
    eax = eax + eax * 2;
    e.w32(esi + eax * 8, x0.u[0]);
    eax = e.r32(esi + 0x3c8u);
    edx = eax + eax * 2;
    e.w32(esi + edx * 8 + 0x14u, x1.u[0]);
    eax = e.r32(esi + 0x3c8u);
    x1 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    eax = eax + eax * 2;
    e.w32(esi + eax * 8 + 0x1cu, x1.u[0]);
    edx = ebp + ebp * 2;
    s0 = ld(e.rf(esi + edx * 8 + 0x8u));
    edi = esi + edx * 8;
    e.swf(esp + 0x10u, st32(s0));
    eax = ecx + ecx * 2;
    s0 = ld(e.rf(edi + 0x10u));
    x1 = X{{e.r32(esi + eax * 8 + 0x8u), 0u, 0u, 0u}};
    e.swf(esp + 0x18u, st32(s0));
    ebx = esi + eax * 8;
    s0 = ld(e.srf(esp + 0x1cu));
    e.sw32(esp + 0x34u, x1.u[0]);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x10u)));
    x1 = X{{e.r32(ebx + 0x10u), 0u, 0u, 0u}};
    ecx = esp + 0x28u;
    e.sw32(esp + 0x3cu, x1.u[0]);
    e.swf(esp + 0x40u, st32(s0));
    e.sw32(esp + 0x2cu, x0.u[0]);
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp + 0x30u, st32(s0));
    { e.retslot(esp - 4, 0x81041bu); CallRet r = e.call(0x42b2f0u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x81041bu, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector3_LengthFloatThreshold
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s0 = std::atan2(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xsub<PC>(e.r64f(0xce3830u), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = 0.0;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_81046c;
    s0 = xadd<PC>(s0, e.r64f(0xce3828u));
    e.swf(esp + 0x10u, st32(s0));
    goto L_81046e;
L_81046c:;
L_81046e:;
    s0 = ld(e.srf(esp + 0x50u));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s1 = ld(e.rf(edi + 0x18u));
    e.w32(edi + 0x14u, x0.u[0]);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_81049d;
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.w8(esi + 0x3ccu, 0x1u);
    e.w32(edi + 0x18u, x0.u[0]);
    goto L_810585;
L_81049d:;
    { u8 A = e.r8(esi + 0x3ccu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_8104b6;
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.w32(edi + 0x18u, x0.u[0]);
    goto L_810585;
L_8104b6:;
    s0 = ld(e.srf(esp + 0x34u));
    ecx = esp + 0x10u;
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp + 0x14u, st32(s0));
    { e.retslot(esp - 4, 0x8104e7u); CallRet r = e.call(0x414c60u, ecx, nullptr, 0, RET_ST0, edx); e.popchk(0x8104e7u, 0); eax = r.eax; edx = r.edx; s0 = r.st0; }   // BSP_Vector2f_LengthWithCutoff
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = e.r64f(0xd09438u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_810573;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(ebx + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(edi + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.w32(edi + 0xcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
    e.w32(edi + 0x10u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(edi + 0x18u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    e.w32(edi + 0x14u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    e.w32(edi + 0x1cu, x0.u[0]);
    eax = e.r32(esi + 0x3c8u);
    { u32 A = eax, B = (u32)(0x27u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_810554;
    ecx = 0u;
    goto L_810557;
L_810554:;
    ecx = eax + 0x1u;
L_810557:;
    ecx = ecx + ecx * 2;
    edx = esi + ecx * 8 + 0x8u;
    eax = eax + eax * 2;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = esi + eax * 8 + 0x8u;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0x81056bu); CallRet r = e.call(0x810160u, ecx, A, 1, RET_EAX, edx); e.popchk(0x81056bu, 1); edx = r.edx; eax = r.eax; esp += 4; }   // BSP_UnitWake_CopySample24_Provisional
    e.w32(esi + 0x3c8u, ebp);
    goto L_810585;
L_810573:;
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    e.w32(edi + 0x18u, x0.u[0]);
    e.w8(esi + 0x3ccu, 0x0u);
L_810585:;
    s0 = e.r64f(0xce3938u);
    ebp = e.sr32(esp); esp += 4;
    s1 = ld(e.rf(edi + 0x18u));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_810626;
    { u8 A = e.r8(esi + 0x3ccu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_810626;
    eax = e.r32(esi + 0x3c8u);
    { u32 A = eax, B = (u32)(0x27u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_8105b5;
    eax = 0u;
    goto L_8105b8;
L_8105b5:;
    eax = (u32)(eax + 0x1u);
L_8105b8:;
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    e.w32(esi + 0x3c8u, eax);
    ecx = eax + eax * 2;
    e.w32(esi + ecx * 8 + 0x8u, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.w32(esi + ecx * 8 + 0xcu, x0.u[0]);
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    eax = esi + ecx * 8 + 0x8u;
    e.w32(eax + 0x8u, x0.u[0]);
    eax = e.r32(esi + 0x3c8u);
    x0 = X{{0u, 0u, 0u, 0u}};
    eax = (u32)(eax + 0x1u);
    edx = eax + eax * 2;
    e.w32(esi + edx * 8, x0.u[0]);
    eax = e.r32(esi + 0x3c8u);
    x0 = X{{e.sr32(esp + 0x50u), 0u, 0u, 0u}};
    eax = eax + eax * 2;
    e.w32(esi + eax * 8 + 0x14u, x0.u[0]);
    eax = e.r32(esi + 0x3c8u);
    x0 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    ecx = eax + eax * 2;
    e.w32(esi + ecx * 8 + 0x1cu, x0.u[0]);
L_810626:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x3cu);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

}  // namespace rr
