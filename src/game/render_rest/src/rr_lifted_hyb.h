#pragma once
// SINH TU DONG boi tools\fxlift.py --hyb, tu bsp_hybrid.exe (theo code cave) - khong sua tay
#include "rr_lift.h"
namespace rr {

// 0x70a710 BSP_FlagCloth_LockVertexBuffer: 292 lenh exe, ret 0x0
// [fast_particles] flag_guard (modern_algos_1312 p4, 13/12): the real one is the Game32Env version in rr_game32_g0.cpp
template <class E> struct FlagRange { static bool Ok(E&, u32, u32, u32) { return false; } };
template <int PC, class E> CallRet lh_70a710(E& e, u32 ecx, u32 edx, u32 esp) {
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
    goto L_ce1680;
L_70a77c:;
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
L_ce1680:;
    eax = e.r32(esi + 0x78u);
    edx = e.r32(eax + 0x8u);
    { u32 A = edx, B = (u32)(edx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ce16ab;
    ecx = e.r32(eax + 0xcu);
    ecx = ecx * e.r32(esi + 0x4u);
    ecx = (u32)(ecx + ecx);
    edx = (u32)(edx + e.r32(eax + 0x10u));
    if (FlagRange<E>::Ok(e, eax, edx, ecx)) { edi = e.r32(esi + 0x8u); ecx = 0u; e.tick(); goto L_70a77c; }   // EAX (1 from the cave) is rewritten at 70A77C
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xce169du); CallRet r = e.callx(0xce1c00u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xce169du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_ce16ab;
    edi = e.r32(esi + 0x8u);
    ecx = 0u;
    e.tick(); goto L_70a77c;
L_ce16ab:;
    e.tick(); goto L_70aa16;
}

// 0xaf1c20 BSP_NativeTracelineVertex_Copy: 9 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_af1c20(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{};
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { const u32 A_ = eax; x0 = X{{e.r32(A_), e.r32(A_ + 4u), e.r32(A_ + 8u), e.r32(A_ + 12u)}}; }
    { const u32 A_ = eax + 0x10u; x1 = X{{e.r32(A_), e.r32(A_ + 4u), e.r32(A_ + 8u), e.r32(A_ + 12u)}}; }
    { const u32 A_ = eax + 0x20u; x2 = X{{e.r32(A_), e.r32(A_ + 4u), e.r32(A_ + 8u), e.r32(A_ + 12u)}}; }
    { const u32 A_ = ecx; e.w32(A_ + 0u, x0.u[0]); e.w32(A_ + 4u, x0.u[1]); e.w32(A_ + 8u, x0.u[2]); e.w32(A_ + 12u, x0.u[3]); }
    { const u32 A_ = ecx + 0x10u; e.w32(A_ + 0u, x1.u[0]); e.w32(A_ + 4u, x1.u[1]); e.w32(A_ + 8u, x1.u[2]); e.w32(A_ + 12u, x1.u[3]); }
    { const u32 A_ = ecx + 0x20u; e.w32(A_ + 0u, x2.u[0]); e.w32(A_ + 4u, x2.u[1]); e.w32(A_ + 8u, x2.u[2]); e.w32(A_ + 12u, x2.u[3]); }
    eax = ecx;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0x7db680 BSP_PlaneFlight_CoreLaw: 1229 lenh exe, ret 0x10
template <int PC, class E> CallRet lh_7db680(E& e, u32 ecx, u32 edx, u32 esp) {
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
    goto L_1251900;
L_7dbe3a:;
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
    { e.retslot(esp - 4, 0x7dc0b7u); CallRet r = e.call(0x414e10u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0x7dc0b7u, 0); eax = r.eax; edx = r.edx; }   // BSP_EntityPose_GetDerivedAffineInverse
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
L_1251900:;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(edi);
    { u32 A = eax, B = (u32)(e.r32(0x1255004u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_125192d;
    eax = e.r32(edi + 0x538u);
    { u32 A = eax, B = (u32)(0x10000u); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) goto L_125192d;
    { u8 A = e.r8(eax + 0x144u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_125192d;
    eax = e.sr32(esp); esp += 4;
    s0 = xsub<PC>(s0, ld(e.rf(0x125193cu)));
    e.tick(); goto L_7dbe3a;
L_125192d:;
    eax = e.sr32(esp); esp += 4;
    s0 = xsub<PC>(s0, ld(e.rf(0xf872f0u)));
    e.tick(); goto L_7dbe3a;
}

// 0xb32410 BSP_D3D9Renderer_Construct: 244 lenh exe, ret 0x0
template <int PC, class E> CallRet lh_b32410(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcbdef5u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x454u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x10u, esi);
    { e.retslot(esp - 4, 0xb32439u); CallRet r = e.call(0xb283f0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb32439u, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererBase_Construct
    ebx = 0u;
    e.w32(esi, 0xd5f0a8u);
    e.w32(esi + 0xcu, 0xd5f0a4u);
    e.sw32(esp + 0x468u, ebx);
    e.w32(esi + 0x1cu, ebx);
    e.w32(esi + 0x20u, ebx);
    e.w32(esi + 0x24u, ebx);
    e.w32(esi + 0x28u, ebx);
    e.w32(esi + 0x2cu, ebx);
    e.w32(esi + 0x30u, ebx);
    ecx = esi + 0x34u;
    e.sw8(esp + 0x468u, 0x2u);
    { e.retslot(esp - 4, 0xb32471u); CallRet r = e.call(0xb29430u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb32471u, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderCache_Construct
    { u32 V = 0x20u; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x1970u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3247eu); CallRet r = e.callx(0xce18c0u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xb3247eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // L 12/12 GAP #10: the cave ends in Direct3DCreate9(SDK version), pops 1
    e.w32(esi + 0x1990u, eax);
    e.w32(esi + 0x1994u, ebx);
    e.w32(esi + 0x1998u, ebx);
    e.w32(esi + 0x199cu, ebx);
    e.w32(esi + 0x19a0u, ebx);
    e.w32(esi + 0x19a4u, ebx);
    e.w32(esi + 0x19a8u, ebx);
    e.w8(esi + 0x19acu, (u8)ebx);
    e.w32(esi + 0x19b0u, ebx);
    e.w32(esi + 0x19b4u, ebx);
    e.w32(esi + 0x19b8u, ebx);
    e.w32(esi + 0x19c4u, ebx);
    e.w32(esi + 0x19c8u, ebx);
    e.w32(esi + 0x19ccu, ebx);
    edi = esi + 0x19f4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x19d8u, ebx);
    e.w32(esi + 0x19dcu, ebx);
    e.w32(esi + 0x19e0u, ebx);
    e.w32(esi + 0x19e4u, ebx);
    e.w32(esi + 0x19e8u, ebx);
    e.w32(esi + 0x19ecu, ebx);
    e.w32(esi + 0x19f0u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb32509u); CallRet r = e.call(e.r32(0xce220cu), ecx, A, 1, RET_EAX, edx); e.popchk(0xb32509u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // L 12/12 GAP #10: 1 arg, as rr_lifted_g3.h
    e.w32(edi + 0x18u, ebx);
    e.w32(esi + 0x1a10u, ebx);
    e.w8(esi + 0x1a14u, (u8)ebx);
    e.w32(esi + 0x1a18u, 0x3u);
    e.w8(esi + 0x1a1cu, (u8)ebx);
    e.w32(esi + 0x1a20u, ebx);
    e.w32(esi + 0x1a24u, ebx);
    e.w32(esi + 0x1a64u, ebx);
    e.w32(esi + 0x1a68u, ebx);
    e.w32(esi + 0x1a6cu, ebx);
    e.w32(esi + 0x1a70u, ebx);
    e.w32(esi + 0x1a60u, 0xd5f060u);
    e.w32(esi + 0x1a78u, ebx);
    e.w32(esi + 0x1a7cu, ebx);
    e.w32(esi + 0x1a80u, ebx);
    e.w32(esi + 0x1a84u, ebx);
    e.w32(esi + 0x1a74u, 0xd5f088u);
    e.w32(esi + 0x1a88u, ebx);
    e.w32(esi + 0x1a8cu, ebx);
    e.w8(esi + 0x1a90u, (u8)ebx);
    e.w32(esi + 0x1a94u, ebx);
    e.w32(esi + 0x1a9cu, ebx);
    e.w32(esi + 0x1aa0u, ebx);
    e.w32(esi + 0x1aa4u, ebx);
    e.w32(esi + 0x1aa8u, ebx);
    e.w32(esi + 0x1a98u, 0xd5f074u);
    e.w32(esi + 0x1aacu, ebx);
    e.w32(esi + 0x1ab0u, ebx);
    e.w32(esi + 0x1ab4u, ebx);
    e.w32(esi + 0x1ab8u, ebx);
    e.w32(esi + 0x1abcu, ebx);
    e.w32(esi + 0x1ac0u, ebx);
    e.w32(esi + 0x1ac4u, ebx);
    e.w32(esi + 0x1ac8u, ebx);
    e.w32(esi + 0x1accu, ebx);
    e.w32(esi + 0x1ad0u, ebx);
    e.w32(esi + 0x1ad4u, ebx);
    e.w32(esi + 0x1ad8u, ebx);
    e.w32(esi + 0x1adcu, ebx);
    e.w32(esi + 0x1ae0u, ebx);
    e.w32(esi + 0x1ae4u, ebx);
    e.w32(esi + 0x1ae8u, ebx);
    e.w32(esi + 0x1aecu, ebx);
    e.w32(esi + 0x1af0u, ebx);
    e.w32(esi + 0x1af4u, ebx);
    e.w32(esi + 0x1af8u, ebx);
    e.w32(esi + 0x1afcu, ebx);
    e.w32(esi + 0x1b00u, ebx);
    e.w32(esi + 0x1b04u, ebx);
    e.w32(esi + 0x1b08u, ebx);
    e.w32(esi + 0x1b0cu, ebx);
    e.w32(esi + 0x1b10u, ebx);
    e.w32(esi + 0x1b14u, ebx);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x1b5cu, ebx);
    e.w32(esi + 0x1b60u, ebx);
    e.w32(esi + 0x1b64u, ebx);
    e.w32(esi + 0x1b68u, ebx);
    e.w32(esi + 0x1b6cu, ebx);
    e.w32(esi + 0x1b70u, ebx);
    e.w32(esi + 0x1b18u, ebx);
    e.w32(esi + 0x1b1cu, ebx);
    e.w32(esi + 0x1b24u, ebx);
    e.w32(esi + 0x1b28u, ebx);
    e.w32(esi + 0x1b2cu, ebx);
    e.w8(esi + 0x1b30u, (u8)ebx);
    e.w32(esi + 0x1b20u, ebx);
    e.w32(esi + 0x1b40u, ebx);
    e.w32(esi + 0x1b44u, ebx);
    e.w8(esi + 0x1b50u, (u8)ebx);
    e.w32(esi + 0x1b34u, x0.u[0]);
    e.w32(esi + 0x1b38u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    e.w32(esi + 0x1b3cu, x0.u[0]);
    e.w32(esi + 0x1b4cu, ebx);
    e.w8(esi + 0x1b51u, (u8)ebx);
    e.w8(esi + 0x1b53u, (u8)ebx);
    e.w8(esi + 0x1b54u, (u8)ebx);
    e.w8(esi + 0x1b55u, (u8)ebx);
    e.w8(esi + 0x1b74u, (u8)ebx);
    ecx = esi + 0x1b78u;
    e.sw8(esp + 0x468u, 0x13u);
    { e.retslot(esp - 4, 0xb3270eu); CallRet r = e.call(0xb0cce0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb3270eu, 0); eax = r.eax; edx = r.edx; }   // BSP_RenderFrameCounters_Construct
    e.w32(esi + 0x1cf4u, ebx);
    e.w32(esi + 0x1cf8u, ebx);
    e.w32(esi + 0x1cfcu, ebx);
    e.w32(esi + 0x1d00u, ebx);
    e.w32(esi + 0x1d04u, ebx);
    e.w32(esi + 0x1d08u, ebx);
    e.w32(esi + 0x1d0cu, ebx);
    e.w32(esi + 0x1d10u, ebx);
    e.w32(esi + 0x1d14u, ebx);
    e.w32(esi + 0x1d18u, ebx);
    e.w32(esi + 0x1d1cu, ebx);
    e.w32(esi + 0x1d20u, ebx);
    ecx = esi + 0x1d2cu;
    e.sw8(esp + 0x468u, 0x17u);
    { e.retslot(esp - 4, 0xb32769u); CallRet r = e.call(0xb5e270u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb32769u, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererWorkerRecord_Construct
    e.w32(esi + 0x1d84u, ebx);
    eax = 0x1u;
    e.w32(esi + 0x1d80u, eax);
    e.w8(esi + 0x1d8au, (u8)eax);
    e.w8(esi + 0x1d8bu, (u8)ebx);
    e.w8(esi + 0x1d8cu, (u8)ebx);
    e.w32(esi + 0x1d90u, ebx);
    e.w32(esi + 0x197cu, ebx);
    e.w32(esi + 0x1980u, ebx);
    e.w32(esi + 0x1984u, ebx);
    e.w32(esi + 0x1988u, ebx);
    { u32 V = 0x4ccu; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x46cu, 0x18u);
    e.w8(0x108d4b8u, (u8)ebx);
    e.w8(0x108d4b9u, (u8)ebx);
    e.w32(esi + 0x198cu, ebx);
    e.w32(esi + 0x1974u, ebx);
    e.w32(esi + 0x1978u, ebx);
    e.w32(esi + 0x1d24u, ebx);
    e.w32(esi + 0x1d28u, ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb327e6u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb327e6u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x468u, 0x19u);
    if (zf) goto L_b32800;
    ecx = eax;
    { e.retslot(esp - 4, 0xb32800u); CallRet r = e.call(0xb1bb90u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb32800u, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererLuaOwner_Construct
L_b32800:;
    { u32 V = 0x2cu; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x46cu, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb3280fu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb3280fu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x468u, 0x1au);
    if (zf) goto L_b32829;
    ecx = eax;
    { e.retslot(esp - 4, 0xb32829u); CallRet r = e.call(0xb585a0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb32829u, 0); eax = r.eax; edx = r.edx; }   // BSP_ShaderStateDefinitions_Initialize
L_b32829:;
    { u32 V = 0x10u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x46cu, 0x18u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb32838u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb32838u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x468u, 0x1bu);
    if (zf) goto L_b32852;
    ecx = eax;
    { e.retslot(esp - 4, 0xb32852u); CallRet r = e.call(0xb5bf70u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb32852u, 0); eax = r.eax; edx = r.edx; }   // BSP_SystemConstants_ConstructRegistry
L_b32852:;
    ecx = esi;
    e.sw8(esp + 0x468u, 0x18u);
    { e.retslot(esp - 4, 0xb32861u); CallRet r = e.call(0xb27d80u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb32861u, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9Renderer_EnumerateResolutionPairs
    eax = e.r32(esi + 0x1990u);
    ecx = e.r32(eax);
    edx = esp + 0x14u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = e.r32(ecx + 0x14u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xb32876u); CallRet r = e.call(eax, ecx, A, 4, RET_EAX, edx); e.popchk(0xb32876u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // 
    ecx = esp + 0x214u;
    { u32 V = 0xd5f09cu; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb32888u); CallRet r = e.call(0xbf9440u, ecx, A, 2, RET_EAX, edx); e.popchk(0xb32888u, 0); eax = r.eax; edx = r.edx; }   // _strstr
    esp = (u32)(esp + 0x8u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edx = (edx & 0xFFFFFF00u) | (u8)((!zf) ? 1 : 0);
    ecx = esi;
    e.w8(esi + 0x1d88u, (u8)edx);
    e.w32(esi + 0x14u, ebx);
    { e.retslot(esp - 4, 0xb328a0u); CallRet r = e.call(0xb2c8e0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb328a0u, 0); eax = r.eax; edx = r.edx; }   // BSP_D3D9Renderer_GatherCapabilities
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb328a7u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xb328a7u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0xcu, eax);
    { u32 A = eax, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x468u, 0x1cu);
    if (zf) goto L_b328c3;
    ecx = eax;
    { e.retslot(esp - 4, 0xb328c1u); CallRet r = e.call(0xb33da0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb328c1u, 0); eax = r.eax; edx = r.edx; }   // BSP_RendererControlWorker_Construct
    goto L_b328c5;
L_b328c3:;
    eax = 0u;
L_b328c5:;
    e.sw8(esp + 0x468u, 0x18u);
    e.w32(esi + 0x1970u, eax);
    { e.retslot(esp - 4, 0xb328d8u); CallRet r = e.call(0xbd1860u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xb328d8u, 0); eax = r.eax; edx = r.edx; }   // BSP_CriticalSection_Create
    ecx = e.sr32(esp + 0x460u);
    e.w32(esi + 0x199cu, eax);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x460u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace rr
