#pragma once
// SINH TU DONG boi tools\fxlift.py - khong sua tay
#include "dp_lift.h"
namespace dp {

// 0xc5b1b0 Dyn_World_IntegratePositions: 711 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c5b1b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0xfcu);
    { u32 A = e.r32(ebx + 0x290u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_c5bb1e;
    edi = e.r32(ebx + 0x204u);
    ebp = ebx + 0x208u;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c5bb1e;
    s0 = ld(e.srf(esp + 0x10cu));
    s1 = e.r64f(0xd7a220u);
L_c5b1e7:;
    eax = e.r32(edi + 0x50u);
    esi = e.r32(edi + 0x4u);
    { u32 A = eax; u32 R = A >> 4; eax = R; }
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c5bb0c;
    s2 = ld(e.rf(esi));
    s2 = ext_add<PC>(s2, ld(e.rf(esi + 0x20u)));
    e.swf(esp + 0xf0u, st32(s2));
    s2 = ld(e.rf(esi + 0x24u));
    s2 = ext_add<PC>(s2, ld(e.rf(esi + 0x4u)));
    e.swf(esp + 0xf4u, st32(s2));
    s2 = ld(e.rf(esi + 0x28u));
    s2 = ext_add<PC>(s2, ld(e.rf(esi + 0x8u)));
    e.swf(esp + 0xf8u, st32(s2));
    s2 = ld(e.srf(esp + 0xf0u));
    s2 = ext_mul<PC>(s2, s0);
    e.swf(esp + 0xc0u, st32(s2));
    s2 = ld(e.srf(esp + 0xf4u));
    s2 = ext_mul<PC>(s2, s0);
    e.swf(esp + 0xc4u, st32(s2));
    s2 = ld(e.srf(esp + 0xf8u));
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xc8u, st32(s1));
    s1 = ld(e.rf(edi + 0x2cu));
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0xc0u)));
    e.swf(esp + 0x90u, st32(s1));
    ecx = e.sr32(esp + 0x90u);
    s1 = ld(e.rf(edi + 0x30u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0xc8u)));
    e.swf(esp + 0x98u, st32(s1));
    edx = e.sr32(esp + 0x98u);
    s1 = ld(e.rf(edi + 0x34u));
    e.w32(edi + 0x2cu, ecx);
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0xccu)));
    e.w32(edi + 0x30u, edx);
    e.swf(esp + 0x9cu, st32(s1));
    eax = e.sr32(esp + 0x9cu);
    e.w32(edi + 0x34u, eax);
    s1 = ld(e.rf(esi + 0x2cu));
    s1 = ext_add<PC>(s1, ld(e.rf(esi + 0xcu)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(esi + 0x30u));
    s1 = ext_add<PC>(s1, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(esi + 0x34u));
    s1 = ext_add<PC>(s1, ld(e.rf(esi + 0x14u)));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = ld(e.srf(esp + 0x28u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5b308u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5b308u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xd7a310u));
    s1 = ld(e.srf(esp + 0x10u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c5b804;
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x10cu)));
    s0 = ext_div<PC>(s0, e.r64f(0xd7a220u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(edi + 0x24u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x20u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x28u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0xcu));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x14u));
    s6 = ld(e.srf(esp + 0x24u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s6 = ext_mul<PC>(s6, s1);
    e.swf(esp + 0x40u, st32(s6));
    s6 = s2;
    s6 = ext_mul<PC>(s6, s5);
    e.swf(esp + 0x44u, st32(s6));
    s5 = ext_mul<PC>(s5, s4);
    e.swf(esp + 0x48u, st32(s5));
    s5 = ld(e.srf(esp + 0x40u));
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x5cu, st32(s4));
    s4 = ld(e.srf(esp + 0x44u));
    s0 = ext_sub<PC>(s0, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x60u, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s3 = ext_sub<PC>(s3, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x64u, st32(s3));
    s3 = ld(e.srf(esp + 0x64u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, s2);
    s5 = ld(e.srf(esp + 0x60u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, s0);
    s4 = ext_sub<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x6cu, st32(s5));
    s5 = ld(e.srf(esp + 0x5cu));
    s6 = s5;
    s0 = ext_mul<PC>(s0, s6);
    s6 = s1;
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s0; s0 = T; }
    s3 = ext_sub<PC>(s5, s3);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x70u, st32(s4));
    s1 = ext_mul<PC>(s1, s3);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xd8u, st32(s1));
    s1 = ld(e.srf(esp + 0x70u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0xdcu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0xe0u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x5cu)));
    e.swf(esp + 0xa8u, st32(s1));
    s1 = ld(e.srf(esp + 0x60u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0xacu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x64u)));
    e.swf(esp + 0xb0u, st32(s0));
    s0 = ld(e.srf(esp + 0xa8u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xd8u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0xacu));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xdcu)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.srf(esp + 0xb0u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xe0u)));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x84u, st32(s0));
    ecx = e.sr32(esp + 0x84u);
    s0 = ld(e.srf(esp + 0x7cu));
    e.w32(edi + 0x20u, ecx);
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x44u)));
    e.swf(esp + 0x88u, st32(s0));
    edx = e.sr32(esp + 0x88u);
    s0 = ld(e.srf(esp + 0x80u));
    e.w32(edi + 0x24u, edx);
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x8cu, st32(s0));
    eax = e.sr32(esp + 0x8cu);
    e.w32(edi + 0x28u, eax);
    s0 = ld(e.rf(edi + 0x18u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x14u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(edi + 0x1cu));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x14u));
    s6 = ld(e.srf(esp + 0x24u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s6 = ext_mul<PC>(s6, s1);
    e.swf(esp + 0x34u, st32(s6));
    s6 = s2;
    s6 = ext_mul<PC>(s6, s5);
    e.swf(esp + 0x38u, st32(s6));
    s5 = ext_mul<PC>(s5, s4);
    e.swf(esp + 0x3cu, st32(s5));
    s5 = ld(e.srf(esp + 0x34u));
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x50u, st32(s4));
    s4 = ld(e.srf(esp + 0x38u));
    s0 = ext_sub<PC>(s0, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x54u, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s3 = ext_sub<PC>(s3, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x58u, st32(s3));
    s3 = ld(e.srf(esp + 0x58u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, s2);
    s5 = ld(e.srf(esp + 0x54u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, s0);
    s4 = ext_sub<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x9cu, st32(s5));
    s5 = ld(e.srf(esp + 0x50u));
    s6 = s5;
    s0 = ext_mul<PC>(s0, s6);
    s6 = s1;
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s0; s0 = T; }
    s3 = ext_sub<PC>(s5, s3);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0xa0u, st32(s4));
    s1 = ext_mul<PC>(s1, s3);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.swf(esp + 0xa4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FSIN, s0, 0.0);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x9cu));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xccu, st32(s1));
    s1 = ld(e.srf(esp + 0xa0u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0xd0u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0xa4u)));
    e.swf(esp + 0xd4u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s0 = e.x87op(X87_FCOS, s0, 0.0);
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x68u));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0xb4u, st32(s1));
    s1 = ld(e.srf(esp + 0x54u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0xb8u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0xbcu, st32(s0));
    s0 = ld(e.srf(esp + 0xb4u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xccu)));
    e.swf(esp + 0xe4u, st32(s0));
    s0 = ld(e.srf(esp + 0xb8u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xd0u)));
    e.swf(esp + 0xe8u, st32(s0));
    s0 = ld(e.srf(esp + 0xbcu));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xd4u)));
    e.swf(esp + 0xecu, st32(s0));
    s0 = ld(e.srf(esp + 0xe4u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0xfcu, st32(s0));
    ecx = e.sr32(esp + 0xfcu);
    s0 = ld(e.srf(esp + 0xe8u));
    e.w32(edi + 0x14u, ecx);
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x100u, st32(s0));
    edx = e.sr32(esp + 0x100u);
    s0 = ld(e.srf(esp + 0xecu));
    e.w32(edi + 0x18u, edx);
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x104u, st32(s0));
    eax = e.sr32(esp + 0x104u);
    e.w32(edi + 0x1cu, eax);
    s0 = ld(e.rf(edi + 0x24u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.rf(edi + 0x20u));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s2 = ld(e.rf(edi + 0x28u));
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5b70fu); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5b70fu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0xcu, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.wf(edi + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x1cu));
    s1 = ext_div<PC>(s1, s0);
    e.wf(edi + 0x24u, st32(s1));
    s0 = ext_div<PC>(ld(e.srf(esp + 0x14u)), s0);
    e.wf(edi + 0x28u, st32(s0));
    s0 = ld(e.rf(edi + 0x18u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + 0x28u)));
    s1 = ld(e.rf(edi + 0x1cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x24u)));
    s0 = ext_sub<PC>(s0, s1);
    e.wf(edi + 0x8u, st32(s0));
    s0 = ld(e.rf(edi + 0x20u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + 0x1cu)));
    s1 = ld(e.rf(edi + 0x28u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x14u)));
    s0 = ext_sub<PC>(s0, s1);
    e.wf(edi + 0xcu, st32(s0));
    s0 = ld(e.rf(edi + 0x14u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + 0x24u)));
    s1 = ld(e.rf(edi + 0x18u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x20u)));
    s0 = ext_sub<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edi + 0x10u, st32(s0));
    s1 = ld(e.rf(edi + 0xcu));
    s2 = ld(e.rf(edi + 0x8u));
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s2);
    s1 = ext_add<PC>(s1, s2);
    s2 = s0;
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5b79cu); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5b79cu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.wf(edi + 0x8u, st32(s1));
    s1 = ld(e.rf(edi + 0xcu));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    e.wf(edi + 0xcu, st32(s1));
    s2 = ld(e.rf(edi + 0x10u));
    s0 = ext_div<PC>(s2, s0);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    e.wf(edi + 0x10u, st32(s1));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x24u)));
    s2 = ld(e.rf(edi + 0x28u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.wf(edi + 0x14u, st32(s0));
    s0 = ld(e.rf(edi + 0x8u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + 0x28u)));
    s1 = ld(e.rf(edi + 0x20u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x10u)));
    s0 = ext_sub<PC>(s0, s1);
    e.wf(edi + 0x18u, st32(s0));
    s0 = ld(e.rf(edi + 0xcu));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + 0x20u)));
    s1 = ld(e.rf(edi + 0x24u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x8u)));
    s0 = ext_sub<PC>(s0, s1);
    e.wf(edi + 0x1cu, st32(s0));
    goto L_c5b806;
L_c5b804:;
L_c5b806:;
    s0 = ld(e.rf(esi + 0xbcu));
    s1 = ld(e.srf(esp + 0x10cu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = 1.0;
    s3 = s2;
    s0 = ext_sub<PC>(s3, s0);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = 0.0;
    s3 = ld(e.srf(esp + 0x10u));
    { Extended A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c5b83e;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    goto L_c5b847;
L_c5b83e:;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x0.u[0]);
L_c5b847:;
    s3 = ld(e.srf(esp + 0x28u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(esi + 0xcu)));
    e.wf(esi + 0xcu, st32(s4));
    s4 = ld(e.rf(esi + 0x10u));
    s4 = ext_mul<PC>(s4, s3);
    e.wf(esi + 0x10u, st32(s4));
    s3 = ext_mul<PC>(s3, ld(e.rf(esi + 0x14u)));
    e.wf(esi + 0x14u, st32(s3));
    s3 = ld(e.rf(esi + 0xb8u));
    s3 = ext_mul<PC>(s3, s1);
    s0 = ext_sub<PC>(s0, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    { Extended A = s2, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c5b889;
    x1 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x28u, x1.u[0]);
    goto L_c5b88f;
L_c5b889:;
    e.sw32(esp + 0x28u, x0.u[0]);
L_c5b88f:;
    s1 = ld(e.rf(esi));
    s2 = ld(e.srf(esp + 0x28u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    e.wf(esi, st32(s2));
    s3 = ld(e.rf(esi + 0x4u));
    s3 = ext_mul<PC>(s3, s1);
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0xcu));
    e.wf(esi + 0x4u, st32(s3));
    s4 = ld(e.rf(esi + 0x8u));
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0xcu));
    e.wf(esi + 0x8u, st32(s3));
    s4 = ld(e.rf(esi + 0x10u));
    s5 = ld(e.rf(esi + 0xcu));
    s6 = ld(e.rf(esi + 0x14u));
    s7 = s5;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s4;
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, s5);
    s4 = ext_add<PC>(s4, s5);
    e.swf(esp + 0x14u, st32(s4));
    s4 = s2;
    s2 = ext_mul<PC>(s2, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s2);
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.rf(esi + 0x18u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s1 = s2;
    if ((cf||zf)) goto L_c5b978;
    s0 = s1;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5b91cu); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5b91cu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0xcu, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.wf(esi, st32(s2));
    s2 = ld(e.rf(esi + 0x4u));
    s2 = ext_div<PC>(s2, s0);
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    s2 = ext_mul<PC>(s2, s1);
    e.wf(esi + 0x4u, st32(s2));
    s2 = ld(e.rf(esi + 0x8u));
    s0 = ext_div<PC>(s2, s0);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xcu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0xcu)));
    e.wf(esi + 0x8u, st32(s0));
    s0 = ld(e.srf(esp + 0x10cu));
    goto L_c5b97a;
L_c5b978:;
L_c5b97a:;
    s1 = ld(e.rf(esi + 0x1cu));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c5ba23;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x10u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.rf(esi + 0xcu));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = ld(e.rf(esi + 0x14u));
    e.swf(esp + 0x1cu, st32(s2));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5b9d3u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5b9d3u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0xcu, st32(s0));
    x0 = X{{0u, 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.wf(esi + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = ext_div<PC>(s1, s0);
    e.wf(esi + 0x10u, st32(s1));
    s0 = ext_div<PC>(ld(e.srf(esp + 0x18u)), s0);
    e.wf(esi + 0x14u, st32(s0));
    s0 = ld(e.rf(esi + 0x1cu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0xcu)));
    e.wf(esi + 0xcu, st32(s1));
    s1 = ld(e.rf(esi + 0x10u));
    s1 = ext_mul<PC>(s1, s0);
    e.wf(esi + 0x10u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(esi + 0x14u)));
    e.wf(esi + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x10cu));
L_c5ba23:;
    s1 = ld(e.rf(esi + 0x10u));
    s2 = ld(e.rf(esi + 0xcu));
    s3 = ld(e.rf(esi + 0x14u));
    s4 = ld(e.rf(ebx + 0x40u));
    s5 = s2;
    s2 = ext_mul<PC>(s2, s5);
    s5 = s1;
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s3 = ext_mul<PC>(s3, s3);
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c5bac0;
    s1 = ld(e.rf(esi + 0x4u));
    s2 = ld(e.rf(esi));
    s3 = ld(e.rf(esi + 0x8u));
    s4 = ld(e.rf(ebx + 0x3cu));
    s5 = s1;
    s1 = ext_mul<PC>(s1, s5);
    s5 = s2;
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s3 = ext_mul<PC>(s3, s3);
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c5bac0;
    { u32 A = e.r32(edi + 0x54u), B = (u32)(0xffffffffu); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; e.w32(edi + 0x54u, R); (void)R; }
    if (!sf) goto L_c5baca;
    s1 = ld(e.rf(esi));
    s2 = e.r64f(0xd7a390u);
    s1 = ext_mul<PC>(s1, s2);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.wf(esi, st32(s2));
    s2 = ld(e.rf(esi + 0x4u));
    s2 = ext_mul<PC>(s2, s1);
    e.wf(esi + 0x4u, st32(s2));
    s2 = ld(e.rf(esi + 0x8u));
    s2 = ext_mul<PC>(s2, s1);
    e.wf(esi + 0x8u, st32(s2));
    s2 = ld(e.rf(esi + 0xcu));
    s2 = ext_mul<PC>(s2, s1);
    e.wf(esi + 0xcu, st32(s2));
    s2 = ld(e.rf(esi + 0x10u));
    s2 = ext_mul<PC>(s2, s1);
    e.wf(esi + 0x10u, st32(s2));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x14u)));
    e.wf(esi + 0x14u, st32(s1));
    e.w32(edi + 0x50u, (u32)(e.r32(edi + 0x50u) | 0x2u));
    goto L_c5baca;
L_c5bac0:;
    e.w32(edi + 0x50u, (u32)(e.r32(edi + 0x50u) & 0xffffffedu));
    ecx = e.r32(ebx + 0x44u);
    e.w32(edi + 0x54u, ecx);
L_c5baca:;
    s1 = e.r64f(0xd7a220u);
    e.w32(esi + 0x40u, x0.u[0]);
    e.w32(esi + 0x3cu, x0.u[0]);
    e.w32(esi + 0x38u, x0.u[0]);
    e.w32(esi + 0x4cu, x0.u[0]);
    e.w32(esi + 0x48u, x0.u[0]);
    e.w32(esi + 0x44u, x0.u[0]);
    e.w32(esi + 0x28u, x0.u[0]);
    e.w32(esi + 0x24u, x0.u[0]);
    e.w32(esi + 0x20u, x0.u[0]);
    e.w32(esi + 0x34u, x0.u[0]);
    e.w32(esi + 0x30u, x0.u[0]);
    e.w32(esi + 0x2cu, x0.u[0]);
L_c5bb0c:;
    edi = e.r32(edi + 0x84u);
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c5b1e7; }
L_c5bb1e:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xfcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc4be10 DYN_SAPBroadPhaseManager2_MoveAxisEndpoints_00C4BE10: 377 lenh exe, ret 0xc
template <int PC, class E> CallRet l_c4be10(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x14u);
    eax = e.sr32(esp + 0x1cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x28u);
    ecx = e.r32(eax + ebp * 4 + 0x20u);
    s0 = ld(e.rf(eax + ebp * 4 + 0x4u));
    e.wf(ecx, st32(s0));
    edx = e.r32(eax + ebp * 4 + 0x2cu);
    s0 = ld(e.rf(eax + ebp * 4 + 0x10u));
    ecx = ebp;
    ecx = ecx * 0x34u;
    e.wf(edx, st32(s0));
    edx = e.sr32(esp + 0x20u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + ebp * 4 + 0x20u);
    ebx = e.r32(esi + 0x4u);
    x0 = X{{e.r32(esi), 0u, 0u, 0u}};
    eax = esi + 0xcu;
    edx = ecx + edx + 0x4u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax);
    e.sw32(esp + 0x20u, eax);
    eax = edx + 0x20u;
    ebx = (u32)(ebx & 0xfffffffeu);
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ecx = esi;
    e.sw32(esp + 0x18u, edx);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x14u, ecx);
    if (zf) goto L_c4bee0;
    edi = edi;
L_c4be70:;
    s0 = ld(e.rf(edi));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4bea9;
    eax = e.r32(edi + 0x4u);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4be9c;
    edx = e.sr32(esp + 0x28u);
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    eax = (u32)(eax & 0xfffffffeu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ecx = ebp;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc4be94u); CallRet r = e.callx(0xc4bd60u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4be94u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // DYN_SAPBroadPhaseManager2_ApplyPairDecision_00C4BD60
    ecx = e.sr32(esp + 0x14u);
    edx = e.sr32(esp + 0x18u);
L_c4be9c:;
    edi = e.r32(edi + 0xcu);
    esi = e.r32(esi + 0xcu);
    eax = edx + 0x20u;
    { u32 A = edi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c4be70; }
L_c4bea9:;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4bee0;
    { u32 A = e.r32(esi + 0xcu), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4bffc;
    edx = e.r32(ecx + 0x8u);
    eax = e.sr32(esp + 0x20u);
    edi = e.r32(eax);
    e.w32(edx + 0xcu, edi);
    edx = e.r32(eax);
    edi = e.r32(ecx + 0x8u);
    e.w32(edx + 0x8u, edi);
    edx = e.r32(esi + 0xcu);
    e.w32(eax, edx);
    e.w32(ecx + 0x8u, esi);
    eax = e.r32(esi + 0xcu);
    e.w32(eax + 0x8u, ecx);
    e.w32(esi + 0xcu, ecx);
    goto L_c4bffc;
L_c4bee0:;
    esi = e.r32(ecx + 0x8u);
    edx = (u32)(edx + 0x10u);
    { u32 A = esi, B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ecx;
    e.sw32(esp + 0x30u, edi);
    e.sw32(esp + 0x10u, esi);
    if (zf) goto L_c4bffc;
    goto L_c4bf04;
L_c4bf00:;
    esi = e.sr32(esp + 0x10u);
L_c4bf04:;
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.rf(esi));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4bfce;
    eax = e.r32(esi + 0x4u);
    edi = eax;
    edi = (u32)(edi & 0xfffffffeu);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4bfa7;
    { u8 A = e.r8(ebx + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4bf30;
    { u8 A = e.r8(edi + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4bfa7;
L_c4bf30:;
    ecx = ebp;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    esi = 0x1u;
    edx = (u32)(edx & 0x3u);
    eax = e.r32(edi + edx * 4 + 0x2cu);
    ecx = edx;
    { u32 A = esi; esi = A << (ecx & 31); }
    ecx = e.r32(ebx + edx * 4 + 0x20u);
    s0 = ld(e.rf(ecx));
    s1 = ld(e.rf(eax));
    { double T = s1; s1 = s0; s0 = T; }
    esi = (u32)(esi & 0x3u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bfa3;
    ecx = e.r32(edi + edx * 4 + 0x20u);
    s0 = ld(e.rf(ecx));
    edx = e.r32(ebx + edx * 4 + 0x2cu);
    s1 = ld(e.rf(edx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bfa3;
    eax = e.r32(ebx + esi * 4 + 0x20u);
    s0 = ld(e.rf(eax));
    ecx = e.r32(edi + esi * 4 + 0x2cu);
    s1 = ld(e.rf(ecx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bfa3;
    edx = e.r32(edi + esi * 4 + 0x20u);
    s0 = ld(e.rf(edx));
    eax = e.r32(ebx + esi * 4 + 0x2cu);
    s1 = ld(e.rf(eax));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bfa3;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc4bfa3u); CallRet r = e.callx(0xc3ffe0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4bfa3u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0
L_c4bfa3:;
    esi = e.sr32(esp + 0x10u);
L_c4bfa7:;
    ecx = e.sr32(esp + 0x30u);
    eax = e.sr32(esp + 0x18u);
    esi = e.r32(esi + 0x8u);
    edx = e.r32(ecx + 0x8u);
    ecx = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x10u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, esi);
    e.sw32(esp + 0x30u, edx);
    edi = edx;
    if (!zf) { e.tick(); goto L_c4bf00; }
L_c4bfce:;
    { u32 A = edi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4bffc;
    { u32 A = e.r32(edi + 0x8u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4bffc;
    edx = e.r32(ecx + 0x8u);
    eax = e.sr32(esp + 0x20u);
    esi = e.r32(eax);
    e.w32(edx + 0xcu, esi);
    edx = e.r32(eax);
    esi = e.r32(ecx + 0x8u);
    e.w32(edx + 0x8u, esi);
    e.w32(eax, edi);
    eax = e.r32(edi + 0x8u);
    e.w32(ecx + 0x8u, eax);
    edx = e.r32(edi + 0x8u);
    e.w32(edx + 0xcu, ecx);
    e.w32(edi + 0x8u, ecx);
L_c4bffc:;
    eax = e.sr32(esp + 0x2cu);
    ecx = e.r32(eax + ebp * 4 + 0x2cu);
    eax = e.sr32(esp + 0x18u);
    esi = e.r32(ecx + 0x4u);
    edx = e.r32(ecx + 0xcu);
    x0 = X{{e.r32(ecx), 0u, 0u, 0u}};
    eax = (u32)(eax + 0x20u);
    esi = (u32)(esi & 0xfffffffeu);
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = ecx;
    e.sw32(esp + 0x14u, ecx);
    e.sw32(esp + 0x1cu, x0.u[0]);
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x10u, edx);
    if (!zf) goto L_c4c059;
L_c4c030:;
    eax = e.sr32(esp + 0x18u);
    edx = e.r32(ecx + 0x8u);
    eax = (u32)(eax + 0x10u);
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = ecx;
    e.sw32(esp + 0x30u, ebx);
    e.sw32(esp + 0x10u, edx);
    e.sw32(esp + 0x2cu, eax);
    if (zf) goto L_c4c261;
    goto L_c4c168;
L_c4c055:;
    edx = e.sr32(esp + 0x10u);
L_c4c059:;
    s0 = ld(e.rf(edx));
    s1 = ld(e.srf(esp + 0x1cu));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4c125;
    eax = e.r32(edx + 0x4u);
    edi = eax;
    edi = (u32)(edi & 0xfffffffeu);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c104;
    { u8 A = e.r8(esi + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c085;
    { u8 A = e.r8(edi + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4c104;
L_c4c085:;
    ecx = ebp;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    ebx = 0x1u;
    edx = (u32)(edx & 0x3u);
    eax = e.r32(edi + edx * 4 + 0x2cu);
    ecx = edx;
    { u32 A = ebx; ebx = A << (ecx & 31); }
    ecx = e.r32(esi + edx * 4 + 0x20u);
    s0 = ld(e.rf(ecx));
    s1 = ld(e.rf(eax));
    { double T = s1; s1 = s0; s0 = T; }
    ebx = (u32)(ebx & 0x3u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c0f8;
    ecx = e.r32(edi + edx * 4 + 0x20u);
    s0 = ld(e.rf(ecx));
    edx = e.r32(esi + edx * 4 + 0x2cu);
    s1 = ld(e.rf(edx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c0f8;
    eax = e.r32(esi + ebx * 4 + 0x20u);
    s0 = ld(e.rf(eax));
    ecx = e.r32(edi + ebx * 4 + 0x2cu);
    s1 = ld(e.rf(ecx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c0f8;
    edx = e.r32(edi + ebx * 4 + 0x20u);
    s0 = ld(e.rf(edx));
    eax = e.r32(esi + ebx * 4 + 0x2cu);
    s1 = ld(e.rf(eax));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c0f8;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x2cu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc4c0f8u); CallRet r = e.callx(0xc3ffe0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4c0f8u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0
L_c4c0f8:;
    ecx = e.sr32(esp + 0x14u);
    ebx = e.sr32(esp + 0x30u);
    edx = e.sr32(esp + 0x10u);
L_c4c104:;
    eax = e.r32(ebx + 0xcu);
    edx = e.r32(edx + 0xcu);
    e.sw32(esp + 0x30u, eax);
    eax = e.sr32(esp + 0x18u);
    ebx = e.sr32(esp + 0x30u);
    eax = (u32)(eax + 0x20u);
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, edx);
    if (!zf) { e.tick(); goto L_c4c055; }
L_c4c125:;
    { u32 A = ecx, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) { e.tick(); goto L_c4c030; }
    { u32 A = e.r32(ebx + 0xcu), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c261;
    edx = e.r32(ecx + 0x8u);
    eax = e.r32(ecx + 0xcu);
    e.w32(edx + 0xcu, eax);
    edx = e.r32(ecx + 0xcu);
    eax = e.r32(ecx + 0x8u);
    e.w32(edx + 0x8u, eax);
    edx = e.r32(ebx + 0xcu);
    e.w32(ecx + 0x8u, ebx);
    edi = e.sr32(esp); esp += 4;
    e.w32(ecx + 0xcu, edx);
    eax = e.r32(ebx + 0xcu);
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0x8u, ecx);
    ebp = e.sr32(esp); esp += 4;
    e.w32(ebx + 0xcu, ecx);
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_c4c164:;
    edx = e.sr32(esp + 0x10u);
L_c4c168:;
    s0 = ld(e.srf(esp + 0x1cu));
    s1 = ld(e.rf(edx));
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4c234;
    eax = e.r32(edx + 0x4u);
    edi = eax;
    edi = (u32)(edi & 0xfffffffeu);
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c21a;
    { u8 A = e.r8(esi + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c198;
    { u8 A = e.r8(edi + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4c21a;
L_c4c198:;
    ecx = ebp;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    ebx = 0x1u;
    edx = (u32)(edx & 0x3u);
    eax = e.r32(edi + edx * 4 + 0x2cu);
    ecx = edx;
    { u32 A = ebx; ebx = A << (ecx & 31); }
    ecx = e.r32(esi + edx * 4 + 0x20u);
    s0 = ld(e.rf(ecx));
    s1 = ld(e.rf(eax));
    { double T = s1; s1 = s0; s0 = T; }
    ebx = (u32)(ebx & 0x3u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c20e;
    ecx = e.r32(edi + edx * 4 + 0x20u);
    s0 = ld(e.rf(ecx));
    edx = e.r32(esi + edx * 4 + 0x2cu);
    s1 = ld(e.rf(edx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c20e;
    eax = e.r32(esi + ebx * 4 + 0x20u);
    s0 = ld(e.rf(eax));
    ecx = e.r32(edi + ebx * 4 + 0x2cu);
    s1 = ld(e.rf(ecx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c20e;
    edx = e.r32(edi + ebx * 4 + 0x20u);
    s0 = ld(e.rf(edx));
    eax = e.r32(esi + ebx * 4 + 0x2cu);
    s1 = ld(e.rf(eax));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4c20e;
    ecx = e.sr32(esp + 0x28u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ebx = edi;
    eax = esi;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4c20eu); CallRet r = e.callx(0xc4bcd0u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4c20eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPBroadPhaseManager2_ErasePair_00C4BCD0
L_c4c20e:;
    ecx = e.sr32(esp + 0x14u);
    ebx = e.sr32(esp + 0x30u);
    edx = e.sr32(esp + 0x10u);
L_c4c21a:;
    edx = e.r32(edx + 0x8u);
    { u32 A = edx, B = (u32)(e.sr32(esp + 0x2cu)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(ebx + 0x8u);
    e.sw32(esp + 0x10u, edx);
    e.sw32(esp + 0x30u, eax);
    ebx = eax;
    if (!zf) { e.tick(); goto L_c4c164; }
L_c4c234:;
    { u32 A = ebx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c261;
    { u32 A = e.r32(ebx + 0x8u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c261;
    edx = e.r32(ecx + 0x8u);
    eax = e.r32(ecx + 0xcu);
    e.w32(edx + 0xcu, eax);
    edx = e.r32(ecx + 0xcu);
    eax = e.r32(ecx + 0x8u);
    e.w32(edx + 0x8u, eax);
    e.w32(ecx + 0xcu, ebx);
    edx = e.r32(ebx + 0x8u);
    e.w32(ecx + 0x8u, edx);
    eax = e.r32(ebx + 0x8u);
    e.w32(eax + 0xcu, ecx);
    e.w32(ebx + 0x8u, ecx);
L_c4c261:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x14u);
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xc41550 Dyn_World_IntegrateVelocities: 397 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c41550(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    edx = e.r32(esi + 0x204u);
    esp = (u32)(esp - 0xecu);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = esi + 0x208u;
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c41ac2;
    s0 = ld(e.srf(ebp + 0x8u));
    x0 = X{{0u, 0u, 0u, 0u}};
    s1 = 1.0;
L_c41579:;
    eax = e.r32(edx + 0x50u);
    { u32 A = eax; u32 R = A >> 4; eax = R; }
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c41ab0;
    ecx = e.r32(edx + 0x4u);
    s2 = ld(e.rf(ecx + 0x50u));
    s2 = ext_mul<PC>(s2, s0);
    e.swf(esp + 0x8u, st32(s2));
    s2 = ld(e.rf(ecx + 0x38u));
    s3 = ld(e.srf(esp + 0x8u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x78u, st32(s3));
    s3 = ld(e.rf(ecx + 0x3cu));
    s3 = ext_mul<PC>(s3, s2);
    e.swf(esp + 0x7cu, st32(s3));
    s2 = ext_mul<PC>(s2, ld(e.rf(ecx + 0x40u)));
    e.swf(esp + 0x80u, st32(s2));
    s2 = ld(e.rf(ecx));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x60u, st32(s2));
    eax = e.sr32(esp + 0x60u);
    s2 = ld(e.rf(ecx + 0x4u));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x7cu)));
    e.swf(esp + 0x64u, st32(s2));
    s2 = ld(e.rf(ecx + 0x8u));
    e.w32(ecx, eax);
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x80u)));
    eax = e.sr32(esp + 0x64u);
    e.w32(ecx + 0x4u, eax);
    e.swf(esp + 0x68u, st32(s2));
    eax = e.sr32(esp + 0x68u);
    e.w32(ecx + 0x8u, eax);
    { u8 A = e.r8(edx + 0x50u), B = (u8)(0x4u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4163d;
    s2 = ld(e.rf(esi + 0x4u));
    s2 = ext_mul<PC>(s2, s0);
    e.swf(esp + 0x90u, st32(s2));
    s2 = ld(e.rf(esi + 0x8u));
    s2 = ext_mul<PC>(s2, s0);
    e.swf(esp + 0x94u, st32(s2));
    s2 = ld(e.rf(esi + 0xcu));
    s2 = ext_mul<PC>(s2, s0);
    e.swf(esp + 0x98u, st32(s2));
    s2 = ld(e.rf(ecx));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x90u)));
    e.wf(ecx, st32(s2));
    s2 = ld(e.rf(ecx + 0x4u));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x94u)));
    e.wf(ecx + 0x4u, st32(s2));
    s2 = ld(e.rf(ecx + 0x8u));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x98u)));
    e.wf(ecx + 0x8u, st32(s2));
L_c4163d:;
    s2 = ld(e.rf(ecx + 0xb8u));
    s2 = ext_mul<PC>(s2, s0);
    s1 = ext_sub<PC>(s1, s2);
    e.swf(esp + 0x8u, st32(s1));
    s1 = 0.0;
    s2 = ld(e.srf(esp + 0x8u));
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c41665;
    x1 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x1.u[0]);
    goto L_c4166b;
L_c41665:;
    e.sw32(esp + 0xcu, x0.u[0]);
L_c4166b:;
    s1 = ld(e.rf(ecx));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.wf(ecx, st32(s2));
    s2 = ld(e.rf(ecx + 0x4u));
    s2 = ext_mul<PC>(s2, s1);
    e.wf(ecx + 0x4u, st32(s2));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx + 0x8u)));
    e.wf(ecx + 0x8u, st32(s1));
    x1 = X{{e.r32(edx + 0x8u), 0u, 0u, 0u}};
    s1 = ld(e.rf(ecx + 0x54u));
    e.sw32(esp + 0x3cu, x1.u[0]);
    e.swf(esp + 0x8u, st32(s1));
    x1 = X{{e.r32(edx + 0x14u), 0u, 0u, 0u}};
    s1 = ld(e.rf(edx + 0x8u));
    e.sw32(esp + 0x40u, x1.u[0]);
    s2 = ld(e.srf(esp + 0x8u));
    x1 = X{{e.r32(edx + 0x20u), 0u, 0u, 0u}};
    s3 = s2;
    e.sw32(esp + 0x44u, x1.u[0]);
    s1 = ext_mul<PC>(s1, s3);
    x1 = X{{e.r32(edx + 0xcu), 0u, 0u, 0u}};
    { Extended T = s2; s2 = s1; s1 = T; }
    e.sw32(esp + 0x48u, x1.u[0]);
    x1 = X{{e.r32(edx + 0x18u), 0u, 0u, 0u}};
    e.swf(esp + 0x30u, st32(s2));
    e.sw32(esp + 0x4cu, x1.u[0]);
    s2 = ld(e.rf(edx + 0xcu));
    x1 = X{{e.r32(edx + 0x24u), 0u, 0u, 0u}};
    s2 = ext_mul<PC>(s2, s1);
    e.sw32(esp + 0x50u, x1.u[0]);
    x1 = X{{e.r32(edx + 0x10u), 0u, 0u, 0u}};
    e.sw32(esp + 0x54u, x1.u[0]);
    e.swf(esp + 0x34u, st32(s2));
    x1 = X{{e.r32(edx + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x58u, x1.u[0]);
    s1 = ext_mul<PC>(s1, ld(e.rf(edx + 0x10u)));
    x1 = X{{e.r32(edx + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x5cu, x1.u[0]);
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.rf(ecx + 0x58u));
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.rf(edx + 0x14u));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x24u, st32(s2));
    s2 = ld(e.rf(edx + 0x18u));
    s2 = ext_mul<PC>(s2, s1);
    e.swf(esp + 0x28u, st32(s2));
    s1 = ext_mul<PC>(s1, ld(e.rf(edx + 0x1cu)));
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.rf(ecx + 0x5cu));
    e.swf(esp + 0x8u, st32(s1));
    s1 = ld(e.rf(edx + 0x20u));
    s2 = ld(e.srf(esp + 0x8u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.rf(edx + 0x24u));
    s2 = ext_mul<PC>(s2, s1);
    e.swf(esp + 0x1cu, st32(s2));
    s1 = ext_mul<PC>(s1, ld(e.rf(edx + 0x28u)));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = ld(e.srf(esp + 0x24u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.sw64f(esp + 0xb8u, s2);
    s3 = ld(e.srf(esp + 0x30u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x3cu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_add<PC>(s2, s5);
    s5 = ld(e.srf(esp + 0x44u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s2 = ext_add<PC>(s2, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    e.wf(ecx + 0x60u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x40u)));
    e.sw64f(esp + 0xd8u, s5);
    s6 = ld(e.srf(esp + 0x34u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = ext_mul<PC>(s6, s2);
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x64u, st32(s5));
    s5 = ld(e.srf(esp + 0x2cu));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x40u)));
    e.sw64f(esp + 0xe8u, s5);
    s6 = ld(e.srf(esp + 0x38u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x20u));
    s6 = ext_mul<PC>(s6, s2);
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x68u, st32(s5));
    s5 = ld(e.srf(esp + 0x4cu));
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    e.sw64f(esp + 0xd0u, s4);
    s5 = ld(e.srf(esp + 0x48u));
    s6 = s5;
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x50u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.wf(ecx + 0x6cu, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x4cu)));
    e.sw64f(esp + 0xc0u, s5);
    s6 = ld(e.srf(esp + 0x34u));
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x70u, st32(s5));
    s5 = ld(e.srf(esp + 0x2cu));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x4cu)));
    e.sw64f(esp + 0xe0u, s5);
    s6 = ld(e.srf(esp + 0x38u));
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x20u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x74u, st32(s5));
    s5 = ld(e.srf(esp + 0x58u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x24u)));
    e.sw64f(esp + 0xb0u, s5);
    s6 = ld(e.srf(esp + 0x54u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x30u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x5cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x78u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x58u)));
    e.sw64f(esp + 0xa8u, s5);
    s6 = ld(e.srf(esp + 0x34u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x54u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x5cu)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x7cu, st32(s5));
    s5 = ld(e.srf(esp + 0x2cu));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x58u)));
    e.sw64f(esp + 0xc8u, s5);
    s6 = ld(e.srf(esp + 0x38u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x54u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x20u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x5cu)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x80u, st32(s5));
    s5 = ld(e.rf(ecx + 0x48u));
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(ecx + 0x44u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(ecx + 0x4cu));
    e.swf(esp + 0x8u, st32(s5));
    s5 = ld(e.rf(ecx + 0x6cu));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x10u)));
    s6 = ld(e.rf(ecx + 0x60u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x14u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ecx + 0x78u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x6cu, st32(s5));
    s5 = ld(e.rf(ecx + 0x64u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x14u)));
    s6 = ld(e.rf(ecx + 0x70u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ecx + 0x7cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x70u, st32(s5));
    s5 = ld(e.rf(ecx + 0x68u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x14u)));
    s6 = ld(e.rf(ecx + 0x74u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ecx + 0x80u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x74u, st32(s5));
    s5 = ld(e.srf(esp + 0x6cu));
    s5 = ext_mul<PC>(s5, s0);
    e.swf(esp + 0x84u, st32(s5));
    s5 = ld(e.srf(esp + 0x70u));
    s5 = ext_mul<PC>(s5, s0);
    e.swf(esp + 0x88u, st32(s5));
    s5 = ld(e.srf(esp + 0x74u));
    s5 = ext_mul<PC>(s5, s0);
    e.swf(esp + 0x8cu, st32(s5));
    s5 = ld(e.srf(esp + 0x84u));
    s5 = ext_add<PC>(s5, ld(e.rf(ecx + 0xcu)));
    e.swf(esp + 0x9cu, st32(s5));
    eax = e.sr32(esp + 0x9cu);
    s5 = ld(e.rf(ecx + 0x10u));
    s5 = ext_add<PC>(s5, ld(e.srf(esp + 0x88u)));
    e.swf(esp + 0xa0u, st32(s5));
    s5 = ld(e.rf(ecx + 0x14u));
    e.w32(ecx + 0xcu, eax);
    s5 = ext_add<PC>(s5, ld(e.srf(esp + 0x8cu)));
    eax = e.sr32(esp + 0xa0u);
    e.w32(ecx + 0x10u, eax);
    e.swf(esp + 0xa4u, st32(s5));
    eax = e.sr32(esp + 0xa4u);
    s5 = ld(e.rf(ecx + 0xbcu));
    e.w32(ecx + 0x14u, eax);
    s5 = ext_mul<PC>(s5, s0);
    s6 = 1.0;
    s7 = s6;
    s5 = ext_sub<PC>(s7, s5);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x8u, st32(s6));
    s6 = 0.0;
    s7 = ld(e.srf(esp + 0x8u));
    { Extended A = s7, B = s6; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c419d8;
    x1 = X{{e.sr32(esp + 0x8u), 0u, 0u, 0u}};
    e.sw32(esp + 0xcu, x1.u[0]);
    goto L_c419de;
L_c419d8:;
    e.sw32(esp + 0xcu, x0.u[0]);
L_c419de:;
    s6 = ld(e.srf(esp + 0xcu));
    s6 = ext_mul<PC>(s6, ld(e.rf(ecx + 0xcu)));
    e.wf(ecx + 0xcu, st32(s6));
    s6 = ld(e.srf(esp + 0xcu));
    s6 = ext_mul<PC>(s6, ld(e.rf(ecx + 0x10u)));
    e.wf(ecx + 0x10u, st32(s6));
    s6 = ld(e.rf(ecx + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0xcu)));
    e.wf(ecx + 0x14u, st32(s6));
    { u8 A = e.r8(ecx + 0xb4u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c41aa8;
    s6 = 0.0;
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s6);
    s7 = s1;
    s7 = ext_add<PC>(s7, e.sr64f(esp + 0xb8u));
    s7 = ext_add<PC>(s7, s2);
    e.wf(ecx + 0x60u, st32(s7));
    s7 = s1;
    s7 = ext_add<PC>(s7, e.sr64f(esp + 0xd8u));
    s7 = ext_add<PC>(s7, s2);
    e.wf(ecx + 0x64u, st32(s7));
    { Extended T = s6; s6 = s1; s1 = T; }
    s6 = ext_add<PC>(s6, e.sr64f(esp + 0xe8u));
    s2 = ext_add<PC>(s2, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    e.wf(ecx + 0x68u, st32(s5));
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s1);
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s1);
    s5 = s3;
    s5 = ext_add<PC>(s5, e.sr64f(esp + 0xd0u));
    s5 = ext_add<PC>(s5, s4);
    e.wf(ecx + 0x6cu, st32(s5));
    s5 = s3;
    s5 = ext_add<PC>(s5, e.sr64f(esp + 0xc0u));
    s5 = ext_add<PC>(s5, s4);
    e.wf(ecx + 0x70u, st32(s5));
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_add<PC>(s4, e.sr64f(esp + 0xe0u));
    s3 = ext_add<PC>(s3, s4);
    e.wf(ecx + 0x74u, st32(s3));
    s3 = ld(e.srf(esp + 0x54u));
    s3 = ext_mul<PC>(s3, s1);
    s4 = ld(e.srf(esp + 0x5cu));
    s1 = ext_mul<PC>(s1, s4);
    s4 = e.sr64f(esp + 0xb0u);
    s4 = ext_add<PC>(s4, s3);
    s4 = ext_add<PC>(s4, s1);
    e.wf(ecx + 0x78u, st32(s4));
    s4 = e.sr64f(esp + 0xa8u);
    s4 = ext_add<PC>(s4, s3);
    s4 = ext_add<PC>(s4, s1);
    e.wf(ecx + 0x7cu, st32(s4));
    s3 = ext_add<PC>(s3, e.sr64f(esp + 0xc8u));
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.wf(ecx + 0x80u, st32(s2));
    goto L_c41ab0;
L_c41aa8:;
    s1 = s5;
    s2 = s4;
L_c41ab0:;
    edx = e.r32(edx + 0x84u);
    { u32 A = edx, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c41579; }
    s0 = s1;
L_c41ac2:;
    edi = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc4c320 DYN_SAPBroadPhaseManager2_Process_00C4C320: 33 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c4c320(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x240u), B = (u32)(0x32u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4c332;
    esi = e.sr32(esp); esp += 4;
    { e.ret_esp(esp + 4u); return e.call(0xc40140u, ecx, nullptr, 0, RET_EAX, edx); }   // jmp DYN_SAPBroadPhaseManager2_BatchPending_00C40140
L_c4c332:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { e.retslot(esp - 4, 0xc4c339u); CallRet r = e.callx(0xc4c2a0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4c339u, 0); eax = r.eax; edx = r.edx; }   // DYN_SAPBroadPhaseManager2_InsertPending_00C4C2A0
    edi = e.r32(esi + 0x130u);
    ebx = esi + 0x134u;
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4c372;
L_c4c350:;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc4c359u); CallRet r = e.call(0xc4be10u, ecx, A, 3, RET_EAX, edx); e.popchk(0xc4c359u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // DYN_SAPBroadPhaseManager2_MoveAxisEndpoints_00C4BE10
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc4c362u); CallRet r = e.call(0xc4be10u, ecx, A, 3, RET_EAX, edx); e.popchk(0xc4c362u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // DYN_SAPBroadPhaseManager2_MoveAxisEndpoints_00C4BE10
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc4c36bu); CallRet r = e.call(0xc4be10u, ecx, A, 3, RET_EAX, edx); e.popchk(0xc4c36bu, 3); eax = r.eax; edx = r.edx; esp += 12; }   // DYN_SAPBroadPhaseManager2_MoveAxisEndpoints_00C4BE10
    edi = e.r32(edi + 0x4cu);
    { u32 A = edi, B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c4c350; }
L_c4c372:;
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc4bd60 DYN_SAPBroadPhaseManager2_ApplyPairDecision_00C4BD60: 68 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c4bd60(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0xcu);
    { u8 A = e.r8(ebp + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = eax;
    edi = edx;
    if (zf) goto L_c4bd7b;
    { u8 A = e.r8(ebx + 0x1cu), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4be00;
L_c4bd7b:;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = 0x1u;
    edx = (u32)(edx & 0x3u);
    eax = e.r32(ebp + edx * 4 + 0x20u);
    s0 = ld(e.rf(eax));
    ecx = edx;
    { u32 A = esi; esi = A << (ecx & 31); }
    ecx = e.r32(ebx + edx * 4 + 0x2cu);
    s1 = ld(e.rf(ecx));
    { double T = s1; s1 = s0; s0 = T; }
    esi = (u32)(esi & 0x3u);
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bdff;
    eax = e.r32(ebx + edx * 4 + 0x20u);
    s0 = ld(e.rf(eax));
    ecx = e.r32(ebp + edx * 4 + 0x2cu);
    s1 = ld(e.rf(ecx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bdff;
    edx = e.r32(ebp + esi * 4 + 0x20u);
    s0 = ld(e.rf(edx));
    eax = e.r32(ebx + esi * 4 + 0x2cu);
    s1 = ld(e.rf(eax));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bdff;
    ecx = e.r32(ebx + esi * 4 + 0x20u);
    s0 = ld(e.rf(ecx));
    edx = e.r32(ebp + esi * 4 + 0x2cu);
    s1 = ld(e.rf(edx));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4bdff;
    { u8 A = e.sr8(esp + 0x18u), B = (u8)(0x0u); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4bdf8;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    eax = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4bdf1u); CallRet r = e.callx(0xc4bcd0u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4bdf1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPBroadPhaseManager2_ErasePair_00C4BCD0
    esi = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_c4bdf8:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc4bdffu); CallRet r = e.callx(0xc3ffe0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4bdffu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0
L_c4bdff:;
    esi = e.sr32(esp); esp += 4;
L_c4be00:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xc37d30 DYN_Body_RemoveManifoldReference_00C37D30: 65 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c37d30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x78u);
    ecx = e.r32(esi + 0x74u);
    ecx = ecx + eax * 4;
    eax = e.r32(esi + 0x74u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c37d4b;
L_c37d40:;
    { u32 A = e.r32(eax), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c37d4b;
    eax = (u32)(eax + 0x4u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c37d40; }
L_c37d4b:;
    edx = e.r32(esi + 0x78u);
    ecx = e.r32(esi + 0x74u);
    edx = e.r32(ecx + edx * 4 - 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(eax, edx);
    edi = e.r32(esi + 0x78u);
    edi = (u32)(edi - 0x1u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x78u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c37dd7;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x7cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c37db2;
    eax = edi * 4;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x7cu, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc37d79u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc37d79u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x78u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c37d9e;
    ecx = ebx;
L_c37d87:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c37d93;
    edx = e.r32(esi + 0x74u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c37d93:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x78u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c37d87; }
L_c37d9e:;
    eax = e.r32(esi + 0x74u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c37dae;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc37dabu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc37dabu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c37dae:;
    e.w32(esi + 0x74u, ebx);
    ebx = e.sr32(esp); esp += 4;
L_c37db2:;
    eax = e.r32(esi + 0x78u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c37dd7;
L_c37dc0:;
    ecx = e.r32(esi + 0x74u);
    ecx = ecx + eax * 4;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c37dd0;
    e.w32(ecx, 0x0u);
L_c37dd0:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c37dc0; }
L_c37dd7:;
    e.w32(esi + 0x78u, edi);
    edi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc4b550 Dyn_World_SleepContactGroups: 63 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c4b550(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x8u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x14u);
    ebp = 0u;
    { u32 A = e.r32(esi + 0x8u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0xcu, ebp);
    if ((cf||zf)) goto L_c4b5ff;
    edx = e.r32(esi + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = ebp + 0x10u;
L_c4b570:;
    edi = e.r32(edx + ebp + 0x4u);
    ecx = edx + ebp;
    eax = 0u;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    e.sw32(esp + 0x10u, ecx);
    if ((zf||sf!=of)) goto L_c4b5b4;
    ecx = e.r32(ecx);
L_c4b583:;
    esi = e.r32(ecx);
    ebx = e.r32(esi + 0xccu);
    { u8 A = e.r8(ebx + 0x50u), B = (u8)(0x3u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b5a7;
    esi = e.r32(esi + 0xd0u);
    { u8 A = e.r8(esi + 0x50u), B = (u8)(0x3u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b5a7;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c4b583; }
L_c4b5a7:;
    esi = e.sr32(esp + 0x1cu);
    ecx = e.sr32(esp + 0x10u);
    ebx = 0x10u;
L_c4b5b4:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) goto L_c4b5e6;
    eax = 0u;
    { u32 A = edi, B = (u32)(edi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_c4b5e6;
    edi = edi;
L_c4b5c0:;
    ecx = e.r32(ecx);
    ecx = e.r32(ecx + eax * 4);
    edx = e.r32(ecx + 0xccu);
    e.w32(edx + 0x50u, (u32)(e.r32(edx + 0x50u) | ebx));
    ecx = e.r32(ecx + 0xd0u);
    e.w32(ecx + 0x50u, (u32)(e.r32(ecx + 0x50u) | ebx));
    edx = e.r32(esi + 0x4u);
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(e.r32(edx + ebp + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ecx = edx + ebp;
    if ((sf!=of)) { e.tick(); goto L_c4b5c0; }
L_c4b5e6:;
    eax = e.sr32(esp + 0x14u);
    eax = (u32)(eax + 0x1u);
    ebp = (u32)(ebp + 0xcu);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x14u, eax);
    if (cf) { e.tick(); goto L_c4b570; }
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_c4b5ff:;
    { e.retslot(esp - 4, 0xc4b604u); CallRet r = e.callx(0xc3f410u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4b604u, 0); eax = r.eax; edx = r.edx; }   // Dyn_ContactGroups_Clear
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x8u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc4b9b0 Dyn_Manifold_RefreshAndPruneContacts: 214 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c4b9b0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x58u);
    { u32 A = e.r32(edx + 0xc8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x8u, 0x0u);
    if ((zf||sf!=of)) goto L_c4bc49;
    x1 = X{{e.r32(0xd7a320u), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xd7a2d8u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    eax = edx + 0x34u;
    ecx = edx + 0x14u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    ebx = edx + 0x8u;
    e.sw32(esp + 0x14u, eax);
    e.sw32(esp + 0x10u, ecx);
    ebp = edx + 0x20u;
L_c4b9ee:;
    s1 = ld(e.rf(ebp + 0x4u));
    eax = e.r32(edx + 0xd0u);
    e.swf(esp + 0x1cu, st32(s1));
    eax = (u32)(eax + 0x8u);
    s1 = ld(e.rf(ebp));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(ebp + 0x8u));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(eax + 0xcu));
    s2 = ld(e.srf(esp + 0x1cu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x20u));
    s4 = s3;
    s4 = xmul<PC>(s4, ld(e.rf(eax)));
    s1 = xadd<PC>(s1, s4);
    s4 = ld(e.rf(eax + 0x18u));
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    s4 = xadd<PC>(s4, ld(e.rf(eax + 0x24u)));
    e.swf(esp + 0x38u, st32(s4));
    s4 = ld(e.rf(eax + 0x4u));
    s4 = xmul<PC>(s4, s3);
    s5 = ld(e.rf(eax + 0x10u));
    s5 = xmul<PC>(s5, s2);
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.rf(eax + 0x1cu));
    s5 = xmul<PC>(s5, s1);
    s4 = xadd<PC>(s4, s5);
    s4 = xadd<PC>(s4, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x3cu, st32(s4));
    s3 = xmul<PC>(s3, ld(e.rf(eax + 0x8u)));
    s4 = ld(e.rf(eax + 0x14u));
    s2 = xmul<PC>(s2, s4);
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x20u));
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x2cu)));
    eax = e.r32(edx + 0xccu);
    eax = (u32)(eax + 0x8u);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(ecx + 0x4u));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(ecx));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(ecx + 0x8u));
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.rf(eax + 0xcu));
    s2 = ld(e.srf(esp + 0x24u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x20u));
    s4 = s3;
    s4 = xmul<PC>(s4, ld(e.rf(eax)));
    s1 = xadd<PC>(s1, s4);
    s4 = ld(e.rf(eax + 0x18u));
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    s4 = xadd<PC>(s4, ld(e.rf(eax + 0x24u)));
    e.swf(esp + 0x2cu, st32(s4));
    s4 = ld(e.rf(eax + 0x4u));
    s4 = xmul<PC>(s4, s3);
    s5 = ld(e.rf(eax + 0x10u));
    s5 = xmul<PC>(s5, s2);
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.rf(eax + 0x1cu));
    s5 = xmul<PC>(s5, s1);
    s4 = xadd<PC>(s4, s5);
    s4 = xadd<PC>(s4, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x30u, st32(s4));
    s3 = xmul<PC>(s3, ld(e.rf(eax + 0x8u)));
    s4 = ld(e.rf(eax + 0x14u));
    s2 = xmul<PC>(s2, s4);
    s2 = xadd<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x20u));
    s1 = xmul<PC>(s1, s3);
    s1 = xadd<PC>(s1, s2);
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x2cu)));
    eax = e.sr32(esp + 0x14u);
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x3cu)));
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.rf(ebx + 0x4u));
    s2 = ld(e.srf(esp + 0x48u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.rf(ebx));
    s4 = ld(e.srf(esp + 0x44u));
    s5 = s4;
    s3 = xmul<PC>(s3, s5);
    { double T = s4; s4 = s1; s1 = T; }
    s3 = xadd<PC>(s3, s4);
    s4 = ld(e.rf(ebx + 0x8u));
    s5 = ld(e.srf(esp + 0x4cu));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s3; s3 = T; }
    s4 = xadd<PC>(s4, s5);
    e.swf(esp + 0x1cu, st32(s4));
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    s4 = ld(e.srf(esp + 0x1cu));
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.wf(eax, st32(s4));
    e.sw32(esp + 0x28u, x0.u[0]);
    if ((cf||zf)) goto L_c4bb70;
    e.w32(edx + 0xc8u, (u32)(e.r32(edx + 0xc8u) + 0xffffffffu));
    s2 = s3;
    eax = e.r32(edx + 0xc8u);
    s1 = s2;
    ecx = eax + eax * 2;
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    esi = ecx + edx + 0x8u;
    goto L_c4bbf7;
L_c4bb70:;
    s4 = ld(e.srf(esp + 0x28u));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.rf(ebx));
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x50u, st32(s5));
    s5 = ld(e.rf(ebx + 0x4u));
    s5 = xmul<PC>(s5, s4);
    e.swf(esp + 0x54u, st32(s5));
    s4 = xmul<PC>(s4, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x58u, st32(s4));
    s4 = ld(e.srf(esp + 0x50u));
    s1 = xsub<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x5cu, st32(s3));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x60u, st32(s2));
    s1 = xsub<PC>(s1, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.srf(esp + 0x60u));
    s2 = ld(e.srf(esp + 0x5cu));
    s3 = ld(e.srf(esp + 0x64u));
    s4 = s2;
    s2 = xmul<PC>(s2, s4);
    s4 = s1;
    s1 = xmul<PC>(s1, s4);
    { double T = s3; s3 = s2; s2 = T; }
    s1 = xadd<PC>(s1, s3);
    s2 = xmul<PC>(s2, s2);
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.srf(esp + 0x24u));
    { double T = s1; s1 = s0; s0 = T; }
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c4bc1a;
    e.w32(edx + 0xc8u, (u32)(e.r32(edx + 0xc8u) + 0xffffffffu));
    eax = e.r32(edx + 0xc8u);
    eax = eax + eax * 2;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    esi = eax + edx + 0x8u;
L_c4bbf7:;
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) - 0x1u));
    eax = 0x30u;
    e.sw32(esp + 0x10u, (u32)(e.sr32(esp + 0x10u) - eax));
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) - eax));
    edi = ebx;
    ecx = 0xcu;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    ecx = e.sr32(esp + 0x10u);
    ebp = (u32)(ebp - eax);
    ebx = (u32)(ebx - eax);
L_c4bc1a:;
    eax = e.sr32(esp + 0x18u);
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + 0x30u));
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x30u);
    ebp = (u32)(ebp + 0x30u);
    ebx = (u32)(ebx + 0x30u);
    { u32 A = eax, B = (u32)(e.r32(edx + 0xc8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x10u, ecx);
    if ((sf!=of)) { e.tick(); goto L_c4b9ee; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_c4bc49:;
    esp = (u32)(esp + 0x58u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc4b610 Dyn_World_CreateContactGroups: 271 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c4b610(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc821bu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x24u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.sr32(esp + 0x38u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ebx;
    { e.retslot(esp - 4, 0xc4b637u); CallRet r = e.callx(0xc3f410u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4b637u, 0); eax = r.eax; edx = r.edx; }   // Dyn_ContactGroups_Clear
    ecx = ebx;
    { e.retslot(esp - 4, 0xc4b63eu); CallRet r = e.call(0xc36ac0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xc4b63eu, 0); eax = r.eax; edx = r.edx; }   // Dyn_World_ResetGroupMarks
    eax = e.r32(ebx);
    eax = e.r32(eax + 0x444u);
    ebp = e.r32(eax + 0xb0u);
    esi = e.r32(ebp + 0x1d0u);
    edi = 0u;
    e.sw32(esp + 0x28u, edi);
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x30u, edi);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x3cu, edi);
    if ((cf||zf)) goto L_c4b6a0;
    ecx = esi * 4;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x34u, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b679u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4b679u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    { u32 A = esi, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x28u, eax);
    if ((cf||zf)) goto L_c4b6a0;
    ecx = esi;
L_c4b686:;
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b68c;
    e.w32(eax, edi);
L_c4b68c:;
    eax = (u32)(eax + 0x4u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c4b686; }
    goto L_c4b6a0;
L_c4b6a0:;
    edx = e.r32(ebp + 0xecu);
    ebp = (u32)(ebp + 0xf0u);
    edi = (u32)(edi | 0xffffffffu);
    { u32 A = edx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x2cu, esi);
    e.sw32(esp + 0x10u, edx);
    e.sw32(esp + 0x20u, ebp);
    if (zf) goto L_c4b985;
    goto L_c4b6c9;
L_c4b6c5:;
    edx = e.sr32(esp + 0x10u);
L_c4b6c9:;
    { u32 A = e.r32(edx + 0xc8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b971;
    { u16 A = e.r16(edx + 0xd4u), B = (u16)(0xffffu); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4b971;
    eax = e.r32(edx + 0xccu);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(0x3u);
    { u8 A = e.r8(eax + 0x50u), B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b700;
    eax = e.r32(edx + 0xd0u);
    { u8 A = e.r8(eax + 0x50u), B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4b971;
L_c4b700:;
    e.w32(ebx + 0x10u, (u32)(e.r32(ebx + 0x10u) + 0x1u));
    esi = e.r32(ebx + 0x10u);
    eax = e.r32(ebx + 0x8u);
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x1cu, esi);
    if ((cf||zf)) goto L_c4b7f9;
    { u32 A = esi, B = (u32)(e.r32(ebx + 0xcu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4b7c2;
    edx = esi + esi * 2;
    edx = (u32)(edx + edx);
    edx = (u32)(edx + edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(ebx + 0xcu, esi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b72fu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4b72fu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebp = e.sr32(esp + 0x48u);
    ebx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(ebp + 0x8u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x14u, ebx);
    if ((cf||zf)) goto L_c4b7a3;
L_c4b745:;
    eax = e.sr32(esp + 0x18u);
    ebp = ebx + ebx * 2;
    ebp = (u32)(ebp + ebp);
    ebp = (u32)(ebp + ebp);
    esi = eax + ebp;
    e.sw32(esp + 0x24u, esi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x3cu, 0x1u);
    if (zf) goto L_c4b772;
    ecx = e.sr32(esp + 0x44u);
    ebx = e.r32(ecx + 0x4u);
    ebx = (u32)(ebx + ebp);
    { e.retslot(esp - 4, 0xc4b76eu); CallRet r = e.callx(0x40f810u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4b76eu, 0); eax = r.eax; edx = r.edx; }   // Dyn_ContactPointerVector_CopyConstruct_0040F810
    ebx = e.sr32(esp + 0x14u);
L_c4b772:;
    esi = e.sr32(esp + 0x44u);
    e.sw8(esp + 0x3cu, 0x0u);
    eax = e.r32(esi + 0x4u);
    eax = (u32)(eax + ebp);
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b78f;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b78cu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4b78cu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c4b78f:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.r32(esi + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x14u, ebx);
    if (cf) { e.tick(); goto L_c4b745; }
    esi = e.sr32(esp + 0x1cu);
    ebp = e.sr32(esp + 0x44u);
L_c4b7a3:;
    eax = e.r32(ebp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b7b3;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b7b0u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4b7b0u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c4b7b3:;
    edx = e.sr32(esp + 0x18u);
    ebx = e.sr32(esp + 0x44u);
    e.w32(ebp + 0x4u, edx);
    edx = e.sr32(esp + 0x10u);
L_c4b7c2:;
    eax = e.r32(ebx + 0x8u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c4b833;
    ecx = eax + eax * 2;
    ecx = (u32)(ecx + ecx);
    ebp = esi;
    ecx = (u32)(ecx + ecx);
    ebp = (u32)(ebp - eax);
L_c4b7d4:;
    eax = e.r32(ebx + 0x4u);
    { u32 A = eax, B = (u32)(ecx); u32 R = (u32)(A + B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c4b7ef;
    e.w32(eax, 0x0u);
    e.w32(eax + 0x4u, 0x0u);
    e.w32(eax + 0x8u, 0x0u);
L_c4b7ef:;
    ecx = (u32)(ecx + 0xcu);
    { u32 A = ebp, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ebp = R; (void)R; }
    if (!zf) { e.tick(); goto L_c4b7d4; }
    goto L_c4b833;
L_c4b7f9:;
    { u32 A = esi, B = (u32)(eax); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    ebp = esi;
    if (!cf) goto L_c4b833;
    ebx = esi + esi * 2;
    ebx = (u32)(ebx + ebx);
    ebx = (u32)(ebx + ebx);
L_c4b806:;
    eax = e.sr32(esp + 0x44u);
    eax = e.r32(eax + 0x4u);
    eax = (u32)(eax + ebx);
    eax = e.r32(eax);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b822;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b81bu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4b81bu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x14u);
    esp = (u32)(esp + 0x4u);
L_c4b822:;
    ecx = e.sr32(esp + 0x44u);
    ebp = (u32)(ebp + 0x1u);
    ebx = (u32)(ebx + 0xcu);
    { u32 A = ebp, B = (u32)(e.r32(ecx + 0x8u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4b806; }
    ebx = ecx;
L_c4b833:;
    eax = e.sr32(esp + 0x28u);
    e.w32(ebx + 0x8u, esi);
    { u32 A = edi, B = (u32)(0x1u); u32 R = (u32)(A + B); sf = ((R >> 31) & 1) != 0; edi = R; (void)R; }
    e.w32(eax + edi * 4, edx);
    e.w16(edx + 0xd4u, 0x0u);
    if (sf) goto L_c4b971;
L_c4b850:;
    ecx = e.sr32(esp + 0x28u);
    ebx = e.r32(ecx + edi * 4);
    ecx = e.sr32(esp + 0x44u);
    eax = e.r32(ecx + 0x10u);
    edx = eax + eax * 2;
    eax = e.r32(ecx + 0x4u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esi = eax + edx * 4 - 0xcu;
    edi = (u32)(edi - 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b871u); CallRet r = e.callx(0xc36b60u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4b871u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // Dyn_ContactGroup_AppendManifold
    edx = e.r32(ebx + 0xccu);
    eax = (eax & 0xFFFFFF00u) | (u8)(e.r8(edx + 0x50u));
    ecx = e.r32(ebx + 0xd0u);
    eax = (eax & 0xFFFFFF00u) | (u8)(~(u8)eax);
    ebp = 0u;
    { u8 A = (u8)eax, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x18u, ecx);
    if (zf) goto L_c4b8f1;
    { u16 A = e.r16(edx + 0x64u), B = (u16)(0xffffu); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4b8f1;
    ebx = 0u;
    { u32 A = e.r32(edx + 0x78u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w16(edx + 0x64u, (u16)ebp);
    if ((cf||zf)) goto L_c4b8f1;
L_c4b8a0:;
    eax = e.r32(edx + 0x74u);
    eax = e.r32(eax + ebx * 4);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b8e9;
    { u32 A = e.r32(eax + 0xc8u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b8e9;
    { u16 A = e.r16(eax + 0xd4u), B = (u16)(0xffffu); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4b8e9;
    ecx = e.sr32(esp + 0x28u);
    e.w32(ecx + edi * 4 + 0x4u, eax);
    ecx = e.r32(eax + 0xccu);
    edi = (u32)(edi + 0x1u);
    e.w16(eax + 0xd4u, (u16)ebp);
    esi = 0xffffffedu;
    e.w32(ecx + 0x50u, (u32)(e.r32(ecx + 0x50u) & esi));
    eax = e.r32(eax + 0xd0u);
    e.w32(eax + 0x50u, (u32)(e.r32(eax + 0x50u) & esi));
    ecx = e.sr32(esp + 0x18u);
L_c4b8e9:;
    ebx = (u32)(ebx + 0x1u);
    { u32 A = ebx, B = (u32)(e.r32(edx + 0x78u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4b8a0; }
L_c4b8f1:;
    edx = (edx & 0xFFFFFF00u) | (u8)(e.r8(ecx + 0x50u));
    edx = (edx & 0xFFFFFF00u) | (u8)(~(u8)edx);
    { u8 A = (u8)edx, B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b961;
    { u16 A = e.r16(ecx + 0x64u), B = (u16)(0xffffu); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4b961;
    esi = 0u;
    { u32 A = e.r32(ecx + 0x78u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w16(ecx + 0x64u, (u16)ebp);
    if ((cf||zf)) goto L_c4b961;
    edi = edi;
L_c4b910:;
    eax = e.r32(ecx + 0x74u);
    eax = e.r32(eax + esi * 4);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b959;
    { u32 A = e.r32(eax + 0xc8u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4b959;
    { u16 A = e.r16(eax + 0xd4u), B = (u16)(0xffffu); u16 R = (u16)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4b959;
    ecx = e.sr32(esp + 0x28u);
    e.w32(ecx + edi * 4 + 0x4u, eax);
    ecx = e.r32(eax + 0xccu);
    edi = (u32)(edi + 0x1u);
    e.w16(eax + 0xd4u, (u16)ebp);
    edx = 0xffffffedu;
    e.w32(ecx + 0x50u, (u32)(e.r32(ecx + 0x50u) & edx));
    eax = e.r32(eax + 0xd0u);
    e.w32(eax + 0x50u, (u32)(e.r32(eax + 0x50u) & edx));
    ecx = e.sr32(esp + 0x18u);
L_c4b959:;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(e.r32(ecx + 0x78u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4b910; }
L_c4b961:;
    { u32 A = edi, B = (u32)(ebp); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) { e.tick(); goto L_c4b850; }
    ebx = e.sr32(esp + 0x44u);
    edx = e.sr32(esp + 0x10u);
L_c4b971:;
    edx = e.r32(edx + 0xdcu);
    { u32 A = edx, B = (u32)(e.sr32(esp + 0x20u)); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, edx);
    if (!zf) { e.tick(); goto L_c4b6c5; }
L_c4b985:;
    eax = e.sr32(esp + 0x28u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    if (zf) goto L_c4b99a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b997u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4b997u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c4b99a:;
    ecx = e.sr32(esp + 0x24u);
    ;
    esp = (u32)(esp + 0x30u);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc549d0 Dyn_Scene_UpdateManifolds: 52 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c549d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0xcu);
    edx = e.r32(ebp + 0xecu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ebp + 0xf0u;
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_c54a15;
    goto L_c549f0;
L_c549f0:;
    eax = e.r32(edx + 0xd0u);
    ecx = e.r32(edx + 0xccu);
    eax = e.r32(eax + 0x50u);
    eax = (u32)(eax & e.r32(ecx + 0x50u));
    { u8 A = (u8)eax, B = (u8)(0x10u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c54a0b;
    { e.retslot(esp - 4, 0xc54a0bu); CallRet r = e.call(0xc4b9b0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xc54a0bu, 0); edx = r.edx; eax = r.eax; }   // Dyn_Manifold_RefreshAndPruneContacts
L_c54a0b:;
    edx = e.r32(edx + 0xdcu);
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c549f0; }
L_c54a15:;
    edi = e.r32(ebp + 0xecu);
    { u32 A = edi, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = edi;
    if (zf) goto L_c54a8d;
L_c54a21:;
    { u32 A = e.r32(edi + 0xc8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebx = e.r32(ebx + 0xdcu);
    if (!zf) goto L_c54a81;
    esi = e.r32(edi + 0xccu);
    edx = edi;
    { e.retslot(esp - 4, 0xc54a3du); CallRet r = e.callx(0xc37d30u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc54a3du, 0); eax = r.eax; edx = r.edx; }   // DYN_Body_RemoveManifoldReference_00C37D30
    esi = e.r32(edi + 0xd0u);
    edx = edi;
    { e.retslot(esp - 4, 0xc54a4au); CallRet r = e.callx(0xc37d30u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc54a4au, 0); eax = r.eax; edx = r.edx; }   // DYN_Body_RemoveManifoldReference_00C37D30
    ecx = e.r32(edi + 0xdcu);
    edx = e.r32(edi + 0xd8u);
    e.w32(ecx + 0xd8u, edx);
    ecx = e.r32(edi + 0xdcu);
    eax = e.r32(edi + 0xd8u);
    e.w32(eax + 0xdcu, ecx);
    edx = e.r32(ebp + 0xcu);
    e.w32(edi + 0xdcu, edx);
    e.w32(ebp + 0x1d0u, (u32)(e.r32(ebp + 0x1d0u) + 0xffffffffu));
    e.w32(ebp + 0xcu, edi);
L_c54a81:;
    eax = ebp + 0xf0u;
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    edi = ebx;
    if (!zf) { e.tick(); goto L_c54a21; }
L_c54a8d:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc44780 Dyn_ConvexRayIntersection_vslot0: 4160 lenh exe, ret 0x10
template <int PC, class E> CallRet l_c44780(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xffffffc0u);
    esp = (u32)(esp - 0x7b4u);
    eax = e.sr32(ebp + 0x10u);
    s0 = ld(e.rf(eax));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x48u, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x4cu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s1 = s0;
    edi = ecx;
    e.sw64f(esp + 0x268u, s1);
    ecx = e.sr32(ebp + 0xcu);
    s2 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x50u, st32(s2));
    s2 = ld(e.srf(esp + 0x50u));
    s3 = s2;
    e.sw64f(esp + 0x270u, s3);
    s4 = ld(e.rf(eax + 0x8u));
    eax = e.sr32(ebp + 0x14u);
    e.swf(esp + 0x50u, st32(s4));
    s4 = ld(e.srf(esp + 0x50u));
    s5 = s4;
    e.sw64f(esp + 0x278u, s5);
    s6 = ld(e.rf(eax));
    s0 = ext_sub<PC>(s6, s0);
    { Extended T = s5; s5 = s0; s0 = T; }
    e.swf(esp + 0x70u, st32(s5));
    s5 = ld(e.rf(eax + 0x4u));
    s2 = ext_sub<PC>(s5, s2);
    { Extended T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x74u, st32(s4));
    s4 = ld(e.rf(eax + 0x8u));
    eax = e.r32(ecx + 0x4u);
    s2 = ext_sub<PC>(s4, s2);
    eax = (u32)(eax + 0x8u);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x78u, st32(s3));
    s3 = ld(e.srf(esp + 0x70u));
    e.sw64f(esp + 0x178u, s3);
    s3 = ld(e.srf(esp + 0x74u));
    e.sw64f(esp + 0x180u, s3);
    s3 = ld(e.srf(esp + 0x78u));
    e.sw64f(esp + 0x188u, s3);
    s3 = ld(e.rf(ecx + 0x38u));
    e.swf(esp + 0x80u, st32(s3));
    s3 = ld(e.rf(ecx + 0x34u));
    e.swf(esp + 0x70u, st32(s3));
    s3 = ld(e.rf(ecx + 0x3cu));
    e.swf(esp + 0x50u, st32(s3));
    s3 = ld(e.srf(esp + 0x80u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0xcu)));
    s5 = ld(e.rf(eax));
    s6 = ld(e.srf(esp + 0x70u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x18u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x148u, st32(s5));
    s5 = ld(e.rf(eax + 0x4u));
    s5 = ext_mul<PC>(s5, s4);
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x10u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x1cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x14cu, st32(s5));
    s5 = ld(e.rf(eax + 0x14u));
    s3 = ext_mul<PC>(s3, s5);
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x8u)));
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x20u));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x50u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x150u, st32(s3));
    s3 = ld(e.rf(ecx + 0x44u));
    e.swf(esp + 0x70u, st32(s3));
    s3 = ld(e.rf(ecx + 0x40u));
    e.swf(esp + 0x80u, st32(s3));
    s3 = ld(e.rf(ecx + 0x48u));
    e.swf(esp + 0x50u, st32(s3));
    s3 = ld(e.srf(esp + 0x70u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0xcu)));
    s5 = ld(e.rf(eax));
    s6 = ld(e.srf(esp + 0x80u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x18u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x154u, st32(s5));
    s5 = ld(e.rf(eax + 0x4u));
    s5 = ext_mul<PC>(s5, s4);
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x10u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x1cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x158u, st32(s5));
    s5 = ld(e.rf(eax + 0x14u));
    s3 = ext_mul<PC>(s3, s5);
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x8u)));
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x20u));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x50u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x15cu, st32(s3));
    s3 = ld(e.rf(ecx + 0x50u));
    e.swf(esp + 0x70u, st32(s3));
    s3 = ld(e.rf(ecx + 0x4cu));
    e.swf(esp + 0x80u, st32(s3));
    s3 = ld(e.rf(ecx + 0x54u));
    e.swf(esp + 0x50u, st32(s3));
    s3 = ld(e.srf(esp + 0x70u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0xcu)));
    s5 = ld(e.rf(eax));
    s6 = ld(e.srf(esp + 0x80u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x18u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x160u, st32(s5));
    s5 = ld(e.rf(eax + 0x4u));
    s5 = ext_mul<PC>(s5, s4);
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x10u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x1cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x164u, st32(s5));
    s5 = ld(e.rf(eax + 0x14u));
    s3 = ext_mul<PC>(s3, s5);
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x8u)));
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x20u));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x50u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x168u, st32(s3));
    s3 = ld(e.rf(ecx + 0x5cu));
    e.swf(esp + 0x80u, st32(s3));
    s3 = ld(e.rf(ecx + 0x58u));
    e.swf(esp + 0x70u, st32(s3));
    s3 = ld(e.rf(ecx + 0x60u));
    e.swf(esp + 0x50u, st32(s3));
    s3 = ld(e.rf(eax));
    s4 = ld(e.srf(esp + 0x70u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0x80u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0xcu)));
    s3 = ext_add<PC>(s3, s6);
    s6 = ld(e.srf(esp + 0x50u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x18u)));
    s3 = ext_add<PC>(s3, s6);
    s6 = ld(e.rf(eax + 0x24u));
    s3 = ext_add<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.swf(esp + 0x16cu, st32(s5));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.rf(eax + 0x4u)));
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x10u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x1cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s5 = ext_add<PC>(s5, s6);
    s5 = ext_add<PC>(s5, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x170u, st32(s5));
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x8u)));
    s5 = ld(e.rf(eax + 0x14u));
    s3 = ext_mul<PC>(s3, s5);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.srf(esp + 0x50u));
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x20u)));
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x2cu)));
    e.w32(edi + 0x68u, 0x0u);
    e.swf(esp + 0x174u, st32(s3));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(edi + 0x70u, s2);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(edi + 0x78u, s2);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x80u, s2);
    s3 = 0.0;
    e.sw64f(esp + 0xd0u, s3);
    e.sw64f(esp + 0xd8u, s3);
    e.sw64f(esp + 0xe0u, s3);
    s4 = ld(e.srf(esp + 0x16cu));
    s5 = ld(e.srf(esp + 0x170u));
    s6 = ld(e.srf(esp + 0x174u));
    { Extended T = s6; s6 = s1; s1 = T; }
    s4 = ext_sub<PC>(s6, s4);
    s0 = ext_sub<PC>(s0, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_sub<PC>(s4, s1);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.w64f(edi + 0x88u, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x90u, s2);
    e.w64f(edi + 0x98u, s1);
    { u32 A = e.r32(edi + 0x68u), B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw64f(esp + 0x70u, s0);
    s0 = e.r64f(0xd7a250u);
    e.sw64f(esp + 0x80u, s0);
    if ((sf==of)) goto L_c47a0a;
L_c44a87:;
    s0 = e.r64f(edi + 0x90u);
    esi = edi + 0x88u;
    s1 = e.r64f(esi);
    s2 = e.r64f(esi + 0x10u);
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(0xd7a2e8u);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c47a0a;
    s0 = e.sr64f(esp + 0x80u);
    s0 = ext_add<PC>(s0, e.r64f(0xd7a2b8u));
    s1 = e.sr64f(esp + 0x70u);
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c47a0a;
    s0 = e.r64f(esi + 0x8u);
    s1 = e.r64f(esi);
    s2 = e.r64f(esi + 0x10u);
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_crt_sqrt<PC>(s0);
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    ecx = e.sr32(ebp + 0xcu);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xcu);
    edx = esp + 0x148u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0xc0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(esi));
    e.w64f(esi, s1);
    s1 = e.r64f(esi + 0x8u);
    s1 = ext_mul<PC>(s1, s0);
    e.w64f(esi + 0x8u, s1);
    s0 = ext_mul<PC>(s0, e.r64f(esi + 0x10u));
    e.w64f(esi + 0x10u, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc44b25u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xc44b25u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    s0 = e.r64f(edi + 0x70u);
    s1 = e.sr64f(esp + 0xb8u);
    s0 = ext_sub<PC>(s0, s1);
    s2 = e.r64f(edi + 0x78u);
    s3 = e.sr64f(esp + 0xc0u);
    s2 = ext_sub<PC>(s2, s3);
    s4 = e.r64f(edi + 0x80u);
    s5 = e.sr64f(esp + 0xc8u);
    s4 = ext_sub<PC>(s4, s5);
    s6 = e.r64f(esi + 0x8u);
    s2 = ext_mul<PC>(s2, s6);
    s6 = e.r64f(esi);
    s0 = ext_mul<PC>(s0, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s0 = ext_add<PC>(s0, s5);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x10u));
    s0 = ext_add<PC>(s0, s4);
    s4 = 0.0;
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c44c28;
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x180u));
    s6 = e.r64f(esi);
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x178u));
    s5 = ext_add<PC>(s5, s6);
    s6 = e.r64f(esi + 0x10u);
    s7 = e.sr64f(esp + 0x188u);
    s6 = ext_mul<PC>(s6, s7);
    { Extended T = s7; s7 = s5; s5 = T; }
    s6 = ext_add<PC>(s6, s7);
    e.sw64f(esp + 0x50u, s6);
    s7 = e.r64f(0xd7a2e0u);
    { Extended T = s7; s7 = s6; s6 = T; }
    { Extended A = s7, B = s6; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c47a4a;
    s6 = e.sr64f(esp + 0x70u);
    e.sw64f(esp + 0x80u, s6);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_div<PC>(s6, e.sr64f(esp + 0x50u));
    s4 = ext_sub<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.sw64f(esp + 0x70u, s5);
    s6 = 1.0;
    { Extended T = s6; s6 = s5; s5 = T; }
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s5 = s6;
    if (!(cf||zf)) goto L_c47a61;
    s6 = e.sr64f(esp + 0x178u);
    s6 = ext_mul<PC>(s6, s5);
    s7 = e.sr64f(esp + 0x180u);
    s7 = ext_mul<PC>(s7, s5);
    { Extended T = s7; s7 = s4; s4 = T; }
    s5 = ext_mul<PC>(s5, s7);
    s6 = ext_add<PC>(s6, e.sr64f(esp + 0x268u));
    s7 = e.sr64f(esp + 0x270u);
    s4 = ext_add<PC>(s4, s7);
    s7 = e.sr64f(esp + 0x278u);
    s5 = ext_add<PC>(s5, s7);
    e.w64f(edi + 0x70u, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.w64f(edi + 0x78u, s5);
    e.w64f(edi + 0x80u, s4);
    s4 = e.r64f(esi);
    e.sw64f(esp + 0xd0u, s4);
    s4 = e.r64f(esi + 0x8u);
    e.sw64f(esp + 0xd8u, s4);
    s4 = e.r64f(esi + 0x10u);
    e.sw64f(esp + 0xe0u, s4);
    goto L_c44c2a;
L_c44c28:;
L_c44c2a:;
    esi = e.r32(edi + 0x68u);
    ecx = 0u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    ebx = ecx + 0x1u;
    if ((zf||sf!=of)) goto L_c44c6d;
    edx = edi + 0x18u;
L_c44c39:;
    s4 = e.r64f(edx - 0x10u);
    s4 = ext_sub<PC>(s4, s1);
    s5 = e.r64f(edx - 0x8u);
    s5 = ext_sub<PC>(s5, s3);
    s6 = e.r64f(edx);
    s6 = ext_sub<PC>(s6, s2);
    s7 = s5;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s4;
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, s5);
    s4 = ext_add<PC>(s4, s5);
    s5 = e.r64f(0xd7a2a8u);
    { Extended A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c44cab;
    ecx = (u32)(ecx + ebx);
    edx = (u32)(edx + 0x18u);
    { u32 A = ecx, B = (u32)(e.r32(edi + 0x68u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c44c39; }
L_c44c6d:;
    s2 = s3;
    ecx = esi + esi * 2;
    eax = edi + ecx * 8 + 0x8u;
    esi = (u32)(esi + 0x1u);
    e.w32(edi + 0x68u, esi);
    e.w64f(eax, s1);
    s1 = e.sr64f(esp + 0xc0u);
    e.w64f(eax + 0x8u, s1);
    s1 = e.sr64f(esp + 0xc8u);
    e.w64f(eax + 0x10u, s1);
    s1 = e.sr64f(esp + 0xc8u);
    s2 = e.sr64f(esp + 0xc0u);
    s3 = e.sr64f(esp + 0xb8u);
    goto L_c44caf;
L_c44cab:;
    { Extended T = s3; s3 = s2; s2 = T; }
    { Extended T = s3; s3 = s1; s1 = T; }
L_c44caf:;
    eax = e.r32(edi + 0x68u);
    { u32 A = eax, B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_c47a78;
    switch (e.r32(eax * 4 + 0xc47a8cu)) { case 0xc44cc2u: goto L_c44cc2; case 0xc44cd9u: goto L_c44cd9; case 0xc44d0fu: goto L_c44d0f; case 0xc44ec2u: goto L_c44ec2; case 0xc4577du: goto L_c4577d; default: return e.trap(0xc44cbbu); }
L_c44cc2:;
    s0 = s3;
    s3 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s3, s0);
    s2 = ext_sub<PC>(e.r64f(edi + 0x78u), s2);
    s3 = e.r64f(edi + 0x80u);
    s1 = ext_sub<PC>(s3, s1);
    goto L_c44ea7;
L_c44cd9:;
    s0 = s3;
    s0 = s2;
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x8u));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x10u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x18u));
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    goto L_c47a00;
L_c44d0f:;
    s1 = s2;
    s1 = e.r64f(edi + 0x20u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x8u));
    s2 = e.r64f(edi + 0x28u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x10u));
    s3 = e.r64f(edi + 0x30u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x18u));
    s4 = e.r64f(edi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x18u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c44d95;
L_c44d50:;
    s0 = e.r64f(edi + 0x8u);
    e.w64f(edi + 0x8u, s0);
    s0 = e.r64f(edi + 0x10u);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x18u);
L_c44d61:;
    e.w64f(edi + 0x18u, s0);
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x8u));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x10u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x18u));
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, ebx);
    goto L_c47a00;
L_c44d95:;
    s1 = e.r64f(edi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x20u));
    s2 = e.r64f(edi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x28u));
    s3 = e.r64f(edi + 0x18u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x30u));
    s4 = e.r64f(edi + 0x20u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x28u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x30u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c44de6;
    s0 = e.r64f(edi + 0x20u);
    e.w64f(edi + 0x8u, s0);
    s0 = e.r64f(edi + 0x28u);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x30u);
    e.tick(); goto L_c44d61;
L_c44de6:;
    s0 = e.r64f(edi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x20u));
    s1 = e.r64f(edi + 0x10u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x28u));
    s2 = e.r64f(edi + 0x18u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x30u));
    s3 = e.r64f(edi + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(edi + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(edi + 0x18u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x740u, s5);
    s6 = e.r64f(edi + 0x20u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x8u));
    e.sw64f(esp + 0x190u, s6);
    s7 = e.r64f(edi + 0x28u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x10u));
    e.sw64f(esp + 0x198u, s7);
    s7 = e.r64f(edi + 0x30u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x1a0u, s7);
    s7 = e.sr64f(esp + 0x198u);
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.sr64f(esp + 0x1a0u);
    s7 = ext_mul<PC>(s7, s4);
    s5 = ext_sub<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.sw64f(esp + 0x418u, s6);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x1a0u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x740u));
    s5 = ext_sub<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x190u);
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x198u));
    s4 = ext_sub<PC>(s4, s5);
    s5 = s3;
    s5 = ext_mul<PC>(s5, s2);
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_sub<PC>(s5, s6);
    s6 = s0;
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x418u);
L_c44e95:;
    s7 = s6;
    s2 = ext_mul<PC>(s2, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_mul<PC>(s3, s4);
    s1 = ext_sub<PC>(s1, s3);
L_c44ea7:;
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x88u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    goto L_c47a00;
L_c44ec2:;
    s1 = s2;
    s1 = e.r64f(edi + 0x20u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x8u));
    s2 = e.r64f(edi + 0x28u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x10u));
    s3 = e.r64f(edi + 0x30u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x18u));
    s4 = e.r64f(edi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x18u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c44f3e;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x8u));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x10u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x18u));
    s4 = e.r64f(edi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x18u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (!cf) { e.tick(); goto L_c44d50; }
L_c44f3e:;
    s1 = e.r64f(edi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x20u));
    s2 = e.r64f(edi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x28u));
    s3 = e.r64f(edi + 0x18u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x30u));
    s4 = e.r64f(edi + 0x20u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x28u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x30u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c44fca;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x20u));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x28u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x30u));
    s4 = e.r64f(edi + 0x20u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x28u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x30u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c44fca;
    s0 = e.r64f(edi + 0x20u);
    e.w64f(edi + 0x8u, s0);
    s0 = e.r64f(edi + 0x28u);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x30u);
    e.tick(); goto L_c44d61;
L_c44fca:;
    s1 = e.r64f(edi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x18u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45056;
    s1 = e.r64f(edi + 0x20u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x28u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x30u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45056;
    s0 = e.r64f(edi + 0x38u);
    e.w64f(edi + 0x8u, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.tick(); goto L_c44d61;
L_c45056:;
    s1 = e.r64f(edi + 0x20u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x8u));
    s2 = e.r64f(edi + 0x28u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x10u));
    s3 = e.r64f(edi + 0x30u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x18u));
    s4 = e.r64f(edi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x18u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c45284;
    s1 = e.r64f(edi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x20u));
    s2 = e.r64f(edi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x28u));
    s3 = e.r64f(edi + 0x18u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x30u));
    s4 = e.r64f(edi + 0x20u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x28u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x30u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c45284;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x8u));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x10u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x18u));
    s4 = e.r64f(edi + 0x20u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x8u));
    s5 = e.r64f(edi + 0x28u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x10u));
    s6 = e.r64f(edi + 0x30u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x770u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x790u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x770u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(edi + 0x20u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x8u));
    s4 = e.r64f(edi + 0x28u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x10u));
    s5 = e.r64f(edi + 0x30u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x18u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x748u, s6);
    s6 = e.sr64f(esp + 0x790u);
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_sub<PC>(s2, s3);
    s3 = e.r64f(edi + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(edi + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(edi + 0x18u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x748u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c45284;
    s0 = e.r64f(edi + 0x8u);
    e.w64f(edi + 0x8u, s0);
    s0 = e.r64f(edi + 0x10u);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x18u);
    e.w64f(edi + 0x18u, s0);
    s0 = e.r64f(edi + 0x20u);
    e.w64f(edi + 0x20u, s0);
    s0 = e.r64f(edi + 0x28u);
    e.w64f(edi + 0x28u, s0);
    s0 = e.r64f(edi + 0x30u);
    e.w64f(edi + 0x30u, s0);
    e.w32(edi + 0x68u, 0x2u);
    s0 = e.r64f(edi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x20u));
    s1 = e.r64f(edi + 0x10u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x28u));
    s2 = e.r64f(edi + 0x18u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x30u));
    s3 = e.r64f(edi + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(edi + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(edi + 0x18u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x6e0u, s5);
    s6 = e.r64f(edi + 0x20u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x8u));
    e.sw64f(esp + 0x118u, s6);
    s7 = e.r64f(edi + 0x28u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x10u));
    e.sw64f(esp + 0x120u, s7);
    s7 = e.r64f(edi + 0x30u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x128u, s7);
    s7 = e.sr64f(esp + 0x120u);
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.sr64f(esp + 0x128u);
    s7 = ext_mul<PC>(s7, s4);
    s5 = ext_sub<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.sw64f(esp + 0x460u, s6);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x128u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x6e0u));
    s5 = ext_sub<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x118u);
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x120u));
    s4 = ext_sub<PC>(s4, s5);
    s5 = s3;
    s5 = ext_mul<PC>(s5, s2);
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_sub<PC>(s5, s6);
    s6 = s0;
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x460u);
    e.tick(); goto L_c44e95;
L_c45284:;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x8u));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x10u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x18u));
    s4 = e.r64f(edi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x18u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c454b0;
    s1 = e.r64f(edi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x18u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c454b0;
    s1 = e.r64f(edi + 0x20u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x8u));
    s2 = e.r64f(edi + 0x28u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x10u));
    s3 = e.r64f(edi + 0x30u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x18u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x8u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x10u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x620u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x620u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x8u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x10u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x4a0u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s3);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x4a0u);
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s1; s1 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s1 = ext_sub<PC>(s1, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s2 = ext_mul<PC>(s2, s5);
    s2 = ext_sub<PC>(s4, s2);
    s4 = e.r64f(edi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x18u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c454b0;
    s0 = e.r64f(edi + 0x8u);
    e.w64f(edi + 0x8u, s0);
    s0 = e.r64f(edi + 0x10u);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x18u);
    e.w64f(edi + 0x18u, s0);
    s0 = e.r64f(edi + 0x38u);
    e.w64f(edi + 0x20u, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(edi + 0x28u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(edi + 0x30u, s0);
    e.w32(edi + 0x68u, 0x2u);
    s0 = e.r64f(edi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x20u));
    s1 = e.r64f(edi + 0x10u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x28u));
    s2 = e.r64f(edi + 0x18u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x30u));
    s3 = e.r64f(edi + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(edi + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(edi + 0x18u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    s6 = e.r64f(edi + 0x20u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x8u));
    e.sw64f(esp + 0x298u, s6);
    s6 = e.r64f(edi + 0x28u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x10u));
    e.sw64f(esp + 0x2a0u, s6);
    s7 = e.r64f(edi + 0x30u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x2a8u, s7);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s5);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x6e8u, s6);
    s6 = e.sr64f(esp + 0x2a8u);
    s6 = ext_mul<PC>(s6, s3);
    s7 = e.sr64f(esp + 0x298u);
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s7; s7 = s6; s6 = T; }
    s5 = ext_sub<PC>(s7, s5);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x2a0u);
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_sub<PC>(s5, s3);
    s5 = s4;
    s5 = ext_mul<PC>(s5, s2);
    s6 = s3;
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_sub<PC>(s5, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, s0);
    s6 = e.sr64f(esp + 0x6e8u);
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_sub<PC>(s6, s2);
    s1 = ext_mul<PC>(s1, s5);
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_sub<PC>(s3, s0);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    goto L_c47a00;
L_c454b0:;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x20u));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x28u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x30u));
    s4 = e.r64f(edi + 0x20u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x28u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x30u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c456dc;
    s1 = e.r64f(edi + 0x20u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x28u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x30u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c456dc;
    s1 = e.r64f(edi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x20u));
    s2 = e.r64f(edi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x28u));
    s3 = e.r64f(edi + 0x18u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x30u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x20u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x28u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x30u));
    e.sw64f(esp + 0x4d0u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x640u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x4d0u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(edi + 0x38u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x20u));
    s4 = e.r64f(edi + 0x40u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x28u));
    s5 = e.r64f(edi + 0x48u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x30u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x4f0u, s6);
    s6 = e.sr64f(esp + 0x640u);
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_sub<PC>(s2, s3);
    s3 = e.r64f(edi + 0x20u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(edi + 0x28u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(edi + 0x30u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x4f0u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c456de;
    s0 = e.r64f(edi + 0x20u);
    e.w64f(edi + 0x8u, s0);
    s0 = e.r64f(edi + 0x28u);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x30u);
    e.w64f(edi + 0x18u, s0);
    s0 = e.r64f(edi + 0x38u);
    e.w64f(edi + 0x20u, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(edi + 0x28u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(edi + 0x30u, s0);
    e.w32(edi + 0x68u, 0x2u);
    s0 = e.r64f(edi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x20u));
    s1 = e.r64f(edi + 0x10u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x28u));
    s2 = e.r64f(edi + 0x18u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x30u));
    s3 = e.r64f(edi + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(edi + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(edi + 0x18u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x710u, s5);
    s6 = e.r64f(edi + 0x20u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x8u));
    e.sw64f(esp + 0x130u, s6);
    s7 = e.r64f(edi + 0x28u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x10u));
    e.sw64f(esp + 0x138u, s7);
    s7 = e.r64f(edi + 0x30u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x140u, s7);
    s7 = e.sr64f(esp + 0x138u);
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.sr64f(esp + 0x140u);
    s7 = ext_mul<PC>(s7, s4);
    s5 = ext_sub<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.sw64f(esp + 0x520u, s6);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x140u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x710u));
    s5 = ext_sub<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x130u);
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x138u));
    s4 = ext_sub<PC>(s4, s5);
    s5 = s3;
    s5 = ext_mul<PC>(s5, s2);
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_sub<PC>(s5, s6);
    s6 = s0;
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x520u);
    e.tick(); goto L_c44e95;
L_c456dc:;
L_c456de:;
    s0 = e.r64f(edi + 0x20u);
    ecx = esp + 0x58u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x8u));
    edx = esp + 0x38u;
    eax = esp + 0x7a8u;
    e.sw64f(esp + 0x58u, s0);
    s0 = e.r64f(edi + 0x28u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x10u));
    e.sw64f(esp + 0x60u, s0);
    s0 = e.r64f(edi + 0x30u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x68u, s0);
    s0 = e.r64f(edi + 0x38u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x8u));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x10u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x18u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc4572eu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4572eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax);
    ecx = edi + 0x88u;
    e.w64f(ecx, s0);
    esp = (u32)(esp - 0x8u);
    s0 = e.r64f(eax + 0x8u);
    e.w64f(ecx + 0x8u, s0);
    s0 = e.r64f(eax + 0x10u);
    eax = ecx;
    e.w64f(ecx + 0x10u, s0);
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x8u));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x10u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x18u));
    s3 = e.r64f(ecx + 0x8u);
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_mul<PC>(s2, e.r64f(ecx));
    s1 = ext_add<PC>(s1, s2);
    s2 = e.r64f(ecx + 0x10u);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc45778u); CallRet r = e.callx(0x401cd0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc45778u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vec3d_ScaleInPlace
    goto L_c47a00;
L_c4577d:;
    esi = edi + 0x8u;
    s1 = s2;
    ebx = edi + 0x20u;
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c4587d;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c4587d;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c4587d;
    s0 = e.r64f(esi);
    e.w64f(esi, s0);
    s0 = e.r64f(esi + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x8u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x10u));
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, 0x1u);
    goto L_c47a00;
L_c4587d:;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45971;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45971;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45971;
    s0 = e.r64f(ebx);
    e.w64f(esi, s0);
    s0 = e.r64f(ebx + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(ebx + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x8u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x10u));
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, 0x1u);
    goto L_c47a00;
L_c45971:;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45a6f;
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45a6f;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45a6f;
    s0 = e.r64f(edi + 0x38u);
    e.w64f(esi, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x8u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x10u));
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, 0x1u);
    goto L_c47a00;
L_c45a6f:;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x50u));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x58u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x60u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45b6d;
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x50u));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x58u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x60u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45b6d;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x50u));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x58u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x60u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c45b6d;
    s0 = e.r64f(edi + 0x50u);
    e.w64f(esi, s0);
    s0 = e.r64f(edi + 0x58u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(edi + 0x60u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x8u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x10u));
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, 0x1u);
    goto L_c47a00;
L_c45b6d:;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x680u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x100u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x680u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x108u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x110u, s1);
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x560u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x3a0u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x560u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.sw64f(esp + 0x3b0u, s2);
    s2 = e.r64f(ebx);
    s2 = ext_sub<PC>(s2, e.r64f(esi));
    s3 = e.r64f(ebx + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x8u));
    s4 = e.r64f(ebx + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x10u));
    s5 = e.r64f(esi);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x70u));
    s6 = e.r64f(esi + 0x8u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x78u));
    s7 = e.r64f(esi + 0x10u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x80u));
    { Extended T = s7; s7 = s6; s6 = T; }
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_add<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_add<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    { Extended A = s2, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s2;
    if (cf) goto L_c45e7a;
    s2 = e.r64f(esi);
    s2 = ext_sub<PC>(s2, e.r64f(ebx));
    s3 = e.r64f(esi + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x8u));
    s4 = e.r64f(esi + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(ebx + 0x10u));
    s5 = e.r64f(ebx);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x70u));
    s6 = e.r64f(ebx + 0x8u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x78u));
    s7 = e.r64f(ebx + 0x10u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x80u));
    { Extended T = s7; s7 = s6; s6 = T; }
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_add<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_add<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    { Extended A = s2, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s2;
    if (cf) goto L_c45e7a;
    s2 = e.r64f(ebx);
    s2 = ext_sub<PC>(s2, e.r64f(esi));
    s3 = e.r64f(ebx + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x8u));
    s4 = e.r64f(ebx + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x10u));
    s5 = s3;
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x110u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x108u));
    s5 = ext_sub<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x100u);
    s7 = s6;
    s4 = ext_mul<PC>(s4, s7);
    s7 = s2;
    s7 = ext_mul<PC>(s7, e.sr64f(esp + 0x110u));
    s4 = ext_sub<PC>(s4, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x108u));
    { Extended T = s6; s6 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s3 = ext_sub<PC>(s5, s3);
    s5 = e.r64f(esi);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x70u));
    s6 = e.r64f(esi + 0x8u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x78u));
    s7 = e.r64f(esi + 0x10u);
    s7 = ext_sub<PC>(s7, e.r64f(edi + 0x80u));
    { Extended T = s7; s7 = s6; s6 = T; }
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_add<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_add<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    { Extended A = s2, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s2;
    if (cf) goto L_c45e7a;
    s2 = e.r64f(ebx);
    s2 = ext_sub<PC>(s2, e.r64f(esi));
    s3 = e.r64f(ebx + 0x8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x8u));
    s4 = e.r64f(ebx + 0x10u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x10u));
    s5 = s4;
    s5 = ext_mul<PC>(s5, s1);
    s6 = s3;
    s7 = e.sr64f(esp + 0x3b0u);
    s6 = ext_mul<PC>(s6, s7);
    { Extended T = s7; s7 = s5; s5 = T; }
    s6 = ext_sub<PC>(s7, s6);
    s7 = s2;
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.sr64f(esp + 0x3a0u);
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s4 = ext_sub<PC>(s6, s4);
    s6 = e.sr64f(esp + 0x3a0u);
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s1 = ext_sub<PC>(s4, s1);
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s6);
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c45e7c;
    s0 = e.r64f(esi);
    e.w64f(esi, s0);
    s0 = e.r64f(esi + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(ebx);
    e.w64f(ebx, s0);
    s0 = e.r64f(ebx + 0x8u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(ebx + 0x10u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    s1 = e.r64f(esi + 0x8u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx + 0x8u));
    s2 = e.r64f(esi + 0x10u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x10u));
    s3 = e.r64f(esi);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(esi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(esi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    s6 = e.r64f(ebx);
    s6 = ext_sub<PC>(s6, e.r64f(esi));
    e.sw64f(esp + 0x2c8u, s6);
    s6 = e.r64f(ebx + 0x8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x2d0u, s6);
    s7 = e.r64f(ebx + 0x10u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x2d8u, s7);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s5);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x718u, s6);
    s6 = e.sr64f(esp + 0x2d8u);
    s6 = ext_mul<PC>(s6, s3);
    s7 = e.sr64f(esp + 0x2c8u);
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s7; s7 = s6; s6 = T; }
    s5 = ext_sub<PC>(s7, s5);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x2d0u);
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_sub<PC>(s5, s3);
    s5 = s4;
    s5 = ext_mul<PC>(s5, s2);
    s6 = s3;
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_sub<PC>(s5, s6);
    s6 = s0;
    s3 = ext_mul<PC>(s3, s6);
    s6 = e.sr64f(esp + 0x718u);
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s6; s6 = s3; s3 = T; }
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s5);
    s0 = ext_mul<PC>(s0, s4);
    s0 = ext_sub<PC>(s3, s0);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(edi + 0x88u, s2);
    e.w64f(edi + 0x90u, s1);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, 0x2u);
    goto L_c47a00;
L_c45e7a:;
L_c45e7c:;
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x590u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x2f8u, s6);
    s6 = e.sr64f(esp + 0x590u);
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s3; s3 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x300u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x308u, s1);
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x6b0u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x58u, s6);
    s6 = e.sr64f(esp + 0x6b0u);
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s3; s3 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x60u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x68u, s1);
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46173;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46173;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = s2;
    s5 = e.sr64f(esp + 0x308u);
    s4 = ext_mul<PC>(s4, s5);
    s6 = s3;
    s7 = e.sr64f(esp + 0x300u);
    s6 = ext_mul<PC>(s6, s7);
    { Extended T = s7; s7 = s4; s4 = T; }
    s6 = ext_sub<PC>(s7, s6);
    s7 = e.sr64f(esp + 0x2f8u);
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_sub<PC>(s4, s2);
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46173;
    ecx = esp + 0x38u;
    s0 = e.r64f(edi + 0x38u);
    edx = esp + 0x58u;
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    eax = esp + 0xe8u;
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x328u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x330u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x338u, s0);
    { e.retslot(esp - 4, 0xc4607fu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4607fu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x330u));
    s1 = e.sr64f(esp + 0x328u);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x338u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46173;
    ecx = esp + 0x38u;
    s0 = e.r64f(esi);
    edx = esp + 0x58u;
    e.w64f(esi, s0);
    eax = esp + 0xa0u;
    s0 = e.r64f(esi + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x38u);
    e.w64f(ebx, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x48u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x58u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x60u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x68u, s0);
    { e.retslot(esp - 4, 0xc4613bu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4613bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    edx = eax;
    ecx = esp + 0x20u;
    eax = esp + 0x88u;
L_c46148:;
    { e.retslot(esp - 4, 0xc4614du); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4614du, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax);
    e.w64f(edi + 0x88u, s0);
    s0 = e.r64f(eax + 0x8u);
    e.w64f(edi + 0x90u, s0);
    s0 = e.r64f(eax + 0x10u);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, 0x2u);
    goto L_c47a00;
L_c46173:;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(ebx));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(ebx + 0x8u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x5c0u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x1c0u, s6);
    s6 = e.sr64f(esp + 0x5c0u);
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s3; s3 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x1c8u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x1d0u, s1);
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(ebx));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(ebx + 0x8u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x788u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x38u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x788u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x40u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x48u, s1);
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46447;
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46447;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = s2;
    s5 = e.sr64f(esp + 0x1d0u);
    s4 = ext_mul<PC>(s4, s5);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x1c8u));
    s4 = ext_sub<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x1c0u);
    s3 = ext_mul<PC>(s3, s6);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_sub<PC>(s6, s5);
    { Extended T = s5; s5 = s1; s1 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x1c8u));
    { Extended T = s5; s5 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_sub<PC>(s4, s3);
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s6);
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46447;
    ecx = esp + 0x20u;
    s0 = e.r64f(edi + 0x38u);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    eax = esp + 0x88u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x358u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x360u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x368u, s0);
    { e.retslot(esp - 4, 0xc46379u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46379u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x360u));
    s1 = e.sr64f(esp + 0x358u);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x368u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46447;
    ecx = esp + 0x20u;
    s0 = e.r64f(ebx);
    edx = esp + 0x38u;
    e.w64f(esi, s0);
    eax = esp + 0xa0u;
    s0 = e.r64f(ebx + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(ebx + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x38u);
    e.w64f(ebx, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    e.sw64f(esp + 0x58u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x60u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x68u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc46435u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46435u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    edx = eax;
    ecx = esp + 0x58u;
    eax = esp + 0xe8u;
    e.tick(); goto L_c46148;
L_c46447:;
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x5f0u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x1d8u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x5f0u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x1e0u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x1e8u, s1);
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x440u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x38u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x440u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x40u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x48u, s1);
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46725;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x50u));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x58u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x60u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46725;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = s2;
    s5 = e.sr64f(esp + 0x1e8u);
    s4 = ext_mul<PC>(s4, s5);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x1e0u));
    s4 = ext_sub<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x1d8u);
    s7 = s6;
    s3 = ext_mul<PC>(s3, s7);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_sub<PC>(s6, s5);
    { Extended T = s5; s5 = s1; s1 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x1e0u));
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_sub<PC>(s4, s2);
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46725;
    ecx = esp + 0x20u;
    s0 = e.r64f(edi + 0x50u);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    eax = esp + 0x88u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x388u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x390u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x398u, s0);
    { e.retslot(esp - 4, 0xc46657u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46657u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x390u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x388u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x398u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46725;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    e.w64f(esi, s0);
    eax = esp + 0xa0u;
    s0 = e.r64f(esi + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x50u);
    e.w64f(ebx, s0);
    s0 = e.r64f(edi + 0x58u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(edi + 0x60u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    e.sw64f(esp + 0x58u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x60u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x68u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc46713u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46713u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    edx = eax;
    ecx = esp + 0x58u;
    eax = esp + 0xe8u;
    e.tick(); goto L_c46148;
L_c46725:;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(ebx));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(ebx + 0x8u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x458u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x1a8u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x458u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x1b0u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x1b8u, s1);
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(ebx));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(ebx + 0x8u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x488u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x38u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x488u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x40u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x48u, s1);
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c469fb;
    s1 = e.r64f(ebx);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x50u));
    s2 = e.r64f(ebx + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x58u));
    s3 = e.r64f(ebx + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x60u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c469fb;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = s2;
    s5 = e.sr64f(esp + 0x1b8u);
    s4 = ext_mul<PC>(s4, s5);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x1b0u));
    s4 = ext_sub<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x1a8u);
    s7 = s6;
    s3 = ext_mul<PC>(s3, s7);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_sub<PC>(s6, s5);
    { Extended T = s5; s5 = s1; s1 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x1b0u));
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_sub<PC>(s4, s2);
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s3 = ext_mul<PC>(s3, s6);
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c469fb;
    ecx = esp + 0x20u;
    s0 = e.r64f(edi + 0x50u);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    eax = esp + 0x88u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x220u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x228u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x230u, s0);
    { e.retslot(esp - 4, 0xc4692du); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4692du, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x228u));
    s1 = e.sr64f(esp + 0x220u);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x230u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c469fb;
    ecx = esp + 0x20u;
    s0 = e.r64f(ebx);
    edx = esp + 0x38u;
    e.w64f(esi, s0);
    eax = esp + 0xa0u;
    s0 = e.r64f(ebx + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(ebx + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x50u);
    e.w64f(ebx, s0);
    s0 = e.r64f(edi + 0x58u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(edi + 0x60u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    e.sw64f(esp + 0x58u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x60u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x68u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc469e9u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc469e9u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    edx = eax;
    ecx = esp + 0x58u;
    eax = esp + 0xe8u;
    e.tick(); goto L_c46148;
L_c469fb:;
    s1 = e.r64f(esi);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(esi + 0x8u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(esi + 0x10u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x38u));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x40u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x4b8u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x1f0u, s6);
    s6 = e.sr64f(esp + 0x4b8u);
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s3; s3 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x1f8u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x200u, s1);
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x38u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x40u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x4e8u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x38u, s6);
    s6 = e.sr64f(esp + 0x4e8u);
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s3; s3 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x40u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x48u, s1);
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46cfd;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x50u));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x58u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x60u));
    s4 = e.r64f(edi + 0x50u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x58u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x60u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46cfd;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(edi + 0x38u));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(edi + 0x40u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x48u));
    s4 = s2;
    s5 = e.sr64f(esp + 0x200u);
    s4 = ext_mul<PC>(s4, s5);
    s6 = s3;
    s7 = e.sr64f(esp + 0x1f8u);
    s6 = ext_mul<PC>(s6, s7);
    { Extended T = s7; s7 = s4; s4 = T; }
    s6 = ext_sub<PC>(s7, s6);
    s7 = e.sr64f(esp + 0x1f0u);
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_sub<PC>(s4, s2);
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s6);
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46cfd;
    ecx = esp + 0x20u;
    s0 = e.r64f(edi + 0x50u);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    eax = esp + 0x88u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x38u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x2e0u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x2e8u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x2f0u, s0);
    { e.retslot(esp - 4, 0xc46c08u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46c08u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x2e8u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x2e0u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x2f0u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c46cfd;
    ecx = esp + 0x20u;
    s0 = e.r64f(edi + 0x38u);
    edx = esp + 0x38u;
    e.w64f(esi, s0);
    eax = esp + 0xa0u;
    s0 = e.r64f(edi + 0x40u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x50u);
    e.w64f(ebx, s0);
    s0 = e.r64f(edi + 0x58u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(edi + 0x60u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    e.sw64f(esp + 0x58u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x60u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x68u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc46cc5u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46cc5u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    edx = eax;
    ecx = esp + 0x58u;
    eax = esp + 0xe8u;
    { e.retslot(esp - 4, 0xc46cd7u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46cd7u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax);
    e.w64f(edi + 0x88u, s0);
    s0 = e.r64f(eax + 0x8u);
    e.w64f(edi + 0x90u, s0);
    s0 = e.r64f(eax + 0x10u);
    e.w64f(edi + 0x98u, s0);
    e.w32(edi + 0x68u, 0x2u);
    e.tick(); goto L_c44a87;
L_c46cfd:;
    s1 = e.r64f(edi + 0x38u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x40u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x48u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x518u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x20u, s6);
    s7 = e.sr64f(esp + 0x518u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    e.sw64f(esp + 0x28u, s6);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.sw64f(esp + 0x30u, s3);
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    s7 = e.r64f(edi + 0x50u);
    s7 = ext_sub<PC>(s7, e.r64f(esi));
    e.sw64f(esp + 0x3e8u, s7);
    s7 = e.r64f(edi + 0x58u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x3f0u, s7);
    s7 = e.r64f(edi + 0x60u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x10u));
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s4; s4 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s4 = ext_add<PC>(s4, s7);
    s6 = ext_mul<PC>(s6, s3);
    s4 = ext_add<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x3f0u);
    s6 = ext_mul<PC>(s6, s2);
    s7 = e.sr64f(esp + 0x3e8u);
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_add<PC>(s6, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s4 = ext_mul<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c47059;
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x548u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x548u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c4705f;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    eax = esp + 0x88u;
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x48u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x250u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x258u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x260u, s0);
    { e.retslot(esp - 4, 0xc46e83u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46e83u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x258u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x250u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x260u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c4705f;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    eax = esp + 0x58u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x38u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc46efcu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46efcu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(edi + 0x38u);
    ecx = esp + 0x58u;
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    edx = esp + 0x20u;
    eax = esp + 0xa0u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x340u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x348u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x350u, s0);
    { e.retslot(esp - 4, 0xc46f56u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc46f56u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x348u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x340u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x350u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c4705f;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    e.w64f(esi, s0);
    eax = esp + 0xe8u;
    s0 = e.r64f(esi + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(ebx);
    e.w64f(ebx, s0);
    s0 = e.r64f(ebx + 0x8u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(ebx + 0x10u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(edi + 0x38u);
    e.w64f(edi + 0x38u, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(edi + 0x40u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(edi + 0x48u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x38u);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc47004u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc47004u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax);
    ecx = edi + 0x88u;
    e.w64f(ecx, s0);
    esp = (u32)(esp - 0x8u);
    s0 = e.r64f(eax + 0x8u);
    e.w64f(ecx + 0x8u, s0);
    s0 = e.r64f(eax + 0x10u);
    eax = ecx;
    e.w64f(ecx + 0x10u, s0);
    s0 = e.r64f(edi + 0x70u);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    s1 = e.r64f(edi + 0x78u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x8u));
    s2 = e.r64f(edi + 0x80u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x10u));
    s3 = e.r64f(ecx + 0x8u);
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_mul<PC>(s2, e.r64f(ecx));
    s1 = ext_add<PC>(s1, s2);
    s2 = e.r64f(ecx + 0x10u);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc4704du); CallRet r = e.callx(0x401cd0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4704du, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vec3d_ScaleInPlace
    e.w32(edi + 0x68u, 0x3u);
    e.tick(); goto L_c44a87;
L_c47059:;
    s1 = s3;
L_c4705f:;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x570u, s5);
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x20u, s6);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x28u, s5);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s4 = ext_mul<PC>(s4, e.sr64f(esp + 0x570u));
    s2 = ext_sub<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.sw64f(esp + 0x30u, s3);
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    s7 = e.r64f(edi + 0x38u);
    s7 = ext_sub<PC>(s7, e.r64f(esi));
    e.sw64f(esp + 0x3b8u, s7);
    s7 = e.r64f(edi + 0x40u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x3c0u, s7);
    s7 = e.r64f(edi + 0x48u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x10u));
    { Extended T = s7; s7 = s4; s4 = T; }
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s5 = ext_add<PC>(s5, s7);
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x3b8u);
    s6 = ext_mul<PC>(s6, s2);
    s7 = e.sr64f(esp + 0x3c0u);
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_add<PC>(s6, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s4 = ext_add<PC>(s4, s6);
    s4 = ext_mul<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c473b5;
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x5a8u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x5c8u, s6);
    s6 = s2;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x5a8u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_sub<PC>(s3, s2);
    s3 = e.r64f(esi);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(esi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(esi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x5c8u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c473bb;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x50u));
    eax = esp + 0x88u;
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x58u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x60u));
    e.sw64f(esp + 0x48u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x280u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x288u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x290u, s0);
    { e.retslot(esp - 4, 0xc471f5u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc471f5u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x288u));
    s1 = e.sr64f(esp + 0x280u);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x290u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c473bb;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    eax = esp + 0x58u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x50u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc4726eu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4726eu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(edi + 0x50u);
    ecx = esp + 0x58u;
    s0 = ext_sub<PC>(s0, e.r64f(ebx));
    edx = esp + 0x20u;
    eax = esp + 0xa0u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x310u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x318u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x320u, s0);
    { e.retslot(esp - 4, 0xc472c8u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc472c8u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x318u));
    s1 = e.sr64f(esp + 0x310u);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x320u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c473bb;
    edx = edi + 0x38u;
    s0 = e.r64f(esi);
    ecx = esi;
    e.w64f(esi, s0);
    eax = esp + 0xe8u;
    s0 = e.r64f(esi + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(ebx);
    e.w64f(ebx, s0);
    s0 = e.r64f(ebx + 0x8u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(ebx + 0x10u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(edi + 0x50u);
    e.w64f(edx, s0);
    s0 = e.r64f(edi + 0x58u);
    e.w64f(edx + 0x8u, s0);
    s0 = e.r64f(edi + 0x60u);
    e.w64f(edx + 0x10u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(esi));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x30u, s0);
    { e.retslot(esp - 4, 0xc47355u); CallRet r = e.callx(0x401cb0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc47355u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_SubtractReversed
    edx = eax;
    ecx = esp + 0x20u;
    eax = esp + 0x38u;
    { e.retslot(esp - 4, 0xc47364u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc47364u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax);
    ebx = edi + 0x88u;
    e.w64f(ebx, s0);
    s0 = e.r64f(eax + 0x8u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(eax + 0x10u);
    eax = esp + 0x20u;
L_c4737b:;
    ecx = esi;
    e.w64f(ebx + 0x10u, s0);
    edx = edi + 0x70u;
    { e.retslot(esp - 4, 0xc47388u); CallRet r = e.callx(0x401cb0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc47388u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_SubtractReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.r64f(ebx + 0x8u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.r64f(ebx));
L_c47392:;
    s0 = ext_add<PC>(s0, s1);
    esp = (u32)(esp - 0x8u);
    s1 = e.r64f(eax + 0x10u);
    eax = ebx;
    s1 = ext_mul<PC>(s1, e.r64f(ebx + 0x10u));
    s0 = ext_add<PC>(s0, s1);
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc473a9u); CallRet r = e.callx(0x401cd0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc473a9u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vec3d_ScaleInPlace
    e.w32(edi + 0x68u, 0x3u);
    e.tick(); goto L_c44a87;
L_c473b5:;
    s2 = s3;
    s1 = s2;
L_c473bb:;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(esi));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x10u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x600u, s5);
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x20u, s6);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x28u, s5);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s4 = ext_mul<PC>(s4, e.sr64f(esp + 0x600u));
    s2 = ext_sub<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.sw64f(esp + 0x30u, s3);
    s4 = e.r64f(esi);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(esi + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(esi + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    s7 = e.r64f(ebx);
    s7 = ext_sub<PC>(s7, e.r64f(esi));
    e.sw64f(esp + 0x3d0u, s7);
    s7 = e.r64f(ebx + 0x8u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x8u));
    e.sw64f(esp + 0x3d8u, s7);
    s7 = e.r64f(ebx + 0x10u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x10u));
    { Extended T = s7; s7 = s4; s4 = T; }
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s5 = ext_add<PC>(s5, s7);
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x3d0u);
    s6 = ext_mul<PC>(s6, s2);
    s7 = e.sr64f(esp + 0x3d8u);
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_add<PC>(s6, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s4 = ext_add<PC>(s4, s6);
    s4 = ext_mul<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c476ef;
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(esi));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x8u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x10u));
    e.sw64f(esp + 0x638u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x658u, s6);
    s6 = s2;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x638u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_sub<PC>(s3, s2);
    s3 = e.r64f(esi);
    s3 = ext_sub<PC>(s3, e.r64f(edi + 0x70u));
    s4 = e.r64f(esi + 0x8u);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x78u));
    s5 = e.r64f(esi + 0x10u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x80u));
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x658u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_add<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c476f5;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x50u));
    eax = esp + 0x88u;
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x58u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x60u));
    e.sw64f(esp + 0x48u, s0);
    s0 = e.r64f(esi);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x2b0u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x2b8u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x2c0u, s0);
    { e.retslot(esp - 4, 0xc47552u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc47552u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x2b8u));
    s1 = e.sr64f(esp + 0x2b0u);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x2c0u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c476f5;
    ecx = esp + 0x20u;
    s0 = e.r64f(esi);
    edx = esp + 0x38u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    eax = esp + 0x58u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x50u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc475cdu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc475cdu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(edi + 0x50u);
    ecx = esp + 0x58u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    edx = esp + 0x20u;
    eax = esp + 0xa0u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x38u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x370u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x378u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x380u, s0);
    { e.retslot(esp - 4, 0xc47629u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc47629u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x378u));
    s1 = e.sr64f(esp + 0x370u);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x380u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c476f5;
    ecx = esi;
    s0 = e.r64f(esi);
    eax = esp + 0xe8u;
    e.w64f(esi, s0);
    edx = ebx;
    s0 = e.r64f(esi + 0x8u);
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(esi + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x38u);
    e.w64f(ebx, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(edi + 0x50u);
    e.w64f(edi + 0x38u, s0);
    s0 = e.r64f(edi + 0x58u);
    e.w64f(edi + 0x40u, s0);
    s0 = e.r64f(edi + 0x60u);
    e.w64f(edi + 0x48u, s0);
    { e.retslot(esp - 4, 0xc4769bu); CallRet r = e.callx(0x401cb0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4769bu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_SubtractReversed
    ebx = eax;
    ecx = esi;
    eax = esp + 0x20u;
    edx = edi + 0x38u;
    { e.retslot(esp - 4, 0xc476abu); CallRet r = e.callx(0x401cb0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc476abu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_SubtractReversed
    edx = eax;
    ecx = ebx;
    eax = esp + 0x38u;
    { e.retslot(esp - 4, 0xc476b8u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc476b8u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax);
    e.w64f(edi + 0x88u, s0);
    ebx = edi + 0x88u;
    s0 = e.r64f(eax + 0x8u);
    ecx = esi;
    e.w64f(ebx + 0x8u, s0);
    edx = edi + 0x70u;
    s0 = e.r64f(eax + 0x10u);
    eax = esp + 0x58u;
    e.w64f(ebx + 0x10u, s0);
    { e.retslot(esp - 4, 0xc476e0u); CallRet r = e.callx(0x401cb0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc476e0u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_SubtractReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.r64f(ebx + 0x8u));
    s1 = e.r64f(ebx);
    s1 = ext_mul<PC>(s1, e.r64f(eax));
    e.tick(); goto L_c47392;
L_c476ef:;
    s2 = s3;
    s1 = s2;
L_c476f5:;
    s1 = e.r64f(edi + 0x50u);
    s1 = ext_sub<PC>(s1, e.r64f(ebx));
    s2 = e.r64f(edi + 0x58u);
    s2 = ext_sub<PC>(s2, e.r64f(ebx + 0x8u));
    s3 = e.r64f(edi + 0x60u);
    s3 = ext_sub<PC>(s3, e.r64f(ebx + 0x10u));
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(ebx));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(ebx + 0x8u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x698u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x20u, s6);
    s7 = e.sr64f(esp + 0x698u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    e.sw64f(esp + 0x28u, s6);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.sw64f(esp + 0x30u, s3);
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    s7 = e.r64f(esi);
    s7 = ext_sub<PC>(s7, e.r64f(ebx));
    e.sw64f(esp + 0x400u, s7);
    s7 = e.r64f(esi + 0x8u);
    s7 = ext_sub<PC>(s7, e.r64f(ebx + 0x8u));
    e.sw64f(esp + 0x408u, s7);
    s7 = e.r64f(esi + 0x10u);
    s7 = ext_sub<PC>(s7, e.r64f(ebx + 0x10u));
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s4; s4 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s4 = ext_add<PC>(s4, s7);
    s6 = ext_mul<PC>(s6, s3);
    s4 = ext_add<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x408u);
    s6 = ext_mul<PC>(s6, s2);
    s7 = e.sr64f(esp + 0x400u);
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_add<PC>(s6, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s4 = ext_mul<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c479f8;
    s4 = e.r64f(edi + 0x38u);
    s4 = ext_sub<PC>(s4, e.r64f(ebx));
    s5 = e.r64f(edi + 0x40u);
    s5 = ext_sub<PC>(s5, e.r64f(ebx + 0x8u));
    s6 = e.r64f(edi + 0x48u);
    s6 = ext_sub<PC>(s6, e.r64f(ebx + 0x10u));
    e.sw64f(esp + 0x6c8u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x6c8u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    s4 = e.r64f(ebx);
    s4 = ext_sub<PC>(s4, e.r64f(edi + 0x70u));
    s5 = e.r64f(ebx + 0x8u);
    s5 = ext_sub<PC>(s5, e.r64f(edi + 0x78u));
    s6 = e.r64f(ebx + 0x10u);
    s6 = ext_sub<PC>(s6, e.r64f(edi + 0x80u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_add<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c47a00;
    s0 = e.r64f(ebx);
    ecx = esp + 0x20u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x50u));
    edx = esp + 0x38u;
    eax = esp + 0x88u;
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x58u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x60u));
    e.sw64f(esp + 0x48u, s0);
    s0 = e.r64f(ebx);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x208u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x210u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x218u, s0);
    { e.retslot(esp - 4, 0xc4787au); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4787au, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x210u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x208u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x218u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c47a00;
    s0 = e.r64f(ebx);
    ecx = esp + 0x20u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    edx = esp + 0x38u;
    eax = esp + 0x58u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(ebx + 0x8u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(ebx + 0x10u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x50u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    e.sw64f(esp + 0x38u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x40u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x48u, s0);
    { e.retslot(esp - 4, 0xc478f3u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc478f3u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(edi + 0x50u);
    ecx = esp + 0x58u;
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x38u));
    edx = esp + 0x20u;
    eax = esp + 0xa0u;
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(edi + 0x58u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x40u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(edi + 0x60u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x48u));
    e.sw64f(esp + 0x30u, s0);
    s0 = e.r64f(edi + 0x38u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x70u));
    e.sw64f(esp + 0x238u, s0);
    s0 = e.r64f(edi + 0x40u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x78u));
    e.sw64f(esp + 0x240u, s0);
    s0 = e.r64f(edi + 0x48u);
    s0 = ext_sub<PC>(s0, e.r64f(edi + 0x80u));
    e.sw64f(esp + 0x248u, s0);
    { e.retslot(esp - 4, 0xc4794fu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4794fu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax + 0x8u);
    s0 = ext_mul<PC>(s0, e.sr64f(esp + 0x240u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x238u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(eax + 0x10u);
    s1 = ext_mul<PC>(s1, e.sr64f(esp + 0x248u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c47a00;
    s0 = e.r64f(ebx);
    ecx = esi;
    e.w64f(esi, s0);
    eax = esp + 0xe8u;
    s0 = e.r64f(ebx + 0x8u);
    edx = ebx;
    e.w64f(esi + 0x8u, s0);
    s0 = e.r64f(ebx + 0x10u);
    e.w64f(esi + 0x10u, s0);
    s0 = e.r64f(edi + 0x38u);
    e.w64f(ebx, s0);
    s0 = e.r64f(edi + 0x40u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(edi + 0x48u);
    e.w64f(ebx + 0x10u, s0);
    s0 = e.r64f(edi + 0x50u);
    e.w64f(edi + 0x38u, s0);
    s0 = e.r64f(edi + 0x58u);
    e.w64f(edi + 0x40u, s0);
    s0 = e.r64f(edi + 0x60u);
    e.w64f(edi + 0x48u, s0);
    { e.retslot(esp - 4, 0xc479bfu); CallRet r = e.callx(0x401cb0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc479bfu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_SubtractReversed
    ebx = eax;
    ecx = esi;
    eax = esp + 0x20u;
    edx = edi + 0x38u;
    { e.retslot(esp - 4, 0xc479cfu); CallRet r = e.callx(0x401cb0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc479cfu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_SubtractReversed
    edx = eax;
    ecx = ebx;
    eax = esp + 0x38u;
    { e.retslot(esp - 4, 0xc479dcu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc479dcu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(eax);
    ebx = edi + 0x88u;
    e.w64f(ebx, s0);
    s0 = e.r64f(eax + 0x8u);
    e.w64f(ebx + 0x8u, s0);
    s0 = e.r64f(eax + 0x10u);
    eax = esp + 0x58u;
    e.tick(); goto L_c4737b;
L_c479f8:;
    s0 = s3;
    s1 = s2;
L_c47a00:;
    { u32 A = e.r32(edi + 0x68u), B = (u32)(0x4u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c44a87; }
L_c47a0a:;
    eax = e.sr32(ebp + 0x8u);
    s0 = e.sr64f(esp + 0xd0u);
    e.wf(eax + 0xcu, st32(s0));
    s0 = e.sr64f(esp + 0xd8u);
    e.wf(eax + 0x10u, st32(s0));
    s0 = e.sr64f(esp + 0xe0u);
    e.wf(eax + 0x14u, st32(s0));
    s0 = e.r64f(edi + 0x70u);
    e.wf(eax, st32(s0));
    s0 = e.r64f(edi + 0x78u);
    e.wf(eax + 0x4u, st32(s0));
    s0 = e.r64f(edi + 0x80u);
    e.wf(eax + 0x8u, st32(s0));
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_c47a4a:;
    s0 = s5;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    s1 = s3;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_c47a61:;
    s0 = s5;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    s0 = s4;
    s1 = s3;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_c47a78:;
    s0 = s3;
    edi = e.sr32(esp); esp += 4;
    s0 = s2;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xc49a30 Dyn_BoxBoxIntersect_vslot0: 1862 lenh exe, ret 0x14
template <int PC, class E> CallRet l_c49a30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    esp = (u32)(esp - 0x22cu);
    eax = e.sr32(ebp + 0xcu);
    s0 = ld(e.rf(eax + 0x38u));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xcu, st32(s0));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(ebp + 0x10u);
    s0 = ld(e.rf(esi + 0xcu));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.rf(esi));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0x18u));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x3cu));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x44u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x40u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0xf0u, st32(s5));
    s5 = ld(e.rf(esi + 0x10u));
    e.swf(esp + 0x44u, st32(s5));
    s5 = ld(e.rf(esi + 0x4u));
    e.swf(esp + 0x3cu, st32(s5));
    s5 = ld(e.rf(esi + 0x1cu));
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.srf(esp + 0x3cu));
    s6 = s5;
    s0 = ext_mul<PC>(s0, s6);
    s6 = ld(e.srf(esp + 0x44u));
    s7 = s6;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s6);
    s6 = ld(e.srf(esp + 0x40u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s1 = ext_add<PC>(s1, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0xf4u, st32(s5));
    s5 = ld(e.rf(esi + 0x14u));
    e.swf(esp + 0x44u, st32(s5));
    s5 = ld(e.rf(esi + 0x8u));
    e.swf(esp + 0x54u, st32(s5));
    s5 = ld(e.rf(esi + 0x20u));
    e.swf(esp + 0x3cu, st32(s5));
    s5 = ld(e.srf(esp + 0x54u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x10u)));
    s6 = ld(e.srf(esp + 0x44u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x14u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x3cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xf8u, st32(s5));
    s5 = ld(e.rf(eax + 0x44u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(eax + 0x40u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.rf(eax + 0x48u));
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s5 = ext_mul<PC>(s5, s2);
    s6 = ld(e.srf(esp + 0x14u));
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x10u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xfcu, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s5 = ext_mul<PC>(s5, s1);
    s6 = ld(e.srf(esp + 0x14u));
    s6 = ext_mul<PC>(s6, s0);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x10u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x40u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x100u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x54u)));
    s6 = ld(e.srf(esp + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x44u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x10u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x3cu)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x104u, st32(s5));
    s5 = ld(e.rf(eax + 0x50u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(eax + 0x4cu));
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(eax + 0x54u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, s2);
    s6 = ld(e.srf(esp + 0x14u));
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x108u, st32(s5));
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, s1);
    s6 = ld(e.srf(esp + 0x14u));
    s6 = ext_mul<PC>(s6, s0);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x40u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x10cu, st32(s5));
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x54u)));
    s6 = ld(e.srf(esp + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x44u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x3cu)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x110u, st32(s5));
    s5 = ld(e.rf(eax + 0x5cu));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(eax + 0x58u));
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(eax + 0x60u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.srf(esp + 0x10u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s7 = s6;
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s4 = ext_add<PC>(s4, s6);
    s6 = ld(e.rf(esi + 0x24u));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x114u, st32(s5));
    s5 = s4;
    s1 = ext_mul<PC>(s1, s5);
    s5 = s2;
    s0 = ext_mul<PC>(s0, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    edi = e.sr32(ebp + 0x18u);
    s0 = ext_add<PC>(s0, s4);
    ecx = e.sr32(ebp + 0x14u);
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x40u)));
    s0 = ext_add<PC>(s0, s4);
    s4 = ld(e.rf(esi + 0x28u));
    s0 = ext_add<PC>(s0, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x118u, st32(s3));
    s3 = ld(e.srf(esp + 0x54u));
    s1 = ext_mul<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, ld(e.srf(esp + 0x44u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.srf(esp + 0x3cu));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_add<PC>(s0, ld(e.rf(esi + 0x2cu)));
    e.swf(esp + 0x11cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x38u));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.rf(edi + 0xcu));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.rf(ecx + 0x34u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(edi));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x3cu));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.rf(edi + 0x18u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x18u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x3cu));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x44u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x40u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x120u, st32(s5));
    s5 = ld(e.rf(edi + 0x10u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(edi + 0x1cu));
    e.swf(esp + 0x3cu, st32(s5));
    s5 = s2;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x14u)));
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = s4;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x3cu)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x124u, st32(s5));
    s5 = ld(e.rf(edi + 0x14u));
    e.swf(esp + 0x44u, st32(s5));
    s5 = ld(e.rf(edi + 0x8u));
    e.swf(esp + 0x54u, st32(s5));
    s5 = ld(e.rf(edi + 0x20u));
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.srf(esp + 0x54u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    s6 = ld(e.srf(esp + 0x44u));
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s5);
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x40u)));
    s1 = ext_add<PC>(s1, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x128u, st32(s3));
    s3 = ld(e.rf(ecx + 0x44u));
    e.swf(esp + 0x80u, st32(s3));
    s3 = ld(e.rf(ecx + 0x40u));
    e.swf(esp + 0x54u, st32(s3));
    s3 = ld(e.rf(ecx + 0x48u));
    e.swf(esp + 0x28u, st32(s3));
    s3 = s0;
    s4 = ld(e.srf(esp + 0x54u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0x80u));
    s6 = s5;
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s1 = ext_add<PC>(s1, s5);
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s1 = ext_add<PC>(s1, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0x12cu, st32(s5));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x14u)));
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x3cu)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x130u, st32(s5));
    s2 = ext_mul<PC>(s2, s4);
    s3 = ext_mul<PC>(s3, ld(e.srf(esp + 0x44u)));
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x40u));
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x134u, st32(s1));
    s1 = ld(e.rf(ecx + 0x50u));
    e.swf(esp + 0x80u, st32(s1));
    s1 = ld(e.rf(edi + 0xcu));
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(ecx + 0x4cu));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.rf(ecx + 0x54u));
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(edi + 0x18u));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s3 = ld(e.srf(esp + 0x80u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    s4 = s0;
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x10u));
    s6 = ld(e.srf(esp + 0x18u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x138u, st32(s5));
    s5 = ld(e.rf(edi + 0x10u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.rf(edi + 0x4u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(edi + 0x1cu));
    e.swf(esp + 0x3cu, st32(s5));
    s5 = ld(e.srf(esp + 0x14u));
    s5 = ext_mul<PC>(s5, s2);
    s6 = ld(e.srf(esp + 0x18u));
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x3cu));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x13cu, st32(s5));
    s5 = ld(e.rf(edi + 0x14u));
    edx = e.r32(eax + 0x210u);
    e.swf(esp + 0x80u, st32(s5));
    e.sw32(esp + 0x150u, edx);
    s5 = ld(e.rf(edi + 0x8u));
    edx = e.r32(eax + 0x214u);
    e.swf(esp + 0x28u, st32(s5));
    eax = e.r32(eax + 0x218u);
    s5 = ld(e.rf(edi + 0x20u));
    e.sw32(esp + 0x154u, edx);
    e.swf(esp + 0x44u, st32(s5));
    edx = e.r32(ecx + 0x210u);
    s5 = ld(e.srf(esp + 0x28u));
    e.sw32(esp + 0x158u, eax);
    s6 = s5;
    eax = e.r32(ecx + 0x214u);
    s2 = ext_mul<PC>(s2, s6);
    e.sw32(esp + 0x15cu, edx);
    s6 = ld(e.srf(esp + 0x80u));
    edx = e.sr32(ebp + 0x8u);
    s7 = s6;
    e.sw32(esp + 0x160u, eax);
    s3 = ext_mul<PC>(s3, s7);
    e.sw32(esp + 0x168u, edx);
    { Extended T = s6; s6 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s6);
    s6 = ld(e.srf(esp + 0x44u));
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s4 = ext_add<PC>(s4, s5);
    e.swf(esp + 0x140u, st32(s4));
    s4 = ld(e.rf(ecx + 0x5cu));
    e.swf(esp + 0x28u, st32(s4));
    s4 = ld(e.rf(ecx + 0x58u));
    e.swf(esp + 0x80u, st32(s4));
    s4 = ld(e.rf(ecx + 0x60u));
    ecx = e.r32(ecx + 0x218u);
    e.swf(esp + 0x40u, st32(s4));
    e.sw32(esp + 0x164u, ecx);
    s4 = ld(e.srf(esp + 0x28u));
    s5 = s4;
    s1 = ext_mul<PC>(s1, s5);
    s5 = ld(e.srf(esp + 0x80u));
    s6 = s5;
    s0 = ext_mul<PC>(s0, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s5);
    s5 = ld(e.srf(esp + 0x40u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s0 = ext_add<PC>(s0, s6);
    s6 = ld(e.rf(edi + 0x24u));
    s0 = ext_add<PC>(s0, s6);
    { Extended T = s5; s5 = s0; s0 = T; }
    e.swf(esp + 0x144u, st32(s5));
    s5 = s1;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x14u)));
    s6 = s4;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = s0;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x3cu)));
    s5 = ext_add<PC>(s5, s6);
    s5 = ext_add<PC>(s5, ld(e.rf(edi + 0x28u)));
    e.swf(esp + 0x148u, st32(s5));
    { Extended T = s4; s4 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_mul<PC>(s2, s3);
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.srf(esp + 0x44u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_add<PC>(s0, ld(e.rf(edi + 0x2cu)));
    e.swf(esp + 0x14cu, st32(s0));
    s0 = ld(e.srf(esp + 0x120u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0xf0u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x124u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0xf4u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x128u));
    s6 = ld(e.srf(esp + 0xf8u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x214u, st32(s5));
    s5 = s0;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0xfcu)));
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x100u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x128u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x104u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x218u, st32(s5));
    s5 = s3;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x10cu)));
    s6 = s0;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x108u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x128u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x110u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x21cu, st32(s5));
    s5 = ld(e.srf(esp + 0x12cu));
    s5 = ext_mul<PC>(s5, s2);
    s6 = ld(e.srf(esp + 0x130u));
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_add<PC>(s5, s6);
    s6 = s4;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x134u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x220u, st32(s5));
    s5 = ld(e.srf(esp + 0x12cu));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0xfcu)));
    s6 = ld(e.srf(esp + 0x130u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x100u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x104u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x134u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x224u, st32(s5));
    s5 = ld(e.srf(esp + 0x130u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x10cu)));
    s6 = ld(e.srf(esp + 0x12cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x108u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x110u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x134u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x228u, st32(s5));
    s5 = s2;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x138u)));
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x13cu)));
    s5 = ext_add<PC>(s5, s6);
    s6 = s4;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x140u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x22cu, st32(s5));
    s5 = ld(e.srf(esp + 0xfcu));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x138u)));
    s6 = ld(e.srf(esp + 0x100u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x13cu)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x104u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x140u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x230u, st32(s5));
    s5 = ld(e.srf(esp + 0x10cu));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x13cu)));
    s6 = ld(e.srf(esp + 0x108u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x138u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x110u));
    x0 = X{{e.r32(0xd7a244u), 0u, 0u, 0u}};
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x140u)));
    eax = esp + 0xf0u;
    e.sw32(esp + 0x54u, x0.u[0]);
    ebx = 0u;
    s5 = ext_add<PC>(s5, s6);
    e.sw32(esp + 0x10u, eax);
    e.swf(esp + 0x234u, st32(s5));
    s5 = ld(e.srf(esp + 0x144u));
    s5 = ext_sub<PC>(s5, ld(e.srf(esp + 0x114u)));
    e.swf(esp + 0x58u, st32(s5));
    s5 = ld(e.srf(esp + 0x148u));
    s5 = ext_sub<PC>(s5, ld(e.srf(esp + 0x118u)));
    e.swf(esp + 0x5cu, st32(s5));
    s5 = ld(e.srf(esp + 0x14cu));
    s5 = ext_sub<PC>(s5, ld(e.srf(esp + 0x11cu)));
    e.swf(esp + 0x60u, st32(s5));
    s5 = ld(e.srf(esp + 0x58u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    s6 = ld(e.srf(esp + 0x5cu));
    s7 = s6;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s6);
    s6 = ld(e.srf(esp + 0x60u));
    s7 = s6;
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x48u, st32(s5));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0xfcu)));
    s6 = s2;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x100u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x104u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x4cu, st32(s5));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x108u)));
    s6 = s2;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x10cu)));
    s5 = ext_add<PC>(s5, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x110u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x50u, st32(s5));
    s5 = s4;
    s0 = ext_mul<PC>(s0, s5);
    s5 = s2;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.srf(esp + 0x128u));
    s4 = ext_mul<PC>(s4, s1);
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x70u, st32(s3));
    s3 = s0;
    s3 = ext_mul<PC>(s3, ld(e.srf(esp + 0x12cu)));
    s4 = ld(e.srf(esp + 0x130u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x134u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x74u, st32(s3));
    s3 = ld(e.srf(esp + 0x138u));
    s0 = ext_mul<PC>(s0, s3);
    s2 = ext_mul<PC>(s2, ld(e.srf(esp + 0x13cu)));
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x140u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x78u, st32(s0));
L_c4a250:;
    s0 = ld(e.srf(esp + ebx * 4 + 0x48u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a265u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a265u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x80u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + ebx * 4 + 0x224u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a27cu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a27cu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x160u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw64f(esp + 0x2cu, s0);
    s0 = ld(e.srf(esp + ebx * 4 + 0x218u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a297u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a297u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x15cu)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x2cu));
    e.sw64f(esp + 0x2cu, s0);
    s0 = ld(e.srf(esp + ebx * 4 + 0x230u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a2b6u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a2b6u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x164u)));
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x28u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + ebx * 4 + 0x150u)));
    s0 = ext_sub<PC>(ld(e.srf(esp + 0x80u)), s0);
    e.swf(esp + 0x14u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x14u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c4a4d2;
    s1 = ld(e.srf(esp + 0x54u));
    eax = e.sr32(esp + 0x10u);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4a376;
    x0 = X{{e.sr32(esp + 0x14u), 0u, 0u, 0u}};
    e.sw32(esp + 0x16cu, ebx);
    ecx = e.r32(eax);
    edx = e.r32(eax + 0x4u);
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x18u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.sw32(esp + 0x64u, ecx);
    ecx = e.r32(eax + 0x8u);
    e.sw32(esp + 0x68u, edx);
    e.sw32(esp + 0x6cu, ecx);
    if ((cf||zf)) goto L_c4a376;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x64u)));
    e.sw32(esp + 0x1cu, x1.u[0]);
    edx = e.sr32(esp + 0x1cu);
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x68u)));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x6cu)));
    e.sw32(esp + 0x20u, x1.u[0]);
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x24u, x0.u[0]);
    e.sw32(esp + 0x64u, edx);
    edx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x68u, ecx);
    e.sw32(esp + 0x6cu, edx);
L_c4a376:;
    ebx = (u32)(ebx + 0x1u);
    eax = (u32)(eax + 0xcu);
    { u32 A = ebx, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, eax);
    if ((sf!=of)) { e.tick(); goto L_c4a250; }
    ebx = 0u;
    e.sw32(esp + 0x10u, ebx);
L_c4a38f:;
    eax = e.sr32(esp + 0x10u);
    s0 = ld(e.srf(esp + eax * 4 + 0x70u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a3a8u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a3a8u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x80u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + ebx + 0x21cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a3bfu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a3bfu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x154u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw64f(esp + 0x2cu, s0);
    s0 = ld(e.srf(esp + ebx + 0x218u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a3dau); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a3dau, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x150u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x2cu));
    e.sw64f(esp + 0x2cu, s0);
    s0 = ld(e.srf(esp + ebx + 0x220u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a3f9u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a3f9u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x158u)));
    ecx = e.sr32(esp + 0x10u);
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x28u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + ecx * 4 + 0x15cu)));
    s0 = ext_sub<PC>(ld(e.srf(esp + 0x80u)), s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x10u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c4a4d2;
    s1 = ld(e.srf(esp + 0x54u));
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4a4df;
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    edx = ecx + 0x3u;
    e.sw32(esp + 0x16cu, edx);
    eax = e.sr32(esp + ebx + 0x120u);
    edx = e.sr32(esp + ebx + 0x124u);
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x14u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.sw32(esp + 0x64u, eax);
    eax = e.sr32(esp + ebx + 0x128u);
    e.sw32(esp + 0x68u, edx);
    e.sw32(esp + 0x6cu, eax);
    if ((cf||zf)) goto L_c4a4e7;
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x64u)));
    e.sw32(esp + 0x1cu, x1.u[0]);
    edx = e.sr32(esp + 0x1cu);
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x68u)));
    e.sw32(esp + 0x20u, x1.u[0]);
    eax = e.sr32(esp + 0x20u);
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x6cu)));
    e.sw32(esp + 0x24u, x1.u[0]);
    e.sw32(esp + 0x64u, edx);
    edx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x68u, eax);
    e.sw32(esp + 0x6cu, edx);
    goto L_c4a4e7;
L_c4a4d2:;
L_c4a4d4:;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_c4a4df:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
L_c4a4e7:;
    ecx = (u32)(ecx + 0x1u);
    ebx = (u32)(ebx + 0xcu);
    { u32 A = ebx, B = (u32)(0x24u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, ecx);
    if ((sf!=of)) { e.tick(); goto L_c4a38f; }
    s0 = ld(e.srf(esp + 0x54u));
    edx = esp + 0xf4u;
    s0 = ext_add<PC>(s0, e.r64f(0xd7a318u));
    e.sw32(esp + 0x18u, 0x6u);
    e.sw32(esp + 0x14u, edx);
    e.swf(esp + 0x54u, st32(s0));
L_c4a51b:;
    ecx = esp + 0x124u;
    ebx = 0u;
    e.sw32(esp + 0x10u, ecx);
    goto L_c4a530;
L_c4a530:;
    s0 = ld(e.rf(ecx + 0x4u));
    e.swf(esp + 0x80u, st32(s0));
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ecx));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x80u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x3cu));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x44u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_sub<PC>(s5, s4);
    e.swf(esp + 0x48u, st32(s4));
    s4 = ld(e.rf(ecx - 0x4u));
    e.swf(esp + 0x28u, st32(s4));
    s4 = ld(e.rf(edx - 0x4u));
    e.swf(esp + 0x80u, st32(s4));
    s4 = ld(e.srf(esp + 0x28u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0x80u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_sub<PC>(s5, s2);
    { Extended T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x4cu, st32(s4));
    s1 = ext_mul<PC>(s1, s3);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x4cu));
    s3 = s2;
    s4 = ld(e.srf(esp + 0x50u));
    s5 = s4;
    s6 = s3;
    s3 = ext_mul<PC>(s3, s6);
    s6 = s1;
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s1 = ext_add<PC>(s1, s5);
    s5 = s3;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x3cu, st32(s3));
    s3 = ld(e.srf(esp + 0x3cu));
    s4 = ld(e.rf(0xd7a310u));
    { Extended A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c4a8d6;
    s2 = ext_mul<PC>(s2, ld(e.srf(esp + 0x5cu)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s3 = ld(e.srf(esp + 0x5cu));
    s0 = ext_mul<PC>(s0, s3);
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x64u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a60du); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a60du, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x40u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0xf4u)));
    s1 = ld(e.srf(esp + 0x50u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0xf8u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x54u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0xfcu)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a647u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a647u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x150u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.sw64f(esp + 0x84u, s0);
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x100u)));
    s1 = ld(e.srf(esp + 0x50u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x104u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x54u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x108u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a68bu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a68bu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x154u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x84u));
    e.sw64f(esp + 0x84u, s0);
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x10cu)));
    s1 = ld(e.srf(esp + 0x50u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x110u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x54u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x114u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a6d6u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a6d6u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x158u)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x84u));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp + 0x84u, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x130u)));
    s1 = ld(e.srf(esp + 0x134u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x50u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x54u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x138u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a729u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a729u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x160u)));
    e.sw64f(esp + 0x70u, s0);
    s0 = ld(e.srf(esp + 0x48u));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x120u)));
    s1 = ld(e.srf(esp + 0x124u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x4cu)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x128u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x54u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a76au); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a76au, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x15cu)));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x74u));
    e.sw64f(esp + 0x74u, s0);
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x13cu)));
    s1 = ld(e.srf(esp + 0x50u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x140u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.srf(esp + 0x54u));
    s1 = ext_mul<PC>(s1, ld(e.srf(esp + 0x144u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a7afu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a7afu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x164u)));
    s0 = ext_add<PC>(s0, e.sr64f(esp + 0x70u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x80u)));
    s0 = ext_sub<PC>(ld(e.srf(esp + 0x40u)), s0);
    e.swf(esp + 0x40u, st32(s0));
    s0 = 0.0;
    s1 = ld(e.srf(esp + 0x40u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) { e.tick(); goto L_c4a4d4; }
    s0 = ld(e.srf(esp + 0x3cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4a7eeu); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4a7eeu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = ld(e.srf(esp + 0x40u));
    { Extended A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4a8c4;
    s1 = ld(e.srf(esp + 0x48u));
    eax = e.sr32(esp + 0x48u);
    s1 = ext_div<PC>(s1, s0);
    ecx = e.sr32(esp + 0x4cu);
    e.sw32(esp + 0x64u, eax);
    e.sw32(esp + 0x68u, ecx);
    edx = e.sr32(esp + 0x50u);
    e.sw32(esp + 0x6cu, edx);
    x0 = X{{e.sr32(esp + 0x40u), 0u, 0u, 0u}};
    e.sw32(esp + 0x54u, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.sr32(esp + 0x44u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.srf(esp + 0x68u));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x68u, st32(s1));
    s0 = ext_div<PC>(ld(e.srf(esp + 0x6cu)), s0);
    e.swf(esp + 0x6cu, st32(s0));
    if ((cf||zf)) goto L_c4a8ad;
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x64u)));
    e.sw32(esp + 0x1cu, x1.u[0]);
    eax = e.sr32(esp + 0x1cu);
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x68u)));
    e.sw32(esp + 0x20u, x1.u[0]);
    ecx = e.sr32(esp + 0x20u);
    x1 = x0;
    x1.u[0] = bitsf(fbits(x1.u[0]) - fbits(e.sr32(esp + 0x6cu)));
    e.sw32(esp + 0x24u, x1.u[0]);
    edx = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x64u, eax);
    e.sw32(esp + 0x68u, ecx);
    e.sw32(esp + 0x6cu, edx);
L_c4a8ad:;
    eax = e.sr32(esp + 0x18u);
    edx = e.sr32(esp + 0x14u);
    ecx = e.sr32(esp + 0x10u);
    eax = (u32)(eax + ebx);
    e.sw32(esp + 0x16cu, eax);
    goto L_c4a8dc;
L_c4a8c4:;
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    edx = e.sr32(esp + 0x14u);
    ecx = e.sr32(esp + 0x10u);
    goto L_c4a8da;
L_c4a8d6:;
    s0 = s2;
    s0 = s1;
L_c4a8da:;
L_c4a8dc:;
    ebx = (u32)(ebx + 0x1u);
    ecx = (u32)(ecx + 0xcu);
    { u32 A = ebx, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, ecx);
    if ((sf!=of)) { e.tick(); goto L_c4a530; }
    eax = e.sr32(esp + 0x18u);
    eax = (u32)(eax + 0x3u);
    edx = (u32)(edx + 0xcu);
    { u32 A = eax, B = (u32)(0xfu); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, edx);
    e.sw32(esp + 0x18u, eax);
    if ((sf!=of)) { e.tick(); goto L_c4a51b; }
    ecx = e.sr32(esp + 0x16cu);
    { u32 A = ecx, B = (u32)(0x5u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x54u)));
    e.sw32(esp + 0x54u, x0.u[0]);
    if ((zf||sf!=of)) goto L_c4aff3;
    s0 = ld(e.srf(esp + 0x64u));
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    s1 = s0;
    x1 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x108u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x68u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x10cu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x6cu));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x110u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x28u, st32(s5));
    s5 = 0.0;
    s6 = ld(e.srf(esp + 0x28u));
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4a985;
    e.sw32(esp + 0x10u, x1.u[0]);
    goto L_c4a98b;
L_c4a985:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_c4a98b:;
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x158u)));
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    e.swf(esp + 0x70u, st32(s5));
    s5 = s2;
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    e.swf(esp + 0x74u, st32(s4));
    s4 = ld(e.srf(esp + 0x110u));
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x78u, st32(s3));
    s3 = s0;
    s4 = ld(e.srf(esp + 0xfcu));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s2;
    s6 = ld(e.srf(esp + 0x100u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x104u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x28u, st32(s5));
    s5 = 0.0;
    s6 = ld(e.srf(esp + 0x28u));
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4aa02;
    e.sw32(esp + 0x10u, x1.u[0]);
    goto L_c4aa08;
L_c4aa02:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_c4aa08:;
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x154u)));
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x48u, st32(s5));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x4cu, st32(s4));
    s3 = ext_mul<PC>(s3, ld(e.srf(esp + 0x104u)));
    e.swf(esp + 0x50u, st32(s3));
    s3 = s0;
    s4 = ld(e.srf(esp + 0xf0u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s2;
    s6 = ld(e.srf(esp + 0xf4u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0xf8u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x28u, st32(s5));
    s5 = 0.0;
    s6 = ld(e.srf(esp + 0x28u));
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4aa79;
    e.sw32(esp + 0x10u, x1.u[0]);
    goto L_c4aa7f;
L_c4aa79:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_c4aa7f:;
    s6 = ld(e.srf(esp + 0x10u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x150u)));
    e.swf(esp + 0x28u, st32(s6));
    s6 = ld(e.srf(esp + 0x28u));
    s7 = s6;
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    e.swf(esp + 0x1cu, st32(s6));
    s6 = s4;
    s3 = ext_mul<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.swf(esp + 0x20u, st32(s5));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0xf8u)));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x1cu));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x114u)));
    e.swf(esp + 0x58u, st32(s4));
    s4 = ld(e.srf(esp + 0x20u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x118u)));
    e.swf(esp + 0x5cu, st32(s4));
    s4 = ld(e.srf(esp + 0x24u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x11cu)));
    e.swf(esp + 0x60u, st32(s4));
    s4 = ld(e.srf(esp + 0x58u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x1cu, st32(s4));
    s4 = ld(e.srf(esp + 0x5cu));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.srf(esp + 0x60u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x1cu));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x48u, st32(s4));
    s4 = ld(e.srf(esp + 0x20u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0x4cu, st32(s4));
    s4 = ld(e.srf(esp + 0x24u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x50u, st32(s4));
    s4 = s0;
    s5 = ld(e.srf(esp + 0x138u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    s6 = s2;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x13cu)));
    s4 = ext_add<PC>(s4, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x140u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    { Extended A = s5, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4ab5f;
    e.sw32(esp + 0x10u, x1.u[0]);
    goto L_c4ab65;
L_c4ab5f:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_c4ab65:;
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x164u)));
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x80u, st32(s5));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x13cu)));
    e.swf(esp + 0x84u, st32(s5));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x140u)));
    e.swf(esp + 0x88u, st32(s4));
    s4 = s0;
    s5 = ld(e.srf(esp + 0x12cu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    s6 = ld(e.srf(esp + 0x130u));
    s6 = ext_mul<PC>(s6, s2);
    s4 = ext_add<PC>(s4, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x134u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    { Extended A = s5, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4abdc;
    e.sw32(esp + 0x10u, x1.u[0]);
    goto L_c4abe2;
L_c4abdc:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_c4abe2:;
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x160u)));
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x70u, st32(s5));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x130u)));
    e.swf(esp + 0x74u, st32(s5));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x134u)));
    e.swf(esp + 0x78u, st32(s4));
    s4 = ld(e.srf(esp + 0x120u));
    s5 = s4;
    s0 = ext_mul<PC>(s0, s5);
    s5 = ld(e.srf(esp + 0x124u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s5);
    s5 = ld(e.srf(esp + 0x128u));
    s6 = s5;
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    e.swf(esp + 0x28u, st32(s4));
    s4 = ld(e.srf(esp + 0x28u));
    { Extended A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4ac58;
    e.sw32(esp + 0x10u, x1.u[0]);
    goto L_c4ac5e;
L_c4ac58:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_c4ac5e:;
    s3 = ld(e.srf(esp + 0x10u));
    eax = ecx - 0x6u;
    s3 = ext_mul<PC>(s3, ld(e.srf(esp + 0x15cu)));
    edx = (u32)((i32)eax >> 31);
    ecx = 0x3u;
    if (!idiv32(eax, edx, ecx)) return e.trap(0xc4ac72u);
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x1cu, st32(s3));
    s3 = s1;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s2));
    s0 = ext_mul<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x144u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x148u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x14cu));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x24u, st32(s0));
    eax = eax + eax * 2;
    s0 = ld(e.srf(esp + 0x1cu));
    ecx = e.sr32(esp + eax * 4 + 0xf0u);
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x80u)));
    eax = esp + eax * 4 + 0xf0u;
    e.sw32(esp + 0x28u, ecx);
    ecx = e.r32(eax + 0x4u);
    e.swf(esp + 0x70u, st32(s0));
    eax = e.r32(eax + 0x8u);
    s0 = ld(e.srf(esp + 0x20u));
    e.sw32(esp + 0x30u, eax);
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x84u)));
    eax = edx + edx * 2;
    edx = e.sr32(esp + eax * 4 + 0x124u);
    eax = esp + eax * 4 + 0x120u;
    e.swf(esp + 0x74u, st32(s0));
    e.sw32(esp + 0x2cu, ecx);
    s0 = ld(e.srf(esp + 0x24u));
    ecx = e.r32(eax);
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x88u)));
    eax = e.r32(eax + 0x8u);
    e.sw32(esp + 0x20u, edx);
    e.sw32(esp + 0x1cu, ecx);
    e.swf(esp + 0x78u, st32(s0));
    e.sw32(esp + 0x24u, eax);
    s0 = ld(e.srf(esp + 0x70u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x74u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x30u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x24u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x80u, st32(s5));
    s5 = s0;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x5cu)));
    s6 = ld(e.srf(esp + 0x58u));
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_add<PC>(s5, s6);
    s6 = s4;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x60u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x10u, st32(s5));
    s5 = s2;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x5cu)));
    s6 = ld(e.srf(esp + 0x58u));
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x24u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x60u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x28u));
    s5 = -s5;
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0x80u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, s6);
    s7 = 1.0;
    s6 = ext_sub<PC>(s7, s6);
    e.swf(esp + 0x40u, st32(s6));
    s6 = ld(e.srf(esp + 0x40u));
    s7 = e.r64f(0xd7a268u);
    { Extended A = s7, B = s6; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4ae28;
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x10u, x0.u[0]);
    goto L_c4ae56;
L_c4ae28:;
    s6 = ld(e.srf(esp + 0x40u));
    s7 = 1.0;
    s6 = ext_div<PC>(s7, s6);
    e.swf(esp + 0x40u, st32(s6));
    s6 = ld(e.srf(esp + 0x14u));
    s6 = ext_mul<PC>(s6, s5);
    s6 = ext_add<PC>(s6, ld(e.srf(esp + 0x10u)));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x18u, st32(s6));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x10u)));
    s5 = ext_add<PC>(s5, ld(e.srf(esp + 0x14u)));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x40u)));
    e.swf(esp + 0x10u, st32(s5));
L_c4ae56:;
    s5 = ld(e.srf(esp + 0x18u));
    eax = e.sr32(ebp + 0x8u);
    s6 = s5;
    ecx = e.sr32(esp + 0x64u);
    s1 = ext_mul<PC>(s1, s6);
    edx = e.sr32(esp + 0x68u);
    { Extended T = s5; s5 = s1; s1 = T; }
    e.w32(eax, 0x1u);
    e.w32(eax + 0x1cu, ecx);
    e.swf(esp + 0x58u, st32(s5));
    ecx = e.sr32(esp + 0x6cu);
    s5 = s1;
    e.w32(eax + 0x20u, edx);
    s0 = ext_mul<PC>(s0, s5);
    e.w32(eax + 0x24u, ecx);
    { Extended T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x5cu, st32(s4));
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x60u, st32(s2));
    s2 = ld(e.srf(esp + 0x48u));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x58u)));
    e.swf(esp + 0x48u, st32(s2));
    s2 = ld(e.srf(esp + 0x5cu));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x4cu, st32(s2));
    s2 = ld(e.srf(esp + 0x60u));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x50u, st32(s2));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x58u, st32(s2));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x5cu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x58u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x78u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x48u));
    s0 = ext_sub<PC>(s0, ld(e.rf(esi + 0x24u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x4cu));
    s0 = ext_sub<PC>(s0, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    s0 = ext_sub<PC>(s0, ld(e.rf(esi + 0x2cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(esi));
    s1 = ld(e.srf(esp + 0x1cu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.rf(esi + 0x4u));
    s3 = ld(e.srf(esp + 0x20u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(esi + 0x8u)));
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.wf(eax + 0x4u, st32(s3));
    s3 = ld(e.rf(esi + 0x10u));
    s3 = ext_mul<PC>(s3, s0);
    s4 = ld(e.rf(esi + 0xcu));
    s4 = ext_mul<PC>(s4, s1);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(esi + 0x14u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    e.wf(eax + 0x8u, st32(s3));
    s3 = ld(e.rf(esi + 0x1cu));
    s0 = ext_mul<PC>(s0, s3);
    s3 = ld(e.rf(esi + 0x18u));
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(esi + 0x20u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.wf(eax + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    s0 = ext_sub<PC>(s0, ld(e.rf(edi + 0x24u)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x74u));
    s0 = ext_sub<PC>(s0, ld(e.rf(edi + 0x28u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x78u));
    s0 = ext_sub<PC>(s0, ld(e.rf(edi + 0x2cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x4u)));
    s2 = ld(e.rf(edi));
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(edi + 0x8u)));
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.wf(eax + 0x10u, st32(s3));
    s3 = ld(e.rf(edi + 0x10u));
    s3 = ext_mul<PC>(s3, s0);
    s4 = ld(e.rf(edi + 0xcu));
    s4 = ext_mul<PC>(s4, s1);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(edi + 0x14u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    e.wf(eax + 0x14u, st32(s3));
    s3 = ld(e.rf(edi + 0x1cu));
    s0 = ext_mul<PC>(s0, s3);
    s3 = ld(e.rf(edi + 0x18u));
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(edi + 0x20u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.wf(eax + 0x18u, st32(s0));
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
L_c4aff3:;
    { u32 A = ecx, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    s0 = ld(e.srf(esp + 0x54u));
    s0 = ext_add<PC>(s0, e.r64f(0xd7a318u));
    e.swf(esp + 0x54u, st32(s0));
    if ((sf==of)) goto L_c4b012;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
    eax = 0u;
    goto L_c4b029;
L_c4b012:;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    ecx = (u32)(ecx - 0x3u);
    eax = 0x1u;
    e.sw32(esp + 0x16cu, ecx);
L_c4b029:;
    x1 = X{{e.sr32(esp + 0x54u), 0u, 0u, 0u}};
    s0 = ld(e.srf(esp + 0x68u));
    e.sw32(esp + 0x20cu, eax);
    s1 = s0;
    edx = eax + eax * 2;
    eax = eax + eax * 2;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    ecx = eax;
    e.sw32(esp + 0x1f8u, x1.u[0]);
    e.sw32(esp + 0x208u, x0.u[0]);
    { u32 A = edx; u32 R = A << 4; edx = R; }
    eax = esp + 0x15cu;
    eax = (u32)(eax - ecx);
    ecx = e.sr32(esp + 0x6cu);
    e.sw32(esp + 0x204u, ecx);
    ebx = esp + 0x120u;
    ebx = (u32)(ebx - edx);
    edx = e.sr32(esp + 0x64u);
    e.sw32(esp + 0x1fcu, edx);
    e.sw32(esp + 0x18u, eax);
    eax = e.sr32(esp + 0x68u);
    e.sw32(esp + 0x200u, eax);
    edx = e.r32(ebx + 0x24u);
    e.sw32(esp + 0x170u, edx);
    eax = e.r32(ebx + 0x28u);
    e.sw32(esp + 0x174u, eax);
    ecx = e.r32(ebx + 0x2cu);
    e.sw32(esp + 0x178u, ecx);
    s1 = ext_mul<PC>(s1, ld(e.rf(ebx + 0x4u)));
    s2 = ld(e.rf(ebx));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s3 = ld(e.srf(esp + 0x68u));
    e.sw32(esp + 0x40u, x0.u[0]);
    s4 = s3;
    e.sw32(esp + 0x18u, 0x0u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(ebx + 0x8u));
    s4 = ld(e.srf(esp + 0x70u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x5cu, st32(s3));
    s3 = ld(e.rf(ebx + 0x10u));
    s3 = ext_mul<PC>(s3, s0);
    s4 = s1;
    s4 = ext_mul<PC>(s4, ld(e.rf(ebx + 0xcu)));
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(ebx + 0x14u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x60u, st32(s3));
    s3 = ld(e.rf(ebx + 0x1cu));
    s0 = ext_mul<PC>(s0, s3);
    s3 = ld(e.rf(ebx + 0x18u));
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ebx + 0x20u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b121u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4b121u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x10u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x60u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b132u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4b132u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.srf(esp + 0x44u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4b158;
    x0 = X{{e.sr32(esp + 0x44u), 0u, 0u, 0u}};
    e.sw32(esp + 0x10u, x0.u[0]);
    e.sw32(esp + 0x14u, 0x1u);
L_c4b158:;
    s0 = ld(e.srf(esp + 0x60u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b165u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4b165u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s1 = ld(e.srf(esp + 0x10u));
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4b179;
    e.sw32(esp + 0x14u, 0x2u);
L_c4b179:;
    eax = e.sr32(esp + 0x14u);
    { u32 A = eax, B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    ecx = 0xcu;
    edi = esp + 0x90u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    esi = e.sr32(ebp + 0x18u);
    ecx = 0xcu;
    edi = esp + 0xc0u;
    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));
    if (zf) goto L_c4b405;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c4b2de;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_c4b536;
    eax = e.sr32(esp + 0x18u);
    s0 = ld(e.rf(eax));
    x0 = X{{e.sr32(esp + 0x60u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ebx));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x64u, st32(s1));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(ebx + 0x4u)));
    e.swf(esp + 0x68u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ebx + 0xcu));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(ebx + 0x10u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x14u)));
    e.swf(esp + 0x50u, st32(s0));
    if ((cf||zf)) goto L_c4b222;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_c4b22a;
L_c4b222:;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
L_c4b22a:;
    s0 = ld(e.rf(eax + 0x8u));
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    { u32 V = 0x2u; esp -= 4; e.sw32(esp, V); }
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(ebx + 0x18u));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(ebx + 0x1cu));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x20u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x174u)));
    e.swf(esp + 0x174u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x178u)));
    e.swf(esp + 0x178u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x17cu)));
    goto L_c4b523;
L_c4b2de:;
    eax = e.sr32(esp + 0x18u);
    s0 = ld(e.rf(eax + 0x8u));
    x0 = X{{e.sr32(esp + 0x5cu), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ebx + 0x18u));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.rf(ebx + 0x1cu));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x68u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x20u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ebx));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(ebx + 0x4u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x50u, st32(s0));
    if ((cf||zf)) goto L_c4b349;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_c4b351;
L_c4b349:;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
L_c4b351:;
    s0 = ld(e.rf(eax + 0x4u));
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x3cu)));
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(ebx + 0xcu));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(ebx + 0x10u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x14u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x174u)));
    e.swf(esp + 0x174u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x178u)));
    e.swf(esp + 0x178u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x17cu)));
    goto L_c4b523;
L_c4b405:;
    eax = e.sr32(esp + 0x18u);
    s0 = ld(e.rf(eax + 0x8u));
    x0 = X{{e.sr32(esp + 0x58u), 0u, 0u, 0u}};
    { float A = fbits(x0.u[0]), B = fbits(e.r32(0xd7a218u)); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(ebx + 0x18u));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x64u, st32(s1));
    s1 = ld(e.rf(ebx + 0x1cu));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x68u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x20u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(ebx + 0xcu)));
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(ebx + 0x10u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x14u)));
    e.swf(esp + 0x50u, st32(s0));
    if ((cf||zf)) goto L_c4b46e;
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    goto L_c4b476;
L_c4b46e:;
    x0 = X{{e.r32(0xd7a260u), 0u, 0u, 0u}};
L_c4b476:;
    s0 = ld(e.srf(esp + 0x3cu));
    e.sw32(esp + 0x10u, x0.u[0]);
    s0 = ext_mul<PC>(s0, ld(e.rf(eax)));
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(ebx));
    s1 = ld(e.srf(esp + 0x2cu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(ebx + 0x4u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x24u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0x5cu));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x68u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x60u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x64u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x174u)));
    e.swf(esp + 0x174u, st32(s0));
    s0 = ld(e.srf(esp + 0x178u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x178u, st32(s0));
    s0 = ld(e.srf(esp + 0x17cu));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x28u)));
L_c4b523:;
    esi = esp + 0x94u;
    e.swf(esp + 0x17cu, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4b536u); CallRet r = e.callx(0xc49230u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4b536u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_BoxBox_BuildFaceContacts_00C49230
L_c4b536:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 24u); return CallRet{eax, 0.0, edx};
}

// 0xc3cc30 DYN_GeneralConvex_ReduceSimplex_00C3CC30: 2297 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c3cc30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.r32(esi + 0x1b8u);
    eax = (u32)(eax + 0xffffffffu);
    esp = (u32)(esp - 0x64u);
    { u32 A = eax, B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if (!(cf||zf)) goto L_c3f171;
    switch (e.r32(eax * 4 + 0xc3f178u)) { case 0xc3cc4cu: goto L_c3cc4c; case 0xc3cc7cu: goto L_c3cc7c; case 0xc3cdf6u: goto L_c3cdf6; case 0xc3d5d6u: goto L_c3d5d6; default: return e.trap(0xc3cc45u); }
L_c3cc4c:;
    s0 = e.r64f(esi + 0x98u);
    s0 = -s0;
    s1 = e.r64f(esi + 0xa0u);
    s1 = -s1;
    s2 = e.r64f(esi + 0xa8u);
    s2 = -s2;
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(esi + 0x80u, s2);
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3cc7c:;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xb0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xc0u));
    s3 = e.r64f(esi + 0xb8u);
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.r64f(esi + 0xb0u);
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0xc0u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = e.r64f(esi + 0xb0u);
    if (cf) goto L_c3cd70;
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xb8u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xc0u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0x110u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x118u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x120u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x170u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x178u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x180u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x98u);
    s0 = -s0;
    s1 = e.r64f(esi + 0xa0u);
    s1 = -s1;
    s2 = e.r64f(esi + 0xa8u);
    s2 = -s2;
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(esi + 0x80u, s2);
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x1u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3cd70:;
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s4 = ext_mul<PC>(s4, s1);
    s5 = s0;
    s5 = ext_mul<PC>(s5, s0);
    s4 = ext_add<PC>(s4, s5);
    s5 = s2;
    s5 = ext_mul<PC>(s5, s2);
    s4 = ext_add<PC>(s4, s5);
    s3 = ext_div<PC>(s3, s4);
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    s1 = ext_mul<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x98u));
    { Extended T = s2; s2 = s1; s1 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3cdf6:;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xc8u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xd0u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xd8u));
    s3 = e.r64f(esi + 0xd0u);
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.r64f(esi + 0xc8u);
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0xd8u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c3cf32;
    s1 = e.r64f(esi + 0xb0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xc8u));
    s2 = e.r64f(esi + 0xb8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xd0u));
    s3 = e.r64f(esi + 0xc0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xd8u));
    s4 = e.r64f(esi + 0xd0u);
    s2 = ext_mul<PC>(s2, s4);
    s4 = e.r64f(esi + 0xc8u);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xd8u));
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c3cf32;
    s0 = e.r64f(esi + 0xc8u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xd0u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xd8u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0x128u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x130u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x138u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x188u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x190u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x198u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x98u);
    s0 = -s0;
    s1 = e.r64f(esi + 0xa0u);
    s1 = -s1;
    s2 = e.r64f(esi + 0xa8u);
    s2 = -s2;
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(esi + 0x80u, s2);
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x1u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3cf32:;
    s1 = e.r64f(esi + 0xc8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x98u));
    s2 = e.r64f(esi + 0xd0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.r64f(esi + 0xd8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xa8u));
    s4 = e.r64f(esi + 0xa0u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0x98u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xa8u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c3d21c;
    s1 = e.r64f(esi + 0x98u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xc8u));
    s2 = e.r64f(esi + 0xa0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xd0u));
    s3 = e.r64f(esi + 0xa8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xd8u));
    s4 = e.r64f(esi + 0xd0u);
    s2 = ext_mul<PC>(s2, s4);
    s4 = e.r64f(esi + 0xc8u);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xd8u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c3d21c;
    s1 = e.r64f(esi + 0xb0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x98u));
    s2 = e.r64f(esi + 0xb8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.r64f(esi + 0xc0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xa8u));
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x28u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x28u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(esi + 0xc8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    s4 = e.r64f(esi + 0xd0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    s5 = e.r64f(esi + 0xd8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x18u, s6);
    s6 = e.sr64f(esp);
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_sub<PC>(s2, s3);
    s3 = e.r64f(esi + 0xa0u);
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.sr64f(esp + 0x18u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0x98u));
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xa8u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c3d21c;
    s0 = e.r64f(esi + 0x98u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xa0u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xa8u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xc8u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xd0u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xd8u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0xf8u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x100u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x108u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x158u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x160u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x168u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x128u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x130u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x138u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x188u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x190u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x198u);
    e.w64f(esi + 0x180u, s0);
    e.w32(esi + 0x1b8u, 0x2u);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s4 = ext_mul<PC>(s4, s1);
    s5 = s0;
    s5 = ext_mul<PC>(s5, s0);
    s4 = ext_add<PC>(s4, s5);
    s5 = s2;
    s5 = ext_mul<PC>(s5, s2);
    s4 = ext_add<PC>(s4, s5);
    s3 = ext_div<PC>(s3, s4);
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x98u));
    { Extended T = s2; s2 = s1; s1 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3d21c:;
    s1 = e.r64f(esi + 0xc8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb0u));
    s2 = e.r64f(esi + 0xd0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xb8u));
    s3 = e.r64f(esi + 0xd8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xc0u));
    s4 = e.r64f(esi + 0xb8u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xb0u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xc0u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c3d504;
    s1 = e.r64f(esi + 0xb0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xc8u));
    s2 = e.r64f(esi + 0xb8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xd0u));
    s3 = e.r64f(esi + 0xc0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xd8u));
    s4 = e.r64f(esi + 0xd0u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xc8u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xd8u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c3d504;
    s1 = e.r64f(esi + 0x98u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb0u));
    s2 = e.r64f(esi + 0xa0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xb8u));
    s3 = e.r64f(esi + 0xa8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xc0u));
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x28u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x28u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(esi + 0xc8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xb0u));
    s4 = e.r64f(esi + 0xd0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb8u));
    s5 = e.r64f(esi + 0xd8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xc0u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x18u, s6);
    s6 = e.sr64f(esp);
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_sub<PC>(s2, s3);
    s3 = e.r64f(esi + 0xb8u);
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.r64f(esi + 0xb0u);
    s3 = ext_mul<PC>(s3, e.sr64f(esp + 0x18u));
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xc0u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c3d506;
    s0 = e.r64f(esi + 0xb0u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xb8u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xc0u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xc8u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xd0u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xd8u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0x110u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x118u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x120u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x170u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x178u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x180u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x128u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x130u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x138u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x188u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x190u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x198u);
    e.w64f(esi + 0x180u, s0);
    e.w32(esi + 0x1b8u, 0x2u);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s4 = ext_mul<PC>(s4, s1);
    s5 = s0;
    s5 = ext_mul<PC>(s5, s0);
    s4 = ext_add<PC>(s4, s5);
    s5 = s2;
    s5 = ext_mul<PC>(s5, s2);
    s4 = ext_add<PC>(s4, s5);
    s3 = ext_div<PC>(s3, s4);
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x98u));
    { Extended T = s2; s2 = s1; s1 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3d504:;
L_c3d506:;
    s0 = e.r64f(esi + 0xb0u);
    ecx = esp;
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    edx = esp + 0x18u;
    eax = esp + 0x48u;
    e.sw64f(esp, s0);
    s0 = e.r64f(esi + 0xb8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x8u, s0);
    s0 = e.r64f(esi + 0xc0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x10u, s0);
    s0 = e.r64f(esi + 0xc8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x18u, s0);
    s0 = e.r64f(esi + 0xd0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0xd8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x28u, s0);
    { e.retslot(esp - 4, 0xc3d575u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc3d575u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    ecx = eax;
    s0 = e.r64f(ecx);
    eax = esi + 0x80u;
    e.w64f(eax, s0);
    esp = (u32)(esp - 0x8u);
    s0 = e.r64f(ecx + 0x8u);
    e.w64f(eax + 0x8u, s0);
    s0 = e.r64f(ecx + 0x10u);
    e.w64f(eax + 0x10u, s0);
    s0 = e.r64f(eax + 0x8u);
    s1 = e.r64f(eax);
    s2 = e.r64f(eax + 0x10u);
    s3 = e.r64f(eax + 0x8u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xa0u));
    s4 = e.r64f(eax);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(eax + 0x10u);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0xa8u));
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s2 = ext_mul<PC>(s2, s2);
    s0 = ext_add<PC>(s0, s2);
    s0 = ext_div<PC>(s1, s0);
    s0 = -s0;
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc3d5d2u); CallRet r = e.callx(0x401cd0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc3d5d2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vec3d_ScaleInPlace
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3d5d6:;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xe0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xe8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xf0u));
    s3 = e.r64f(esi + 0xe8u);
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xe0u));
    s1 = ext_add<PC>(s1, s2);
    s2 = e.r64f(esi + 0xf0u);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c3d75a;
    s1 = e.r64f(esi + 0xb0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xe0u));
    s2 = e.r64f(esi + 0xb8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xe8u));
    s3 = e.r64f(esi + 0xc0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xf0u));
    s4 = e.r64f(esi + 0xe8u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xe0u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xf0u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c3d75a;
    s1 = e.r64f(esi + 0xc8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xe0u));
    s2 = e.r64f(esi + 0xd0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xe8u));
    s3 = e.r64f(esi + 0xd8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xf0u));
    s4 = e.r64f(esi + 0xe8u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xe0u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xf0u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    if (cf) goto L_c3d75a;
    s0 = e.r64f(esi + 0xe0u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xe8u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xf0u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0x140u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x148u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x150u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x1a0u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x1a8u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x1b0u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x98u);
    s0 = -s0;
    s1 = e.r64f(esi + 0xa0u);
    s1 = -s1;
    s2 = e.r64f(esi + 0xa8u);
    s2 = -s2;
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(esi + 0x80u, s2);
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x1u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3d75a:;
    s1 = e.r64f(esi + 0xb0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x98u));
    s2 = e.r64f(esi + 0xb8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.r64f(esi + 0xc0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xa8u));
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x28u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x28u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x8u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x10u, s1);
    s1 = e.r64f(esi + 0xe0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x98u));
    s2 = e.r64f(esi + 0xe8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.r64f(esi + 0xf0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xa8u));
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x40u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x18u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x40u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(esi + 0xe0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    s4 = e.r64f(esi + 0xe8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    s5 = e.r64f(esi + 0xf0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    s6 = e.r64f(esi + 0xa0u);
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0x98u));
    s4 = ext_add<PC>(s4, s5);
    s5 = e.r64f(esi + 0xa8u);
    s3 = ext_mul<PC>(s3, s5);
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s3;
    if (cf) goto L_c3db33;
    s3 = e.r64f(esi + 0x98u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xe0u));
    s4 = e.r64f(esi + 0xa0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xe8u));
    s5 = e.r64f(esi + 0xa8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xf0u));
    s6 = e.r64f(esi + 0xe8u);
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0xe0u));
    s4 = ext_add<PC>(s4, s5);
    s5 = e.r64f(esi + 0xf0u);
    s3 = ext_mul<PC>(s3, s5);
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s3;
    if (cf) goto L_c3db33;
    s3 = e.r64f(esi + 0xe0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    s4 = e.r64f(esi + 0xe8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    s5 = e.r64f(esi + 0xf0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x40u, s5);
    s6 = s4;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x10u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x8u));
    s5 = ext_sub<PC>(s5, s6);
    e.sw64f(esp + 0x48u, s5);
    s5 = e.sr64f(esp);
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x40u));
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x10u));
    s5 = ext_sub<PC>(s5, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x8u));
    s6 = e.sr64f(esp);
    s4 = ext_mul<PC>(s4, s6);
    s4 = ext_sub<PC>(s5, s4);
    s5 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s5);
    s5 = e.sr64f(esp + 0x48u);
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s5);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0xa8u));
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    { Extended A = s3, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s3;
    if (cf) goto L_c3db33;
    s3 = e.r64f(esi + 0xe0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    s4 = e.r64f(esi + 0xe8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    s5 = e.r64f(esi + 0xf0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, s2);
    s7 = s4;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    s7 = s3;
    s1 = ext_mul<PC>(s1, s7);
    s7 = e.sr64f(esp + 0x18u);
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s1; s1 = T; }
    s5 = ext_sub<PC>(s6, s5);
    s6 = e.sr64f(esp + 0x18u);
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s2 = ext_sub<PC>(s4, s2);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xa0u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0x98u));
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xa8u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c3db37;
    s0 = e.r64f(esi + 0x98u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xa0u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xa8u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xe0u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xe8u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xf0u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0xf8u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x100u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x108u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x140u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x148u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x150u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x158u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x160u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x168u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x1a0u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x1a8u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x1b0u);
    e.w64f(esi + 0x180u, s0);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s4 = ext_mul<PC>(s4, s1);
    s5 = s0;
    s5 = ext_mul<PC>(s5, s0);
    s4 = ext_add<PC>(s4, s5);
    s5 = s2;
    s5 = ext_mul<PC>(s5, s2);
    s4 = ext_add<PC>(s4, s5);
    s3 = ext_div<PC>(s3, s4);
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x98u));
    { Extended T = s2; s2 = s1; s1 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x2u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3db33:;
    s1 = s2;
L_c3db37:;
    s1 = e.r64f(esi + 0x98u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb0u));
    s2 = e.r64f(esi + 0xa0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xb8u));
    s3 = e.r64f(esi + 0xa8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xc0u));
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp, s6);
    s6 = e.sr64f(esp + 0x58u);
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s3; s3 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x8u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x10u, s1);
    s1 = e.r64f(esi + 0xe0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb0u));
    s2 = e.r64f(esi + 0xe8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xb8u));
    s3 = e.r64f(esi + 0xf0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xc0u));
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x58u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    s7 = e.r64f(esi + 0xb8u);
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.r64f(esi + 0xb0u);
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0xc0u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (cf) goto L_c3df0e;
    s4 = e.r64f(esi + 0xb0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xe0u));
    s5 = e.r64f(esi + 0xb8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xe8u));
    s6 = e.r64f(esi + 0xc0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xf0u));
    s7 = e.r64f(esi + 0xe8u);
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, e.r64f(esi + 0xe0u));
    s5 = ext_add<PC>(s5, s6);
    s6 = e.r64f(esi + 0xf0u);
    s4 = ext_mul<PC>(s4, s6);
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (cf) goto L_c3df0e;
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    e.sw64f(esp + 0x20u, s5);
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x28u, s6);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x10u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x8u));
    s5 = ext_sub<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x28u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp));
    s7 = e.sr64f(esp + 0x10u);
    s7 = ext_mul<PC>(s7, s4);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x50u, s6);
    s6 = e.sr64f(esp + 0x8u);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x20u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp));
    s4 = ext_sub<PC>(s4, s6);
    s6 = e.r64f(esi + 0xb8u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x50u));
    s7 = e.r64f(esi + 0xb0u);
    s5 = ext_mul<PC>(s5, s7);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.r64f(esi + 0xc0u);
    s4 = ext_mul<PC>(s4, s6);
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (cf) goto L_c3df0e;
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x58u, s6);
    s6 = ext_mul<PC>(s6, s3);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s1; s1 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s7 = e.sr64f(esp + 0x58u);
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s5);
    s2 = ext_sub<PC>(s2, s4);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xb8u));
    s4 = e.r64f(esi + 0xb0u);
    s1 = ext_mul<PC>(s1, s4);
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xc0u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c3df14;
    s0 = e.r64f(esi + 0xb0u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xb8u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xc0u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xe0u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xe8u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xf0u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0x110u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x118u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x120u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x140u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x148u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x150u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x170u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x178u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x180u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x1a0u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x1a8u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x1b0u);
    e.w64f(esi + 0x180u, s0);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s4 = ext_mul<PC>(s4, s1);
    s5 = s0;
    s5 = ext_mul<PC>(s5, s0);
    s4 = ext_add<PC>(s4, s5);
    s5 = s2;
    s5 = ext_mul<PC>(s5, s2);
    s4 = ext_add<PC>(s4, s5);
    s3 = ext_div<PC>(s3, s4);
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    s1 = ext_mul<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x98u));
    { Extended T = s2; s2 = s1; s1 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x2u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3df0e:;
    s1 = s3;
L_c3df14:;
    s1 = e.r64f(esi + 0x98u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xc8u));
    s2 = e.r64f(esi + 0xa0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xd0u));
    s3 = e.r64f(esi + 0xa8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xd8u));
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xc8u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xd0u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp, s6);
    s6 = e.sr64f(esp + 0x58u);
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s3; s3 = T; }
    s6 = ext_mul<PC>(s6, s4);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.sw64f(esp + 0x8u, s5);
    s2 = ext_mul<PC>(s2, s4);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_sub<PC>(s2, s1);
    e.sw64f(esp + 0x10u, s1);
    s1 = e.r64f(esi + 0xe0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xc8u));
    s2 = e.r64f(esi + 0xe8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xd0u));
    s3 = e.r64f(esi + 0xf0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xd8u));
    s4 = e.r64f(esi + 0xb0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xc8u));
    s5 = e.r64f(esi + 0xb8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xd0u));
    s6 = e.r64f(esi + 0xc0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x58u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xc8u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xd0u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xd8u));
    s7 = e.r64f(esi + 0xd0u);
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, e.r64f(esi + 0xc8u));
    s5 = ext_add<PC>(s5, s6);
    s6 = e.r64f(esi + 0xd8u);
    s4 = ext_mul<PC>(s4, s6);
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (cf) goto L_c3e2f3;
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xe0u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xe8u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xf0u));
    s7 = e.r64f(esi + 0xe8u);
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.r64f(esi + 0xe0u);
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0xf0u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (cf) goto L_c3e2f3;
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xc8u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xd0u));
    e.sw64f(esp + 0x20u, s5);
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x28u, s6);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x10u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x8u));
    s5 = ext_sub<PC>(s5, s6);
    e.sw64f(esp + 0x48u, s5);
    s5 = e.sr64f(esp + 0x28u);
    s5 = ext_mul<PC>(s5, e.sr64f(esp));
    s6 = s4;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x10u));
    s5 = ext_sub<PC>(s5, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x8u));
    s6 = e.sr64f(esp + 0x20u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp));
    s5 = ext_sub<PC>(s5, s6);
    s6 = e.r64f(esi + 0xd0u);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.r64f(esi + 0xc8u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x48u));
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0xd8u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (cf) goto L_c3e2f3;
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xc8u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xd0u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x58u, s6);
    s6 = ext_mul<PC>(s6, s3);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    s7 = s4;
    s1 = ext_mul<PC>(s1, s7);
    s7 = e.sr64f(esp + 0x58u);
    s7 = ext_mul<PC>(s7, s2);
    s1 = ext_sub<PC>(s1, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_sub<PC>(s4, s3);
    s4 = e.r64f(esi + 0xd0u);
    s1 = ext_mul<PC>(s1, s4);
    s4 = e.r64f(esi + 0xc8u);
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xd8u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (cf) goto L_c3e2f9;
    s0 = e.r64f(esi + 0xc8u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xd0u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xd8u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xe0u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xe8u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xf0u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0x128u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x130u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x138u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x140u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x148u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x150u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x188u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x190u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x198u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x1a0u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x1a8u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x1b0u);
    e.w64f(esi + 0x180u, s0);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s0;
    s4 = ext_mul<PC>(s4, s0);
    s5 = s1;
    s5 = ext_mul<PC>(s5, s1);
    s4 = ext_add<PC>(s4, s5);
    s5 = s2;
    s5 = ext_mul<PC>(s5, s2);
    s4 = ext_add<PC>(s4, s5);
    s3 = ext_div<PC>(s3, s4);
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x98u));
    { Extended T = s2; s2 = s1; s1 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x2u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3e2f3:;
    s1 = s3;
L_c3e2f9:;
    s1 = e.r64f(esi + 0xe0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x98u));
    s2 = e.r64f(esi + 0xe8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.r64f(esi + 0xf0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xa8u));
    s4 = e.r64f(esi + 0xb0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xb8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x50u, s5);
    s6 = e.r64f(esi + 0xc0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s4 = ext_mul<PC>(s4, e.sr64f(esp + 0x50u));
    s2 = ext_sub<PC>(s2, s4);
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x58u, s6);
    s6 = e.r64f(esi + 0xa0u);
    s6 = ext_mul<PC>(s6, s3);
    s7 = s1;
    s7 = ext_mul<PC>(s7, e.r64f(esi + 0x98u));
    s6 = ext_add<PC>(s6, s7);
    s7 = e.r64f(esi + 0xa8u);
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_add<PC>(s6, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x58u);
    s6 = ext_mul<PC>(s6, s2);
    s5 = ext_add<PC>(s5, s6);
    s4 = ext_mul<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3e7d9;
    s4 = e.r64f(esi + 0xb0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xb8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    s6 = e.r64f(esi + 0xc0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s3);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x30u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x58u));
    s7 = s4;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    s5 = ext_sub<PC>(s6, s5);
    s6 = e.r64f(esi + 0xa0u);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x30u);
    s6 = ext_mul<PC>(s6, e.r64f(esi + 0x98u));
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0xa8u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3e7d9;
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xe0u));
    s5 = e.r64f(esi + 0xa0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xe8u));
    s6 = e.r64f(esi + 0xa8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xf0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s3);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x30u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x58u));
    s7 = s4;
    s2 = ext_mul<PC>(s2, s7);
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_mul<PC>(s3, s5);
    s1 = ext_mul<PC>(s1, s4);
    s1 = ext_sub<PC>(s3, s1);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.r64f(esi + 0x98u);
    s3 = ext_mul<PC>(s3, e.sr64f(esp + 0x30u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xa8u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c3e7df;
    s1 = e.r64f(esi + 0x98u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb0u));
    s2 = e.r64f(esi + 0xa0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xb8u));
    s3 = e.r64f(esi + 0xa8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xc0u));
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x30u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x58u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(esi + 0xe0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xb0u));
    s4 = e.r64f(esi + 0xe8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb8u));
    s5 = e.r64f(esi + 0xf0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xc0u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x48u, s6);
    s6 = e.sr64f(esp + 0x30u);
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_sub<PC>(s2, s3);
    s3 = e.r64f(esi + 0xb8u);
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.sr64f(esp + 0x48u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xb0u));
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xc0u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c3e7df;
    s0 = e.r64f(esi + 0x98u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xa0u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xa8u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xb0u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xb8u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xc0u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0xe0u);
    e.w64f(esi + 0xc8u, s0);
    s0 = e.r64f(esi + 0xe8u);
    e.w64f(esi + 0xd0u, s0);
    s0 = e.r64f(esi + 0xf0u);
    e.w64f(esi + 0xd8u, s0);
    s0 = e.r64f(esi + 0xf8u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x100u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x108u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x110u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x118u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x120u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x140u);
    e.w64f(esi + 0x128u, s0);
    s0 = e.r64f(esi + 0x148u);
    e.w64f(esi + 0x130u, s0);
    s0 = e.r64f(esi + 0x150u);
    e.w64f(esi + 0x138u, s0);
    s0 = e.r64f(esi + 0x158u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x160u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x168u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x170u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x178u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x180u);
    e.w64f(esi + 0x180u, s0);
    s0 = e.r64f(esi + 0x1a0u);
    e.w64f(esi + 0x188u, s0);
    s0 = e.r64f(esi + 0x1a8u);
    e.w64f(esi + 0x190u, s0);
    s0 = e.r64f(esi + 0x1b0u);
    e.w64f(esi + 0x198u, s0);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xc8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    s4 = e.r64f(esi + 0xd0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    s5 = e.r64f(esi + 0xd8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s2);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    s7 = s0;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s2 = ext_mul<PC>(s2, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s3; s3 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_sub<PC>(s3, s0);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    s0 = e.r64f(esi + 0x88u);
    s1 = e.r64f(esi + 0x80u);
    s2 = e.r64f(esi + 0x90u);
    s3 = e.r64f(esi + 0x88u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xa0u));
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x80u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0x90u);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0xa8u));
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s2 = ext_mul<PC>(s2, s2);
    s0 = ext_add<PC>(s0, s2);
    s0 = ext_div<PC>(s1, s0);
    s0 = -s0;
    s1 = e.r64f(esi + 0x80u);
    s1 = ext_mul<PC>(s1, s0);
    e.w64f(esi + 0x80u, s1);
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0x88u));
    e.w64f(esi + 0x88u, s1);
    s0 = ext_mul<PC>(s0, e.r64f(esi + 0x90u));
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x3u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3e7d9:;
    s1 = s3;
    s1 = s2;
L_c3e7df:;
    s1 = e.r64f(esi + 0xe0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x98u));
    s2 = e.r64f(esi + 0xe8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.r64f(esi + 0xf0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xa8u));
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x50u, s5);
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s4 = ext_mul<PC>(s4, e.sr64f(esp + 0x50u));
    s2 = ext_sub<PC>(s2, s4);
    s4 = e.r64f(esi + 0xb0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xb8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    s6 = e.r64f(esi + 0xc0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x58u, s6);
    s6 = e.r64f(esi + 0xa0u);
    s6 = ext_mul<PC>(s6, s3);
    s7 = s1;
    s7 = ext_mul<PC>(s7, e.r64f(esi + 0x98u));
    s6 = ext_add<PC>(s6, s7);
    s7 = e.r64f(esi + 0xa8u);
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_add<PC>(s6, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s1);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x58u);
    s6 = ext_mul<PC>(s6, s2);
    s5 = ext_add<PC>(s5, s6);
    s4 = ext_mul<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3ecbf;
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x98u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa0u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s3);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x30u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x58u));
    s7 = s4;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s7 = s1;
    s5 = ext_mul<PC>(s5, s7);
    s5 = ext_sub<PC>(s6, s5);
    s6 = e.r64f(esi + 0xa0u);
    s4 = ext_mul<PC>(s4, s6);
    s6 = e.sr64f(esp + 0x30u);
    s6 = ext_mul<PC>(s6, e.r64f(esi + 0x98u));
    s4 = ext_add<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0xa8u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3ecbf;
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xe0u));
    s5 = e.r64f(esi + 0xa0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xe8u));
    s6 = e.r64f(esi + 0xa8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xf0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s3);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x30u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x58u));
    s7 = s4;
    s2 = ext_mul<PC>(s2, s7);
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s4; s4 = T; }
    s3 = ext_mul<PC>(s3, s5);
    s1 = ext_mul<PC>(s1, s4);
    s1 = ext_sub<PC>(s3, s1);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xa0u));
    s3 = e.sr64f(esp + 0x30u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0x98u));
    s2 = ext_add<PC>(s2, s3);
    s3 = e.r64f(esi + 0xa8u);
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c3ecc5;
    s1 = e.r64f(esi + 0x98u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xc8u));
    s2 = e.r64f(esi + 0xa0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xd0u));
    s3 = e.r64f(esi + 0xa8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xd8u));
    s4 = e.r64f(esi + 0xe0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xc8u));
    s5 = e.r64f(esi + 0xe8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xd0u));
    s6 = e.r64f(esi + 0xf0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x30u, s6);
    s6 = s1;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x58u));
    s7 = s4;
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_sub<PC>(s6, s3);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_sub<PC>(s3, s1);
    s3 = e.r64f(esi + 0xe0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xc8u));
    s4 = e.r64f(esi + 0xe8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xd0u));
    s5 = e.r64f(esi + 0xf0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xd8u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s1);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x48u, s6);
    s6 = e.sr64f(esp + 0x30u);
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s3; s3 = T; }
    s2 = ext_mul<PC>(s2, s5);
    s3 = ext_mul<PC>(s3, s4);
    s2 = ext_sub<PC>(s2, s3);
    s3 = e.r64f(esi + 0xd0u);
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.sr64f(esp + 0x48u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xc8u));
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xd8u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if (!(cf||zf)) goto L_c3ecc5;
    s0 = e.r64f(esi + 0x98u);
    e.w64f(esi + 0x98u, s0);
    s0 = e.r64f(esi + 0xa0u);
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xa8u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xc8u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xd0u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xd8u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0xe0u);
    e.w64f(esi + 0xc8u, s0);
    s0 = e.r64f(esi + 0xe8u);
    e.w64f(esi + 0xd0u, s0);
    s0 = e.r64f(esi + 0xf0u);
    e.w64f(esi + 0xd8u, s0);
    s0 = e.r64f(esi + 0xf8u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x100u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x108u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x128u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x130u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x138u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x140u);
    e.w64f(esi + 0x128u, s0);
    s0 = e.r64f(esi + 0x148u);
    e.w64f(esi + 0x130u, s0);
    s0 = e.r64f(esi + 0x150u);
    e.w64f(esi + 0x138u, s0);
    s0 = e.r64f(esi + 0x158u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x160u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x168u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x188u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x190u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x198u);
    e.w64f(esi + 0x180u, s0);
    s0 = e.r64f(esi + 0x1a0u);
    e.w64f(esi + 0x188u, s0);
    s0 = e.r64f(esi + 0x1a8u);
    e.w64f(esi + 0x190u, s0);
    s0 = e.r64f(esi + 0x1b0u);
    e.w64f(esi + 0x198u, s0);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    s3 = e.r64f(esi + 0xc8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    s4 = e.r64f(esi + 0xd0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    s5 = e.r64f(esi + 0xd8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, s2);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_sub<PC>(s6, s7);
    s7 = s0;
    s5 = ext_mul<PC>(s5, s7);
    s7 = s3;
    s2 = ext_mul<PC>(s2, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s3; s3 = T; }
    s1 = ext_mul<PC>(s1, s5);
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_sub<PC>(s3, s0);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x80u, s2);
    e.w64f(esi + 0x88u, s1);
    e.w64f(esi + 0x90u, s0);
    s0 = e.r64f(esi + 0x88u);
    s1 = e.r64f(esi + 0x80u);
    s2 = e.r64f(esi + 0x90u);
    s3 = e.r64f(esi + 0x88u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xa0u));
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x80u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0x90u);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0xa8u));
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s2 = ext_mul<PC>(s2, s2);
    s0 = ext_add<PC>(s0, s2);
    s0 = ext_div<PC>(s1, s0);
    s0 = -s0;
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0x80u));
    e.w64f(esi + 0x80u, s1);
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0x88u));
    e.w64f(esi + 0x88u, s1);
    s0 = ext_mul<PC>(s0, e.r64f(esi + 0x90u));
    e.w64f(esi + 0x90u, s0);
    e.w32(esi + 0x1b8u, 0x3u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3ecbf:;
    s1 = s3;
    s1 = s2;
L_c3ecc5:;
    s1 = e.r64f(esi + 0xe0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb0u));
    s2 = e.r64f(esi + 0xe8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xb8u));
    s3 = e.r64f(esi + 0xf0u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0xc0u));
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s3);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x58u);
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s3 = ext_sub<PC>(s3, s7);
    { Extended T = s6; s6 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s1 = ext_mul<PC>(s1, s5);
    s1 = ext_sub<PC>(s4, s1);
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xa0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xa8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x58u, s6);
    s6 = e.r64f(esi + 0xb8u);
    s6 = ext_mul<PC>(s6, s3);
    s7 = e.r64f(esi + 0xb0u);
    s7 = ext_mul<PC>(s7, s2);
    s6 = ext_add<PC>(s6, s7);
    s7 = e.r64f(esi + 0xc0u);
    s7 = ext_mul<PC>(s7, s1);
    s6 = ext_add<PC>(s6, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s2);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s3);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x58u);
    s6 = ext_mul<PC>(s6, s1);
    s5 = ext_add<PC>(s5, s6);
    s4 = ext_mul<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3f169;
    s4 = e.r64f(esi + 0xc8u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xb0u));
    s5 = e.r64f(esi + 0xd0u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xd8u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xc0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s3);
    s6 = ext_sub<PC>(s6, s7);
    e.sw64f(esp + 0x30u, s6);
    s6 = e.sr64f(esp + 0x58u);
    s6 = ext_mul<PC>(s6, s2);
    s7 = s1;
    s7 = ext_mul<PC>(s7, s4);
    s6 = ext_sub<PC>(s6, s7);
    s7 = s3;
    s4 = ext_mul<PC>(s4, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s2);
    s4 = ext_sub<PC>(s4, s6);
    s5 = ext_mul<PC>(s5, e.r64f(esi + 0xb8u));
    s6 = e.r64f(esi + 0xb0u);
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x30u));
    s5 = ext_add<PC>(s5, s6);
    s6 = e.r64f(esi + 0xc0u);
    s4 = ext_mul<PC>(s4, s6);
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    { Extended A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3f169;
    s4 = e.r64f(esi + 0xb0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xe0u));
    s5 = e.r64f(esi + 0xb8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xe8u));
    s6 = e.r64f(esi + 0xc0u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0xf0u));
    e.sw64f(esp + 0x58u, s6);
    s7 = s5;
    s7 = ext_mul<PC>(s7, s1);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s3);
    s6 = ext_sub<PC>(s6, s7);
    s7 = e.sr64f(esp + 0x58u);
    s7 = ext_mul<PC>(s7, s2);
    { Extended T = s7; s7 = s1; s1 = T; }
    s7 = ext_mul<PC>(s7, s4);
    s1 = ext_sub<PC>(s1, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s6);
    s2 = ext_mul<PC>(s2, s5);
    s2 = ext_sub<PC>(s4, s2);
    s4 = e.r64f(esi + 0xb8u);
    s1 = ext_mul<PC>(s1, s4);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xb0u));
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, e.r64f(esi + 0xc0u));
    s1 = ext_add<PC>(s1, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c3f171;
    s0 = e.r64f(esi + 0xb0u);
    ecx = esp + 0x18u;
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xc8u));
    edx = esp;
    eax = esp + 0x48u;
    e.sw64f(esp + 0x18u, s0);
    s0 = e.r64f(esi + 0xb8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xd0u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0xc0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0xe0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xc8u));
    e.sw64f(esp, s0);
    s0 = e.r64f(esi + 0xe8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xd0u));
    e.sw64f(esp + 0x8u, s0);
    s0 = e.r64f(esi + 0xf0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x10u, s0);
    { e.retslot(esp - 4, 0xc3eee0u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc3eee0u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(esi + 0xe0u);
    ecx = esp + 0x48u;
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xc8u));
    edx = esp + 0x18u;
    eax = esp + 0x30u;
    e.sw64f(esp + 0x18u, s0);
    s0 = e.r64f(esi + 0xe8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xd0u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0xf0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xd8u));
    e.sw64f(esp + 0x28u, s0);
    { e.retslot(esp - 4, 0xc3ef21u); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc3ef21u, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    s0 = e.r64f(esi + 0xd0u);
    s0 = ext_mul<PC>(s0, e.r64f(eax + 0x8u));
    s1 = e.r64f(eax);
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0xc8u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(esi + 0xd8u);
    s1 = ext_mul<PC>(s1, e.r64f(eax + 0x10u));
    s0 = ext_add<PC>(s0, s1);
    s1 = 0.0;
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c3f171;
    s0 = e.r64f(esi + 0xb0u);
    ecx = esp + 0x18u;
    e.w64f(esi + 0x98u, s0);
    edx = esp;
    s0 = e.r64f(esi + 0xb8u);
    eax = esp + 0x48u;
    e.w64f(esi + 0xa0u, s0);
    s0 = e.r64f(esi + 0xc0u);
    e.w64f(esi + 0xa8u, s0);
    s0 = e.r64f(esi + 0xc8u);
    e.w64f(esi + 0xb0u, s0);
    s0 = e.r64f(esi + 0xd0u);
    e.w64f(esi + 0xb8u, s0);
    s0 = e.r64f(esi + 0xd8u);
    e.w64f(esi + 0xc0u, s0);
    s0 = e.r64f(esi + 0xe0u);
    e.w64f(esi + 0xc8u, s0);
    s0 = e.r64f(esi + 0xe8u);
    e.w64f(esi + 0xd0u, s0);
    s0 = e.r64f(esi + 0xf0u);
    e.w64f(esi + 0xd8u, s0);
    s0 = e.r64f(esi + 0x110u);
    e.w64f(esi + 0xf8u, s0);
    s0 = e.r64f(esi + 0x118u);
    e.w64f(esi + 0x100u, s0);
    s0 = e.r64f(esi + 0x120u);
    e.w64f(esi + 0x108u, s0);
    s0 = e.r64f(esi + 0x128u);
    e.w64f(esi + 0x110u, s0);
    s0 = e.r64f(esi + 0x130u);
    e.w64f(esi + 0x118u, s0);
    s0 = e.r64f(esi + 0x138u);
    e.w64f(esi + 0x120u, s0);
    s0 = e.r64f(esi + 0x140u);
    e.w64f(esi + 0x128u, s0);
    s0 = e.r64f(esi + 0x148u);
    e.w64f(esi + 0x130u, s0);
    s0 = e.r64f(esi + 0x150u);
    e.w64f(esi + 0x138u, s0);
    s0 = e.r64f(esi + 0x170u);
    e.w64f(esi + 0x158u, s0);
    s0 = e.r64f(esi + 0x178u);
    e.w64f(esi + 0x160u, s0);
    s0 = e.r64f(esi + 0x180u);
    e.w64f(esi + 0x168u, s0);
    s0 = e.r64f(esi + 0x188u);
    e.w64f(esi + 0x170u, s0);
    s0 = e.r64f(esi + 0x190u);
    e.w64f(esi + 0x178u, s0);
    s0 = e.r64f(esi + 0x198u);
    e.w64f(esi + 0x180u, s0);
    s0 = e.r64f(esi + 0x1a0u);
    e.w64f(esi + 0x188u, s0);
    s0 = e.r64f(esi + 0x1a8u);
    e.w64f(esi + 0x190u, s0);
    s0 = e.r64f(esi + 0x1b0u);
    e.w64f(esi + 0x198u, s0);
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x18u, s0);
    s0 = e.r64f(esi + 0xb8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x20u, s0);
    s0 = e.r64f(esi + 0xc0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x28u, s0);
    s0 = e.r64f(esi + 0xc8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    e.sw64f(esp, s0);
    s0 = e.r64f(esi + 0xd0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x8u, s0);
    s0 = e.r64f(esi + 0xd8u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x10u, s0);
    { e.retslot(esp - 4, 0xc3f0feu); CallRet r = e.callx(0x401c20u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc3f0feu, 0); eax = r.eax; edx = r.edx; }   // BSP_Vec3d_CrossReversed
    ecx = eax;
    s0 = e.r64f(ecx);
    eax = esi + 0x80u;
    e.w64f(eax, s0);
    s0 = e.r64f(ecx + 0x8u);
    e.w64f(eax + 0x8u, s0);
    esp = (u32)(esp - 0x8u);
    s0 = e.r64f(ecx + 0x10u);
    e.w64f(eax + 0x10u, s0);
    s0 = e.r64f(eax + 0x8u);
    s1 = e.r64f(eax);
    s2 = e.r64f(eax + 0x10u);
    s3 = e.r64f(eax + 0x8u);
    s3 = ext_mul<PC>(s3, e.r64f(esi + 0xa0u));
    s4 = e.r64f(eax);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(eax + 0x10u);
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0xa8u));
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s2 = ext_mul<PC>(s2, s2);
    s0 = ext_add<PC>(s0, s2);
    s0 = ext_div<PC>(s1, s0);
    s0 = -s0;
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc3f15bu); CallRet r = e.callx(0x401cd0u, ecx, A, 2, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc3f15bu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_Vec3d_ScaleInPlace
    e.w32(esi + 0x1b8u, 0x3u);
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3f169:;
    s0 = s3;
    s0 = s1;
L_c3f171:;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc51ef0 DYN_GeneralConvex_SearchWitnesses_00C51EF0: 1264 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c51ef0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x64u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    eax = e.r32(esi);
    s0 = ld(e.rf(eax + 0x18u));
    eax = (u32)(eax + 0xcu);
    s0 = ext_add<PC>(s0, ld(e.rf(eax)));
    ebx = esi + 0xcu;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(eax + 0x10u));
    s0 = ext_add<PC>(s0, ld(e.rf(eax + 0x4u)));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    s0 = ext_add<PC>(s0, ld(e.rf(eax + 0x8u)));
    eax = e.r32(esi + 0x4u);
    eax = (u32)(eax + 0xcu);
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s1 = e.r64f(0xd7a280u);
    s0 = ext_mul<PC>(s0, s1);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(ebx + 0xcu));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(ebx)));
    s1 = ext_add<PC>(s1, s4);
    s4 = ld(e.rf(ebx + 0x18u));
    s5 = ld(e.srf(esp + 0x18u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(ebx + 0x24u)));
    e.swf(esp + 0x28u, st32(s4));
    s4 = ld(e.rf(ebx + 0x10u));
    s4 = ext_mul<PC>(s4, s2);
    s5 = ld(e.rf(ebx + 0x4u));
    s5 = ext_mul<PC>(s5, s3);
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.rf(ebx + 0x1cu));
    s5 = ext_mul<PC>(s5, s1);
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(ebx + 0x28u)));
    e.swf(esp + 0x2cu, st32(s4));
    s4 = ld(e.rf(ebx + 0x14u));
    s2 = ext_mul<PC>(s2, s4);
    s3 = ext_mul<PC>(s3, ld(e.rf(ebx + 0x8u)));
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(ebx + 0x20u));
    s1 = ext_mul<PC>(s1, s3);
    s1 = ext_add<PC>(s1, s2);
    s1 = ext_add<PC>(s1, ld(e.rf(ebx + 0x2cu)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = ld(e.srf(esp + 0x2cu));
    s3 = ld(e.srf(esp + 0x30u));
    e.sw64f(esp + 0x68u, s3);
    s3 = ld(e.rf(eax + 0xcu));
    s3 = ext_add<PC>(s3, ld(e.rf(eax)));
    e.swf(esp + 0x28u, st32(s3));
    s3 = ld(e.rf(eax + 0x10u));
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x4u)));
    e.swf(esp + 0x2cu, st32(s3));
    s3 = ld(e.rf(eax + 0x14u));
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x8u)));
    e.swf(esp + 0x30u, st32(s3));
    s3 = ld(e.srf(esp + 0x28u));
    s3 = ext_mul<PC>(s3, s0);
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x2cu));
    ebp = esi + 0x3cu;
    s3 = ext_mul<PC>(s3, s0);
    edi = esi + 0x80u;
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x30u));
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.rf(ebp + 0xcu));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    s4 = ld(e.rf(ebp));
    s5 = ld(e.srf(esp + 0x10u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.rf(ebp + 0x18u));
    s6 = ld(e.srf(esp + 0x18u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    s5 = ext_add<PC>(s5, ld(e.rf(ebp + 0x24u)));
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.rf(ebp + 0x10u));
    s5 = ext_mul<PC>(s5, s3);
    s6 = ld(e.rf(ebp + 0x4u));
    s6 = ext_mul<PC>(s6, s2);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x1cu));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    s5 = ext_add<PC>(s5, ld(e.rf(ebp + 0x28u)));
    e.swf(esp + 0x2cu, st32(s5));
    s5 = ld(e.rf(ebp + 0x14u));
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.rf(ebp + 0x8u));
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_add<PC>(s2, s4);
    s3 = ext_mul<PC>(s3, ld(e.rf(ebp + 0x20u)));
    s2 = ext_add<PC>(s2, s3);
    s2 = ext_add<PC>(s2, ld(e.rf(ebp + 0x2cu)));
    e.w32(esi + 0x1b8u, 0x0u);
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = ld(e.srf(esp + 0x30u));
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_sub<PC>(s4, s1);
    s0 = ext_sub<PC>(s3, s0);
    s2 = ext_sub<PC>(s2, e.sr64f(esp + 0x68u));
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(edi, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(edi + 0x8u, s1);
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(edi + 0x8u);
    s1 = e.r64f(edi);
    s2 = e.r64f(edi + 0x10u);
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_crt_sqrt<PC>(s0);
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    s1 = e.r64f(edi);
    s1 = ext_mul<PC>(s1, s0);
    e.w64f(edi, s1);
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(edi + 0x8u));
    e.w64f(edi + 0x8u, s1);
    s0 = ext_mul<PC>(s0, e.r64f(edi + 0x10u));
    e.w64f(edi + 0x10u, s0);
    e.w32(esi + 0x1bcu, 0x0u);
    s0 = e.r64f(0xd7a340u);
    e.sw64f(esp + 0x10u, s0);
L_c520d6:;
    ecx = e.r32(esi);
    eax = e.r32(ecx);
    eax = e.r32(eax + 0xcu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = esp + 0x48u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc520e6u); CallRet r = e.call(eax, ecx, A, 3, RET_EAX, edx); e.popchk(0xc520e6u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    s0 = e.r64f(edi);
    ecx = e.r32(esi + 0x4u);
    s0 = -s0;
    e.sw64f(esp + 0x28u, s0);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    s0 = e.r64f(edi + 0x8u);
    eax = esp + 0x2cu;
    s0 = -s0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw64f(esp + 0x38u, s0);
    eax = esp + 0x60u;
    s0 = e.r64f(edi + 0x10u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s0 = -s0;
    e.sw64f(esp + 0x44u, s0);
    edx = e.r32(ecx);
    edx = e.r32(edx + 0xcu);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc52115u); CallRet r = e.call(edx, ecx, A, 3, RET_EAX, edx); e.popchk(0xc52115u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // 
    s0 = e.sr64f(esp + 0x40u);
    s0 = ext_sub<PC>(s0, e.sr64f(esp + 0x58u));
    s1 = e.sr64f(esp + 0x48u);
    s1 = ext_sub<PC>(s1, e.sr64f(esp + 0x60u));
    s2 = e.sr64f(esp + 0x50u);
    s2 = ext_sub<PC>(s2, e.sr64f(esp + 0x68u));
    s3 = e.r64f(edi + 0x8u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(edi));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(edi + 0x10u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    e.sw64f(esp + 0x28u, s3);
    s4 = e.r64f(esi + 0x70u);
    s4 = -s4;
    { Extended A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c52504;
    s4 = e.sr64f(esp + 0x10u);
    s4 = ext_add<PC>(s4, e.r64f(0xd7a290u));
    { Extended A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c529f6;
    ecx = 0u;
    { u32 A = e.r32(esi + 0x1b8u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((zf||sf!=of)) goto L_c521b6;
    s3 = e.r64f(0xd7a2d0u);
    edx = esi + 0xa8u;
L_c5217a:;
    s4 = e.r64f(edx - 0x10u);
    s4 = ext_sub<PC>(s4, s0);
    s5 = e.r64f(edx - 0x8u);
    s5 = ext_sub<PC>(s5, s1);
    s6 = e.r64f(edx);
    s6 = ext_sub<PC>(s6, s2);
    s7 = s4;
    s4 = ext_mul<PC>(s4, s7);
    s7 = s5;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = s4;
    s4 = ext_mul<PC>(s4, s6);
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    { Extended A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s3 = s4;
    if (!(cf||zf)) goto L_c529e8;
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x18u);
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x1b8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c5217a; }
L_c521b6:;
    eax = e.r32(esi + 0x1b8u);
    s3 = e.sr64f(esp + 0x40u);
    eax = eax + eax * 2;
    e.w64f(esi + eax * 8 + 0xf8u, s3);
    eax = esi + eax * 8 + 0xf8u;
    s3 = e.sr64f(esp + 0x48u);
    e.w64f(eax + 0x8u, s3);
    s3 = e.sr64f(esp + 0x50u);
    e.w64f(eax + 0x10u, s3);
    eax = e.r32(esi + 0x1b8u);
    s3 = e.sr64f(esp + 0x58u);
    ecx = eax + eax * 2;
    e.w64f(esi + ecx * 8 + 0x158u, s3);
    eax = esi + ecx * 8 + 0x158u;
    s3 = e.sr64f(esp + 0x60u);
    e.w64f(eax + 0x8u, s3);
    s3 = e.sr64f(esp + 0x68u);
    e.w64f(eax + 0x10u, s3);
    eax = e.r32(esi + 0x1b8u);
    edx = eax + eax * 2;
    { Extended T = s2; s2 = s0; s0 = T; }
    ecx = esi + edx * 8 + 0x98u;
    eax = (u32)(eax + 0x1u);
    e.w32(esi + 0x1b8u, eax);
    e.w64f(ecx, s2);
    e.w64f(ecx + 0x8u, s1);
    e.w64f(ecx + 0x10u, s0);
    { e.retslot(esp - 4, 0xc52230u); CallRet r = e.callx(0xc3cc30u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc52230u, 0); eax = r.eax; edx = r.edx; }   // DYN_GeneralConvex_ReduceSimplex_00C3CC30
    { u32 A = e.r32(esi + 0x1b8u), B = (u32)(0x4u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c52a0a;
    s0 = e.r64f(edi + 0x8u);
    s1 = e.r64f(edi);
    s2 = e.r64f(edi + 0x10u);
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(0xd7a2b8u);
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c52516;
    s0 = e.r64f(edi + 0x8u);
    s1 = e.r64f(edi);
    s2 = e.r64f(edi + 0x10u);
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_crt_sqrt<PC>(s0);
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(edi));
    e.w64f(edi, s1);
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(edi + 0x8u));
    e.w64f(edi + 0x8u, s1);
    s0 = ext_mul<PC>(s0, e.r64f(edi + 0x10u));
    e.w64f(edi + 0x10u, s0);
    s0 = e.r64f(esi + 0xa0u);
    s0 = ext_mul<PC>(s0, e.r64f(edi + 0x8u));
    s1 = e.r64f(esi + 0x98u);
    s1 = ext_mul<PC>(s1, e.r64f(edi));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(esi + 0xa8u);
    s1 = ext_mul<PC>(s1, e.r64f(edi + 0x10u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.sr64f(esp + 0x10u);
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c522c6;
    e.sw64f(esp + 0x10u, s0);
    goto L_c522c8;
L_c522c6:;
L_c522c8:;
    e.w32(esi + 0x1bcu, (u32)(e.r32(esi + 0x1bcu) + 0x1u));
    { u32 A = e.r32(esi + 0x1bcu), B = (u32)(0xau); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c520d6; }
    eax = e.r32(esi + 0x1b8u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c52fb9;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c52eba;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_c53001;
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x58u, s0);
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x60u, s1);
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x68u, s2);
    s3 = e.r64f(esi + 0xc8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x10u, s3);
    s4 = e.r64f(esi + 0xd0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x18u, s4);
    s5 = e.r64f(esi + 0xd8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x20u, s5);
    s5 = e.r64f(esi + 0x98u);
    s5 = -s5;
    s6 = e.r64f(esi + 0xa0u);
    s6 = -s6;
    s7 = e.r64f(esi + 0xa8u);
    s7 = -s7;
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s4; s4 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s4 = ext_add<PC>(s4, s7);
    s7 = e.sr64f(esp + 0x20u);
    s7 = ext_mul<PC>(s7, s2);
    s4 = ext_add<PC>(s4, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    e.sw64f(esp + 0x28u, s6);
    s7 = s0;
    s0 = ext_mul<PC>(s0, s7);
    s7 = s1;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s6);
    s6 = s2;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s5);
    s5 = e.sr64f(esp + 0x10u);
    s5 = ext_mul<PC>(s5, s5);
    s6 = e.sr64f(esp + 0x18u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x20u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_add<PC>(s5, s6);
    s5 = ext_mul<PC>(s5, s2);
    s6 = e.sr64f(esp + 0x28u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_sub<PC>(s5, s6);
    e.sw64f(esp + 0x28u, s5);
    s6 = e.r64f(0xd7a2c0u);
    { Extended T = s6; s6 = s5; s5 = T; }
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s5 = s6;
    if ((cf||zf)) goto L_c52df5;
    s6 = e.r64f(0xd7a2b8u);
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c52df7;
    s1 = s4;
    eax = 0x1u;
    s0 = s3;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xb0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xc0u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = e.r64f(esi + 0x98u);
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s2);
    s1 = ext_add<PC>(s1, s2);
    s0 = ext_div<PC>(s0, s1);
    s1 = e.r64f(esi + 0x110u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xf8u));
    s2 = e.r64f(esi + 0x118u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x100u));
    s3 = e.r64f(esi + 0x120u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x108u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, e.r64f(esi + 0xf8u));
    s4 = e.r64f(esi + 0x100u);
    s1 = ext_add<PC>(s1, s4);
    s4 = e.r64f(esi + 0x108u);
    s2 = ext_add<PC>(s2, s4);
    e.w64f(esi + 0x1c0u, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x1c8u, s2);
    e.w64f(esi + 0x1d0u, s1);
    s1 = e.r64f(esi + 0x170u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x158u));
    s2 = e.r64f(esi + 0x178u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x160u));
    s3 = e.r64f(esi + 0x180u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x168u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_mul<PC>(s0, s3);
    s2 = ext_add<PC>(s2, e.r64f(esi + 0x158u));
    s3 = e.r64f(esi + 0x160u);
    s1 = ext_add<PC>(s1, s3);
    s3 = e.r64f(esi + 0x168u);
    s0 = ext_add<PC>(s0, s3);
    e.w64f(esi + 0x1d8u, s2);
    e.w64f(esi + 0x1e0u, s1);
    e.w64f(esi + 0x1e8u, s0);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c52504:;
    eax = 0u;
    s0 = s2;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c52516:;
    s0 = e.r64f(0xd7a2c0u);
    s1 = e.sr64f(esp + 0x28u);
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c52a0a;
    eax = e.r32(esi + 0x1b8u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c52fb9;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c528d5;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_c53001;
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x58u, s0);
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x60u, s1);
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x68u, s2);
    s3 = e.r64f(esi + 0xc8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x10u, s3);
    s4 = e.r64f(esi + 0xd0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x18u, s4);
    s5 = e.r64f(esi + 0xd8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x20u, s5);
    s5 = e.r64f(esi + 0x98u);
    s5 = -s5;
    s6 = e.r64f(esi + 0xa0u);
    s6 = -s6;
    s7 = e.r64f(esi + 0xa8u);
    s7 = -s7;
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s4; s4 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s4 = ext_add<PC>(s4, s7);
    s7 = e.sr64f(esp + 0x20u);
    s7 = ext_mul<PC>(s7, s2);
    s4 = ext_add<PC>(s4, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    e.sw64f(esp + 0x28u, s6);
    s7 = s0;
    s0 = ext_mul<PC>(s0, s7);
    s7 = s1;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s6);
    s6 = s2;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s5);
    s5 = e.sr64f(esp + 0x10u);
    s5 = ext_mul<PC>(s5, s5);
    s6 = e.sr64f(esp + 0x18u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x20u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_add<PC>(s5, s6);
    s5 = ext_mul<PC>(s5, s2);
    s6 = e.sr64f(esp + 0x28u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_sub<PC>(s5, s6);
    e.sw64f(esp + 0x28u, s5);
    s6 = e.r64f(0xd7a2c0u);
    { Extended T = s6; s6 = s5; s5 = T; }
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s5 = s6;
    if ((cf||zf)) goto L_c52752;
    s6 = e.r64f(0xd7a2b8u);
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c52754;
    s1 = s4;
    eax = 0x1u;
    s0 = s3;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xb0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xc0u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s2);
    s1 = ext_add<PC>(s1, s2);
    s0 = ext_div<PC>(s0, s1);
    s1 = e.r64f(esi + 0x110u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xf8u));
    s2 = e.r64f(esi + 0x118u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x100u));
    s3 = e.r64f(esi + 0x120u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x108u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    s4 = s0;
    s2 = ext_mul<PC>(s2, s4);
    s4 = s0;
    s1 = ext_mul<PC>(s1, s4);
    s3 = ext_add<PC>(s3, e.r64f(esi + 0xf8u));
    s4 = e.r64f(esi + 0x100u);
    s2 = ext_add<PC>(s2, s4);
    s4 = e.r64f(esi + 0x108u);
    s1 = ext_add<PC>(s1, s4);
    e.w64f(esi + 0x1c0u, s3);
    e.w64f(esi + 0x1c8u, s2);
    e.w64f(esi + 0x1d0u, s1);
    s1 = e.r64f(esi + 0x170u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x158u));
    s2 = e.r64f(esi + 0x178u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x160u));
    s3 = e.r64f(esi + 0x180u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x168u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    s4 = s0;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, e.r64f(esi + 0x158u));
    s3 = e.r64f(esi + 0x160u);
    s0 = ext_add<PC>(s0, s3);
    s3 = e.r64f(esi + 0x168u);
    s1 = ext_add<PC>(s1, s3);
    e.w64f(esi + 0x1d8u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x1e0u, s1);
    e.w64f(esi + 0x1e8u, s0);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c52752:;
L_c52754:;
    s5 = s1;
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x58u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x60u));
    s5 = ext_add<PC>(s5, s6);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x68u));
    s5 = ext_add<PC>(s5, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x10u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x18u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, e.sr64f(esp + 0x20u));
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_mul<PC>(s3, s2);
    s4 = s1;
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_sub<PC>(s3, s4);
    s3 = ext_div<PC>(s3, e.sr64f(esp + 0x28u));
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_sub<PC>(s3, s0);
    s0 = ext_div<PC>(s0, s2);
    s2 = e.r64f(esi + 0x128u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xf8u));
    s3 = e.r64f(esi + 0x130u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x100u));
    s4 = e.r64f(esi + 0x138u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x108u));
    { Extended T = s4; s4 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s1);
    s5 = s1;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s1;
    s2 = ext_mul<PC>(s2, s5);
    s5 = e.r64f(esi + 0x110u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xf8u));
    s6 = e.r64f(esi + 0x118u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x100u));
    s7 = e.r64f(esi + 0x120u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x108u));
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s0);
    e.sw64f(esp + 0x58u, s7);
    s6 = ext_mul<PC>(s6, s0);
    s7 = s0;
    s5 = ext_mul<PC>(s5, s7);
    s7 = e.sr64f(esp + 0x58u);
    s7 = ext_add<PC>(s7, e.r64f(esi + 0xf8u));
    e.sw64f(esp + 0x58u, s7);
    s6 = ext_add<PC>(s6, e.r64f(esi + 0x100u));
    s7 = e.r64f(esi + 0x108u);
    s5 = ext_add<PC>(s5, s7);
    s7 = e.sr64f(esp + 0x58u);
    s4 = ext_add<PC>(s4, s7);
    s3 = ext_add<PC>(s3, s6);
    s2 = ext_add<PC>(s2, s5);
    e.w64f(esi + 0x1c0u, s4);
    e.w64f(esi + 0x1c8u, s3);
    e.w64f(esi + 0x1d0u, s2);
    s2 = e.r64f(esi + 0x188u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x158u));
    s3 = e.r64f(esi + 0x190u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x160u));
    s4 = e.r64f(esi + 0x198u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x168u));
    { Extended T = s4; s4 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s1);
    s5 = s1;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_mul<PC>(s2, s4);
    s4 = e.r64f(esi + 0x170u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x158u));
    s5 = e.r64f(esi + 0x178u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x160u));
    s6 = e.r64f(esi + 0x180u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x168u));
    { Extended T = s6; s6 = s4; s4 = T; }
    eax = 0x1u;
    s6 = ext_mul<PC>(s6, s0);
    s7 = s0;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s0; s0 = T; }
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s0; s0 = T; }
    s5 = ext_add<PC>(s5, e.r64f(esi + 0x158u));
    s6 = e.r64f(esi + 0x160u);
    s0 = ext_add<PC>(s0, s6);
    s6 = e.r64f(esi + 0x168u);
    s4 = ext_add<PC>(s4, s6);
    s1 = ext_add<PC>(s1, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_add<PC>(s3, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x1d8u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(esi + 0x1e0u, s1);
    e.w64f(esi + 0x1e8u, s0);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c528d5:;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xb0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xc0u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s2);
    s1 = ext_add<PC>(s1, s2);
    s0 = ext_div<PC>(s0, s1);
    s1 = e.r64f(esi + 0x110u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xf8u));
    s2 = e.r64f(esi + 0x118u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x100u));
    s3 = e.r64f(esi + 0x120u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x108u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    s4 = s0;
    s2 = ext_mul<PC>(s2, s4);
    s4 = s0;
    s1 = ext_mul<PC>(s1, s4);
    s3 = ext_add<PC>(s3, e.r64f(esi + 0xf8u));
    s4 = e.r64f(esi + 0x100u);
    s2 = ext_add<PC>(s2, s4);
    s4 = e.r64f(esi + 0x108u);
    s1 = ext_add<PC>(s1, s4);
    e.w64f(esi + 0x1c0u, s3);
    e.w64f(esi + 0x1c8u, s2);
    e.w64f(esi + 0x1d0u, s1);
    s1 = e.r64f(esi + 0x170u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x158u));
    s2 = e.r64f(esi + 0x178u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x160u));
    s3 = e.r64f(esi + 0x180u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x168u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    s4 = s0;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.r64f(esi + 0x158u);
    s0 = ext_add<PC>(s0, s3);
    s2 = ext_add<PC>(s2, e.r64f(esi + 0x160u));
    s3 = e.r64f(esi + 0x168u);
L_c529c3:;
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.w64f(esi + 0x1d8u, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
L_c529cf:;
    e.w64f(esi + 0x1e0u, s1);
    eax = 0x1u;
    e.w64f(esi + 0x1e8u, s0);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c529e8:;
    s0 = s3;
    s1 = s2;
    s0 = e.sr64f(esp + 0x28u);
    goto L_c529fc;
L_c529f6:;
    s0 = s3;
    s1 = s2;
L_c529fc:;
    s1 = e.r64f(0xd7a338u);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c52a17;
L_c52a0a:;
    eax = 0x2u;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c52a17:;
    eax = e.r32(esi + 0x1b8u);
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c52fb9;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (zf) goto L_c52d9e;
    { u32 A = eax, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; eax = R; (void)R; }
    if (!zf) goto L_c53001;
    s0 = e.r64f(esi + 0xb0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x58u, s0);
    s1 = e.r64f(esi + 0xb8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x60u, s1);
    s2 = e.r64f(esi + 0xc0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x68u, s2);
    s3 = e.r64f(esi + 0xc8u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x98u));
    e.sw64f(esp + 0x10u, s3);
    s4 = e.r64f(esi + 0xd0u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0xa0u));
    e.sw64f(esp + 0x18u, s4);
    s5 = e.r64f(esi + 0xd8u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xa8u));
    e.sw64f(esp + 0x20u, s5);
    s5 = e.r64f(esi + 0x98u);
    s5 = -s5;
    s6 = e.r64f(esi + 0xa0u);
    s6 = -s6;
    s7 = e.r64f(esi + 0xa8u);
    s7 = -s7;
    { Extended T = s7; s7 = s3; s3 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s4; s4 = T; }
    s7 = ext_mul<PC>(s7, s1);
    s4 = ext_add<PC>(s4, s7);
    s7 = e.sr64f(esp + 0x20u);
    s7 = ext_mul<PC>(s7, s2);
    s4 = ext_add<PC>(s4, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    e.sw64f(esp + 0x28u, s6);
    s7 = s0;
    s0 = ext_mul<PC>(s0, s7);
    s7 = s1;
    s1 = ext_mul<PC>(s1, s7);
    { Extended T = s6; s6 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s6);
    s6 = s2;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s5);
    s5 = e.sr64f(esp + 0x10u);
    s5 = ext_mul<PC>(s5, s5);
    s6 = e.sr64f(esp + 0x18u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_add<PC>(s5, s6);
    s6 = e.sr64f(esp + 0x20u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_add<PC>(s5, s6);
    s5 = ext_mul<PC>(s5, s2);
    s6 = e.sr64f(esp + 0x28u);
    s6 = ext_mul<PC>(s6, s6);
    s5 = ext_sub<PC>(s5, s6);
    e.sw64f(esp + 0x28u, s5);
    s6 = e.r64f(0xd7a2c0u);
    { Extended T = s6; s6 = s5; s5 = T; }
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s5 = s6;
    if ((cf||zf)) goto L_c52c3f;
    s6 = e.r64f(0xd7a2b8u);
    { Extended A = s6, B = s5; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c52c41;
    s1 = s4;
    s0 = s3;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xb0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xc0u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s2);
    s1 = ext_add<PC>(s1, s2);
    s0 = ext_div<PC>(s0, s1);
L_c52b7e:;
    s1 = e.r64f(esi + 0x110u);
    eax = 0x1u;
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xf8u));
    s2 = e.r64f(esi + 0x118u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x100u));
    s3 = e.r64f(esi + 0x120u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x108u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, e.r64f(esi + 0xf8u));
    s4 = e.r64f(esi + 0x100u);
    s1 = ext_add<PC>(s1, s4);
    s4 = e.r64f(esi + 0x108u);
    s2 = ext_add<PC>(s2, s4);
    e.w64f(esi + 0x1c0u, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x1c8u, s2);
    e.w64f(esi + 0x1d0u, s1);
    s1 = e.r64f(esi + 0x170u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x158u));
    s2 = e.r64f(esi + 0x178u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x160u));
    s3 = e.r64f(esi + 0x180u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x168u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_mul<PC>(s0, s3);
    s2 = ext_add<PC>(s2, e.r64f(esi + 0x158u));
    s3 = e.r64f(esi + 0x160u);
    s1 = ext_add<PC>(s1, s3);
    s3 = e.r64f(esi + 0x168u);
    s0 = ext_add<PC>(s0, s3);
    e.w64f(esi + 0x1d8u, s2);
    e.w64f(esi + 0x1e0u, s1);
    e.w64f(esi + 0x1e8u, s0);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c52c3f:;
L_c52c41:;
    s5 = s1;
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x58u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x60u));
    s5 = ext_add<PC>(s5, s6);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x68u));
    s5 = ext_add<PC>(s5, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x10u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x18u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, e.sr64f(esp + 0x20u));
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_mul<PC>(s3, s2);
    s4 = s0;
    s4 = ext_mul<PC>(s4, s1);
    s3 = ext_sub<PC>(s3, s4);
    s3 = ext_div<PC>(s3, e.sr64f(esp + 0x28u));
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_sub<PC>(s3, s0);
    s0 = ext_div<PC>(s0, s2);
    s2 = e.r64f(esi + 0x128u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xf8u));
    s3 = e.r64f(esi + 0x130u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x100u));
    s4 = e.r64f(esi + 0x138u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x108u));
    { Extended T = s4; s4 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s1);
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s1);
    { Extended T = s4; s4 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s1);
    s5 = e.r64f(esi + 0x110u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xf8u));
    s6 = e.r64f(esi + 0x118u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x100u));
    s7 = e.r64f(esi + 0x120u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x108u));
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_add<PC>(s7, e.r64f(esi + 0xf8u));
    e.sw64f(esp + 0x58u, s7);
    s7 = e.r64f(esi + 0x100u);
    s5 = ext_add<PC>(s5, s7);
    s6 = ext_add<PC>(s6, e.r64f(esi + 0x108u));
    s7 = e.sr64f(esp + 0x58u);
L_c52cff:;
    s3 = ext_add<PC>(s3, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    s2 = ext_add<PC>(s2, s6);
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.w64f(esi + 0x1c0u, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.w64f(esi + 0x1c8u, s3);
    e.w64f(esi + 0x1d0u, s2);
    s2 = e.r64f(esi + 0x188u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x158u));
    s3 = e.r64f(esi + 0x190u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x160u));
    s4 = e.r64f(esi + 0x198u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x168u));
    { Extended T = s4; s4 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s1);
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s1);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_mul<PC>(s1, s4);
    s4 = e.r64f(esi + 0x170u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x158u));
    s5 = e.r64f(esi + 0x178u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0x160u));
    s6 = e.r64f(esi + 0x180u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x168u));
    { Extended T = s6; s6 = s4; s4 = T; }
    s6 = ext_mul<PC>(s6, s0);
    { Extended T = s6; s6 = s5; s5 = T; }
    s6 = ext_mul<PC>(s6, s0);
    { Extended T = s6; s6 = s4; s4 = T; }
    s0 = ext_mul<PC>(s0, s6);
    s5 = ext_add<PC>(s5, e.r64f(esi + 0x158u));
    s6 = e.r64f(esi + 0x160u);
    s4 = ext_add<PC>(s4, s6);
    s6 = e.r64f(esi + 0x168u);
    s0 = ext_add<PC>(s0, s6);
    s3 = ext_add<PC>(s3, s5);
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.tick(); goto L_c529c3;
L_c52d9e:;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xb0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xc0u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s2 = ext_mul<PC>(s2, s2);
    s0 = ext_add<PC>(s0, s2);
    s0 = ext_div<PC>(s1, s0);
    e.tick(); goto L_c52b7e;
L_c52df5:;
L_c52df7:;
    s5 = s1;
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x58u));
    s6 = s4;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x60u));
    s5 = ext_add<PC>(s5, s6);
    s6 = s3;
    s6 = ext_mul<PC>(s6, e.sr64f(esp + 0x68u));
    s5 = ext_add<PC>(s5, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x10u));
    { Extended T = s5; s5 = s4; s4 = T; }
    s5 = ext_mul<PC>(s5, e.sr64f(esp + 0x18u));
    s4 = ext_add<PC>(s4, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, e.sr64f(esp + 0x20u));
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_mul<PC>(s3, s2);
    s4 = s1;
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_sub<PC>(s3, s4);
    s3 = ext_div<PC>(s3, e.sr64f(esp + 0x28u));
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_sub<PC>(s3, s0);
    s0 = ext_div<PC>(s0, s2);
    s2 = e.r64f(esi + 0x128u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xf8u));
    s3 = e.r64f(esi + 0x130u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x100u));
    s4 = e.r64f(esi + 0x138u);
    s4 = ext_sub<PC>(s4, e.r64f(esi + 0x108u));
    { Extended T = s4; s4 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s1);
    { Extended T = s4; s4 = s3; s3 = T; }
    s4 = ext_mul<PC>(s4, s1);
    { Extended T = s4; s4 = s2; s2 = T; }
    s4 = ext_mul<PC>(s4, s1);
    s5 = e.r64f(esi + 0x110u);
    s5 = ext_sub<PC>(s5, e.r64f(esi + 0xf8u));
    s6 = e.r64f(esi + 0x118u);
    s6 = ext_sub<PC>(s6, e.r64f(esi + 0x100u));
    s7 = e.r64f(esi + 0x120u);
    s7 = ext_sub<PC>(s7, e.r64f(esi + 0x108u));
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s6; s6 = T; }
    s7 = ext_mul<PC>(s7, s0);
    { Extended T = s7; s7 = s5; s5 = T; }
    s7 = ext_mul<PC>(s7, s0);
    e.sw64f(esp + 0x68u, s7);
    s6 = ext_add<PC>(s6, e.r64f(esi + 0xf8u));
    s7 = e.r64f(esi + 0x100u);
    s5 = ext_add<PC>(s5, s7);
    s7 = e.r64f(esi + 0x108u);
    s7 = ext_add<PC>(s7, e.sr64f(esp + 0x68u));
    { Extended T = s7; s7 = s6; s6 = T; }
    e.tick(); goto L_c52cff;
L_c52eba:;
    s0 = e.r64f(esi + 0x98u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0xb0u));
    s1 = e.r64f(esi + 0xa0u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xb8u));
    s2 = e.r64f(esi + 0xa8u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0xc0u));
    s3 = e.r64f(esi + 0xa0u);
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, e.r64f(esi + 0x98u));
    s3 = ext_add<PC>(s3, s4);
    s4 = e.r64f(esi + 0xa8u);
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = s0;
    s0 = ext_mul<PC>(s0, s4);
    s4 = s1;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, s2);
    s1 = ext_add<PC>(s1, s2);
    s0 = ext_div<PC>(s0, s1);
    s1 = e.r64f(esi + 0x110u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0xf8u));
    s2 = e.r64f(esi + 0x118u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x100u));
    s3 = e.r64f(esi + 0x120u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x108u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, e.r64f(esi + 0xf8u));
    s4 = e.r64f(esi + 0x100u);
    s1 = ext_add<PC>(s1, s4);
    s4 = e.r64f(esi + 0x108u);
    s2 = ext_add<PC>(s2, s4);
    e.w64f(esi + 0x1c0u, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x1c8u, s2);
    e.w64f(esi + 0x1d0u, s1);
    s1 = e.r64f(esi + 0x170u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x158u));
    s2 = e.r64f(esi + 0x178u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x160u));
    s3 = e.r64f(esi + 0x180u);
    s3 = ext_sub<PC>(s3, e.r64f(esi + 0x168u));
    { Extended T = s3; s3 = s1; s1 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s2; s2 = T; }
    s3 = ext_mul<PC>(s3, s0);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_mul<PC>(s0, s3);
    s2 = ext_add<PC>(s2, e.r64f(esi + 0x158u));
    s3 = e.r64f(esi + 0x160u);
    s1 = ext_add<PC>(s1, s3);
    s3 = e.r64f(esi + 0x168u);
    s0 = ext_add<PC>(s0, s3);
    e.w64f(esi + 0x1d8u, s2);
    e.tick(); goto L_c529cf;
L_c52fb9:;
    s0 = e.r64f(esi + 0xf8u);
    e.w64f(esi + 0x1c0u, s0);
    s0 = e.r64f(esi + 0x100u);
    e.w64f(esi + 0x1c8u, s0);
    s0 = e.r64f(esi + 0x108u);
    e.w64f(esi + 0x1d0u, s0);
    s0 = e.r64f(esi + 0x158u);
    e.w64f(esi + 0x1d8u, s0);
    s0 = e.r64f(esi + 0x160u);
    e.w64f(esi + 0x1e0u, s0);
    s0 = e.r64f(esi + 0x168u);
    e.w64f(esi + 0x1e8u, s0);
L_c53001:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    eax = 0x1u;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x64u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc44000 Dyn_ProfileNode_Construct: 46 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c44000(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc81f2u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x1cu);
    ebx = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, ebx);
    e.w32(esi + 0xcu, ebx);
    edi = esi + 0x10u;
    e.sw32(esp + 0x18u, ebx);
    eax = edx;
    e.w32(edi + 0x18u, 0xfu);
    e.w32(edi + 0x14u, ebx);
    e.w8(edi + 0x4u, (u8)ebx);
    ebp = eax + 0x1u;
L_c44041:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ebx); u8 R = (u8)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c44041; }
    eax = (u32)(eax - ebp);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    ecx = edi;
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc44055u); CallRet r = e.call(0x408720u, ecx, A, 2, RET_EAX, edx); e.popchk(0xc44055u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // BSP_CharacterString_AssignCounted
    eax = e.sr32(esp + 0x24u);
    ecx = e.sr32(esp + 0x10u);
    e.w32(esi + 0x2cu, eax);
    edi = e.sr32(esp); esp += 4;
    e.w32(esi + 0x38u, ebx);
    e.w32(esi + 0x3cu, ebx);
    e.w32(esi + 0x40u, ebx);
    e.w32(esi + 0x30u, ebx);
    e.w32(esi + 0x34u, ebx);
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xc55fc0 Dyn_Body_RecomputeLocalAABB: 359 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c55fc0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    x0 = X{{e.r32(0xd7a248u), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x0.u[0]);
    e.w32(esi + 0x3cu, x0.u[0]);
    e.w32(esi + 0x40u, x0.u[0]);
    x0 = X{{e.r32(0xd7a244u), 0u, 0u, 0u}};
    esp = (u32)(esp - 0x54u);
    e.w32(esi + 0x44u, x0.u[0]);
    e.w32(esi + 0x48u, x0.u[0]);
    e.w32(esi + 0x4cu, x0.u[0]);
    ecx = e.r32(esi + 0x70u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    if (zf) goto L_c56182;
    edi = edi;
L_c56000:;
    s0 = ld(e.rf(ecx + 0xcu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.rf(esi + 0x38u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c5601f;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x0.u[0]);
L_c5601f:;
    s0 = ld(e.rf(ecx + 0x10u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.rf(esi + 0x3cu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c5603e;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x3cu, x0.u[0]);
L_c5603e:;
    s0 = ld(e.rf(ecx + 0x14u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.rf(esi + 0x40u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c5605d;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x40u, x0.u[0]);
L_c5605d:;
    s0 = ld(e.rf(ecx + 0xcu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    s1 = ld(e.srf(esp + 0xcu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c5607c;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x44u, x0.u[0]);
L_c5607c:;
    s0 = ld(e.rf(ecx + 0x10u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s1 = ld(e.srf(esp + 0xcu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c5609b;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x48u, x0.u[0]);
L_c5609b:;
    s0 = ld(e.rf(ecx + 0x14u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    s1 = ld(e.srf(esp + 0xcu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c560ba;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x4cu, x0.u[0]);
L_c560ba:;
    s0 = ld(e.rf(ecx + 0x18u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.rf(esi + 0x38u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c560d9;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x38u, x0.u[0]);
L_c560d9:;
    s0 = ld(e.rf(ecx + 0x1cu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.rf(esi + 0x3cu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c560f8;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x3cu, x0.u[0]);
L_c560f8:;
    s0 = ld(e.rf(ecx + 0x20u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s1 = ld(e.rf(esi + 0x40u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c56117;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x40u, x0.u[0]);
L_c56117:;
    s0 = ld(e.rf(ecx + 0x18u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x44u));
    s1 = ld(e.srf(esp + 0xcu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c56136;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x44u, x0.u[0]);
L_c56136:;
    s0 = ld(e.rf(ecx + 0x1cu));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x48u));
    s1 = ld(e.srf(esp + 0xcu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c56155;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x48u, x0.u[0]);
L_c56155:;
    s0 = ld(e.rf(ecx + 0x20u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(esi + 0x4cu));
    s1 = ld(e.srf(esp + 0xcu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c56174;
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(esi + 0x4cu, x0.u[0]);
L_c56174:;
    ecx = e.r32(ecx + 0x208u);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c56000; }
L_c56182:;
    { u8 A = e.r8(esi + 0x50u), B = (u8)(0x8u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5643c;
    s0 = ld(e.rf(esi + 0x38u));
    eax = e.r32(esi);
    e.swf(esp + 0x10u, st32(s0));
    edi = e.r32(esi + 0x60u);
    s0 = ld(e.rf(esi + 0x44u));
    ebx = e.r32(eax + 0x444u);
    s1 = ld(e.srf(esp + 0x10u));
    edi = (u32)(edi + 0x4u);
    s2 = s1;
    s0 = ext_add<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.rf(esi + 0x3cu));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x48u));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s2 = ld(e.rf(esi + 0x40u));
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(esi + 0x4cu));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = e.r64f(0xd7a280u);
    s3 = ext_mul<PC>(s3, s4);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.srf(esp + 0x18u));
    s4 = ext_mul<PC>(s4, s3);
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x1cu));
    s4 = ext_mul<PC>(s4, s3);
    e.swf(esp + 0x28u, st32(s4));
    s4 = ld(e.rf(esi + 0x44u));
    s0 = ext_sub<PC>(s4, s0);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.rf(esi + 0x48u));
    s1 = ext_sub<PC>(s3, s1);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x18u, st32(s2));
    s1 = ext_sub<PC>(ld(e.rf(esi + 0x4cu)), s1);
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x14u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.srf(esp + 0x18u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x30u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.srf(esp + 0x1cu)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(esi + 0x8u));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(esi + 0x14u));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s4 = ld(e.srf(esp + 0x20u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(esi + 0x20u));
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(esi + 0x2cu)));
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.rf(esi + 0xcu));
    e.swf(esp + 0xcu, st32(s4));
    s4 = ld(e.rf(esi + 0x18u));
    s4 = ext_mul<PC>(s4, s1);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s5 = ld(e.srf(esp + 0x10u));
    s5 = ext_mul<PC>(s5, s0);
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.rf(esi + 0x24u));
    s5 = ext_mul<PC>(s5, s3);
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(esi + 0x30u)));
    e.swf(esp + 0x28u, st32(s4));
    s4 = ld(e.rf(esi + 0x10u));
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.rf(esi + 0x1cu));
    s1 = ext_mul<PC>(s1, s4);
    s4 = ld(e.srf(esp + 0x14u));
    s0 = ext_mul<PC>(s0, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s3);
    s3 = ld(e.rf(esi + 0x28u));
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s2);
    s1 = ext_add<PC>(s1, ld(e.rf(esi + 0x34u)));
    e.swf(esp + 0x2cu, st32(s1));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc562ccu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc562ccu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x38u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc562ddu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc562ddu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x3cu, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc562eeu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc562eeu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x40u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc562feu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc562feu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x44u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5630eu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5630eu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x48u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5631eu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5631eu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x4cu, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x20u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5632eu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5632eu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x50u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5633eu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5633eu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x54u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(esi + 0x28u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5634eu); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc5634eu, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x58u, st32(s0));
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x30u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x2cu));
    s3 = s2;
    s3 = ext_mul<PC>(s3, ld(e.srf(esp + 0x38u)));
    s0 = ext_add<PC>(s0, s3);
    s3 = ld(e.srf(esp + 0x50u));
    s4 = ld(e.srf(esp + 0x34u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x2cu, st32(s3));
    s3 = ld(e.srf(esp + 0x48u));
    s3 = ext_mul<PC>(s3, s1);
    s4 = ld(e.srf(esp + 0x3cu));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.srf(esp + 0x54u));
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x30u, st32(s3));
    s3 = ld(e.srf(esp + 0x4cu));
    s1 = ext_mul<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, ld(e.srf(esp + 0x40u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.srf(esp + 0x58u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x2cu));
    s3 = s2;
    s1 = ext_sub<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x14u, st32(s2));
    ecx = e.sr32(esp + 0x14u);
    s2 = ld(e.srf(esp + 0x24u));
    e.w32(edi, ecx);
    s3 = s2;
    s4 = ld(e.srf(esp + 0x30u));
    s5 = s4;
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x18u, st32(s4));
    edx = e.sr32(esp + 0x18u);
    s4 = ld(e.srf(esp + 0x28u));
    e.w32(edi + 0x4u, edx);
    s5 = s4;
    s6 = ld(e.srf(esp + 0x34u));
    s7 = s6;
    s5 = ext_sub<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x1cu, st32(s6));
    eax = e.sr32(esp + 0x1cu);
    { Extended T = s5; s5 = s1; s1 = T; }
    e.w32(edi + 0x8u, eax);
    s0 = ext_add<PC>(s0, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    e.swf(esp + 0x2cu, st32(s4));
    ecx = e.sr32(esp + 0x2cu);
    e.w32(edi + 0xcu, ecx);
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0x30u, st32(s2));
    edx = e.sr32(esp + 0x30u);
    e.w32(edi + 0x10u, edx);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x34u, st32(s0));
    eax = e.sr32(esp + 0x34u);
    e.w32(edi + 0x14u, eax);
    ecx = e.r32(ebx + 0xacu);
    edx = e.r32(ecx);
    eax = e.r32(esi + 0x60u);
    edx = e.r32(edx + 0x8u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5643cu); CallRet r = e.call(edx, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5643cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // 
L_c5643c:;
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc4f140 Dyn_LCPSolver2_BuildConstraintRows: 1244 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c4f140(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x19cu);
    eax = e.sr32(esp + 0x1a0u);
    ecx = e.r32(eax + 0xea68u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.w32(eax + 0x4u, 0x1u);
    edx = e.r32(ecx + 0x4u);
    ecx = 0u;
    { u32 A = edx, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0xe0u, edx);
    e.w32(eax + 0xeac4u, edx);
    e.sw32(esp + 0xa8u, ecx);
    if ((zf||sf!=of)) goto L_c50303;
    x1 = X{{0u, 0u, 0u, 0u}};
    x3 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    e.sw32(esp + 0x6cu, ecx);
    edi = edi;
L_c4f190:;
    edx = e.r32(eax + 0xea68u);
    edx = e.r32(edx);
    esi = e.r32(edx + ecx * 4);
    edx = e.r32(esi + 0xccu);
    { u8 A = e.r8(edx + 0x50u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edi = e.r32(eax);
    edi = e.r32(edi + 0x2cu);
    ebp = e.r32(edx + 0x4u);
    e.sw32(esp + 0x60u, esi);
    esi = e.r32(esi + 0xd0u);
    ebx = e.r32(esi + 0x4u);
    e.sw32(esp + 0x64u, edx);
    e.sw32(esp + 0x8cu, esi);
    e.sw32(esp + 0x24u, edi);
    if (zf) goto L_c4f1db;
    e.w32(edx + 0x5cu, 0x0u);
    edi = e.r32(eax + 0x4u);
    e.w32(eax + edi * 4 + 0x8u, edx);
    goto L_c4f1f4;
L_c4f1db:;
    { u32 A = e.r32(edx + 0x58u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4f1f8;
    e.w32(edx + 0x58u, edi);
    edi = e.r32(eax + 0x4u);
    e.w32(edx + 0x5cu, edi);
    edi = e.r32(eax + 0x4u);
    e.w32(eax + edi * 4 + 0x8u, edx);
    e.w32(eax + 0x4u, (u32)(e.r32(eax + 0x4u) + 0x1u));
L_c4f1f4:;
    edi = e.sr32(esp + 0x24u);
L_c4f1f8:;
    { u8 A = e.r8(esi + 0x50u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4f20e;
    e.w32(esi + 0x5cu, 0x0u);
    edi = e.r32(eax + 0x4u);
    e.w32(eax + edi * 4 + 0x8u, esi);
    goto L_c4f227;
L_c4f20e:;
    { u32 A = e.r32(esi + 0x58u), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4f227;
    e.w32(esi + 0x58u, edi);
    edi = e.r32(eax + 0x4u);
    e.w32(esi + 0x5cu, edi);
    edi = e.r32(eax + 0x4u);
    e.w32(eax + edi * 4 + 0x8u, esi);
    e.w32(eax + 0x4u, (u32)(e.r32(eax + 0x4u) + 0x1u));
L_c4f227:;
    edx = e.r32(edx + 0x5cu);
    esi = e.r32(esi + 0x5cu);
    edi = e.r32(eax + 0xea7cu);
    e.w16(edi + ecx * 4, (u16)edx);
    edi = e.r32(eax + 0xea7cu);
    e.w16(edi + ecx * 4 + 0x2u, (u16)esi);
    edi = e.r32(eax + 0xea98u);
    e.w16(edi + ecx * 4, (u16)edx);
    edx = e.r32(eax + 0xea98u);
    e.w16(edx + ecx * 4 + 0x2u, (u16)esi);
    esi = e.sr32(esp + 0x6cu);
    edi = e.r32(eax + 0xea84u);
    edx = e.sr32(esp + 0x60u);
    edi = (u32)(edi + esi);
    e.sw32(esp + 0x38u, edi);
    edi = e.r32(eax + 0xea9cu);
    edi = (u32)(edi + esi);
    edx = (u32)(edx + 0x8u);
    e.sw32(esp + 0x24u, edi);
    edi = e.r32(eax + 0xeaa0u);
    edi = (u32)(edi + esi);
    e.sw32(esp + 0x30u, edx);
    edx = e.r32(eax + 0xea80u);
    edx = (u32)(edx + esi);
    esi = e.sr32(esp + 0x60u);
    esi = e.r32(esi + 0xc8u);
    e.sw32(esp + 0x2cu, edi);
    edi = e.r32(eax + 0xea88u);
    e.w32(edi + ecx * 4, esi);
    edi = e.r32(eax + 0xeaa4u);
    e.w32(edi + ecx * 4, esi);
    edi = e.sr32(esp + 0x60u);
    s0 = ld(e.rf(edi));
    e.sw32(esp + 0x28u, esi);
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = e.r32(eax + 0xeab0u);
    e.wf(esi + ecx * 4, st32(s0));
    if ((zf||sf!=of)) goto L_c502e4;
    eax = e.sr32(esp + 0x30u);
    eax = (u32)(eax + 0x14u);
    e.sw32(esp + 0x34u, eax);
    eax = e.sr32(esp + 0x38u);
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    esi = e.sr32(esp + 0x24u);
    e.sw32(esp + 0x48u, ecx);
    ecx = e.sr32(esp + 0x2cu);
    ecx = (u32)(ecx + 0x28u);
    e.sw32(esp + 0xacu, ecx);
    ecx = eax + 0x14u;
    eax = (u32)(eax - edx);
    e.sw32(esp + 0xb0u, eax);
    eax = e.sr32(esp + 0x24u);
    eax = (u32)(eax - edx);
    e.sw32(esp + 0x5cu, eax);
    eax = e.sr32(esp + 0x2cu);
    eax = (u32)(eax - edx);
    e.sw32(esp + 0x94u, eax);
    eax = e.sr32(esp + 0x24u);
    edi = edx + 0x10u;
    edx = e.sr32(esp + 0x38u);
    eax = (u32)(eax - edx);
    e.sw32(esp + 0x38u, eax);
    eax = e.sr32(esp + 0x2cu);
    eax = (u32)(eax - edx);
    edx = e.sr32(esp + 0x28u);
    e.sw32(esp + 0xa4u, eax);
    eax = e.sr32(esp + 0x2cu);
    esi = (u32)(esi + 0x1cu);
    eax = (u32)(eax - e.sr32(esp + 0x24u));
    e.sw32(esp + 0x58u, ecx);
    e.sw32(esp + 0xc0u, eax);
    e.sw32(esp + 0x90u, edx);
    goto L_c4f364;
L_c4f360:;
    ecx = e.sr32(esp + 0x58u);
L_c4f364:;
    edx = e.sr32(esp + 0x34u);
    eax = e.sr32(esp + 0x64u);
    s0 = ld(e.rf(edx - 0x4u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edx - 0x8u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.rf(eax + 0x8u));
    s3 = ld(e.srf(esp + 0x28u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x20u));
    s4 = ld(e.srf(esp + 0x24u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0x190u, st32(s3));
    s3 = s0;
    s3 = ext_mul<PC>(s3, ld(e.rf(eax + 0xcu)));
    s4 = ld(e.rf(eax + 0x18u));
    s4 = ext_mul<PC>(s4, s1);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x24u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0x194u, st32(s3));
    s3 = ld(e.rf(eax + 0x1cu));
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.rf(eax + 0x10u));
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x28u)));
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_add<PC>(s0, ld(e.rf(eax + 0x34u)));
    eax = e.sr32(esp + 0x8cu);
    e.swf(esp + 0x198u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(edx + 0xcu));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s2 = ld(e.rf(eax + 0x14u));
    s3 = ld(e.srf(esp + 0x28u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x20u)));
    s2 = ext_add<PC>(s2, s4);
    s4 = ld(e.rf(eax + 0x2cu));
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0xf0u, st32(s3));
    s3 = ld(e.rf(eax + 0xcu));
    s3 = ext_mul<PC>(s3, s0);
    s4 = s1;
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x18u)));
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x24u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0xf4u, st32(s3));
    s3 = ld(e.rf(eax + 0x10u));
    s0 = ext_mul<PC>(s0, s3);
    s3 = ld(e.rf(eax + 0x1cu));
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(eax + 0x28u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_add<PC>(s0, ld(e.rf(eax + 0x34u)));
    eax = e.sr32(esp + 0x1b0u);
    e.swf(esp + 0xf8u, st32(s0));
    s0 = ld(e.rf(edx + 0x10u));
    edx = e.r32(eax);
    s0 = ext_mul<PC>(s0, ld(e.rf(edx + 0x20u)));
    eax = e.r32(eax + 0xeab4u);
    edx = e.sr32(esp + 0x48u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(edx + eax, st32(s0));
    eax = e.sr32(esp + 0x1b0u);
    edx = e.r32(eax + 0xeab8u);
    eax = e.sr32(esp + 0x34u);
    s0 = ld(e.rf(eax + 0x14u));
    eax = e.sr32(esp + 0x48u);
    e.wf(eax + edx, st32(s0));
    eax = e.sr32(esp + 0x1b0u);
    edx = e.sr32(esp + 0x34u);
    x0 = X{{e.r32(edx + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    eax = e.r32(eax);
    x2 = X{{e.r32(eax + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0xd0u, x0.u[0]);
    e.sw32(esp + 0x138u, x2.u[0]);
    if ((cf||zf)) goto L_c4f4eb;
    e.sw32(esp + 0x68u, x1.u[0]);
    goto L_c4f50d;
L_c4f4eb:;
    s0 = ld(e.srf(esp + 0x138u));
    s1 = ld(e.srf(esp + 0xd0u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4f507;
    e.sw32(esp + 0x68u, x2.u[0]);
    goto L_c4f50d;
L_c4f507:;
    e.sw32(esp + 0x68u, x0.u[0]);
L_c4f50d:;
    eax = e.sr32(esp + 0x64u);
    s0 = ld(e.srf(esp + 0x190u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x2cu)));
    x0 = x3;
    e.swf(esp + 0x70u, st32(s0));
    s0 = ld(e.srf(esp + 0x194u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.srf(esp + 0x198u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x34u)));
    eax = e.sr32(esp + 0x8cu);
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0xf0u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0x98u, st32(s0));
    s0 = ld(e.srf(esp + 0xf4u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0x9cu, st32(s0));
    s0 = ld(e.srf(esp + 0xf8u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x34u)));
    eax = e.sr32(esp + 0x30u);
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax)));
    e.sw32(esp + 0x148u, x0.u[0]);
    e.swf(esp + 0xa0u, st32(s0));
    eax = e.sr32(esp + 0x148u);
    s0 = ld(e.srf(esp + 0x70u));
    x0 = x3;
    s1 = s0;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(edx - 0x10u)));
    s1 = -s1;
    x3.u[0] = bitsf(fbits(x3.u[0]) - fbits(e.r32(edx - 0xcu)));
    e.swf(esp + 0x108u, st32(s1));
    e.w32(edi - 0x10u, eax);
    s1 = ld(e.srf(esp + 0x74u));
    e.sw32(esp + 0x14cu, x0.u[0]);
    s2 = s1;
    eax = e.sr32(esp + 0x14cu);
    s2 = -s2;
    e.w32(edi - 0xcu, eax);
    e.swf(esp + 0x10cu, st32(s2));
    e.sw32(esp + 0x150u, x3.u[0]);
    s2 = ld(e.srf(esp + 0x78u));
    eax = e.sr32(esp + 0x150u);
    s2 = -s2;
    e.w32(edi - 0x8u, eax);
    e.swf(esp + 0x110u, st32(s2));
    eax = e.sr32(esp + 0x30u);
    s2 = ld(e.srf(esp + 0x10cu));
    s3 = s2;
    s3 = ext_mul<PC>(s3, ld(e.rf(edx - 0xcu)));
    s4 = ld(e.srf(esp + 0x110u));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.rf(edx - 0x10u)));
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.wf(edi - 0x4u, st32(s4));
    s3 = ext_mul<PC>(s3, ld(e.rf(eax)));
    s4 = ld(e.srf(esp + 0x108u));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.rf(edx - 0xcu)));
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.wf(edi, st32(s4));
    s3 = ext_mul<PC>(s3, ld(e.rf(edx - 0x10u)));
    s4 = ld(e.rf(eax));
    s2 = ext_mul<PC>(s2, s4);
    s2 = ext_sub<PC>(s3, s2);
    e.wf(edi + 0x4u, st32(s2));
    eax = e.r32(eax);
    s2 = ld(e.srf(esp + 0x9cu));
    e.w32(edi + 0x8u, eax);
    eax = e.sr32(esp + 0x30u);
    s3 = s2;
    eax = e.r32(eax + 0x4u);
    e.w32(edi + 0xcu, eax);
    eax = e.sr32(esp + 0x30u);
    eax = e.r32(eax + 0x8u);
    e.w32(edi + 0x10u, eax);
    s3 = ext_mul<PC>(s3, ld(e.rf(edx - 0xcu)));
    s4 = ld(e.srf(esp + 0xa0u));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.rf(edx - 0x10u)));
    eax = e.sr32(esp + 0x30u);
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.wf(edi + 0x14u, st32(s4));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(eax)));
    s5 = ld(e.srf(esp + 0x98u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.rf(edx - 0xcu)));
    s4 = ext_sub<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.wf(edi + 0x18u, st32(s5));
    s5 = ld(e.rf(edx - 0x10u));
    s5 = ext_mul<PC>(s5, s4);
    s6 = s2;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax)));
    s5 = ext_sub<PC>(s5, s6);
    e.wf(edi + 0x1cu, st32(s5));
    s5 = ld(e.rf(ebp + 0x50u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(edi - 0x10u));
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x178u, st32(s6));
    eax = e.sr32(esp + 0x178u);
    s6 = ld(e.rf(edi - 0xcu));
    s6 = ext_mul<PC>(s6, s5);
    e.swf(esp + 0x17cu, st32(s6));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi - 0x8u)));
    e.w32(ecx - 0x14u, eax);
    eax = e.sr32(esp + 0x17cu);
    e.w32(ecx - 0x10u, eax);
    e.swf(esp + 0x180u, st32(s5));
    eax = e.sr32(esp + 0x180u);
    e.w32(ecx - 0xcu, eax);
    s5 = ld(e.rf(ebp + 0x6cu));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi)));
    eax = e.sr32(esp + 0xb0u);
    s6 = ld(e.rf(ebp + 0x60u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi - 0x4u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x78u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x4u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx - 0x8u, st32(s5));
    s5 = ld(e.rf(ebp + 0x64u));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi - 0x4u)));
    s6 = ld(e.rf(ebp + 0x70u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x7cu));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x4u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(eax + edi, st32(s5));
    s5 = ld(e.rf(ebp + 0x68u));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi - 0x4u)));
    s6 = ld(e.rf(ebp + 0x74u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x80u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x4u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx, st32(s5));
    s5 = ld(e.rf(ebx + 0x50u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(edi + 0x8u));
    s6 = ld(e.srf(esp + 0x14u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x120u, st32(s6));
    eax = e.sr32(esp + 0x120u);
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0xcu)));
    e.swf(esp + 0x124u, st32(s6));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi + 0x10u)));
    e.w32(ecx + 0x4u, eax);
    e.swf(esp + 0x128u, st32(s5));
    eax = e.sr32(esp + 0x124u);
    e.w32(ecx + 0x8u, eax);
    eax = e.sr32(esp + 0x128u);
    e.w32(ecx + 0xcu, eax);
    s5 = ld(e.rf(ebx + 0x6cu));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi + 0x18u)));
    s6 = ld(e.rf(ebx + 0x60u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x14u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebx + 0x78u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x1cu)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x10u, st32(s5));
    s5 = ld(e.rf(ebx + 0x64u));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi + 0x14u)));
    s6 = ld(e.rf(ebx + 0x70u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebx + 0x7cu));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x1cu)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x14u, st32(s5));
    s5 = ld(e.rf(ebx + 0x68u));
    s5 = ext_mul<PC>(s5, ld(e.rf(edi + 0x14u)));
    s6 = ld(e.rf(ebx + 0x74u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebx + 0x80u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x1cu)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx + 0x18u, st32(s5));
    s5 = ld(e.rf(ebp + 0x10u));
    e.swf(esp + 0x2cu, st32(s5));
    s5 = ld(e.rf(ebp + 0x14u));
    e.swf(esp + 0x28u, st32(s5));
    s5 = ld(e.srf(esp + 0x78u));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x2cu)));
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x28u)));
    s5 = ext_sub<PC>(s5, s6);
    e.swf(esp + 0xe4u, st32(s5));
    s5 = ld(e.rf(ebp + 0xcu));
    e.swf(esp + 0x24u, st32(s5));
    s5 = s0;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x28u)));
    s6 = ld(e.srf(esp + 0x78u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x24u)));
    s5 = ext_sub<PC>(s5, s6);
    e.swf(esp + 0xe8u, st32(s5));
    s5 = ld(e.srf(esp + 0x24u));
    s1 = ext_mul<PC>(s1, s5);
    s5 = ld(e.srf(esp + 0x2cu));
    s0 = ext_mul<PC>(s0, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s0 = ext_sub<PC>(s4, s0);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0xecu, st32(s3));
    s3 = ld(e.rf(ebx + 0x10u));
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.rf(ebx + 0x14u));
    e.swf(esp + 0x28u, st32(s3));
    s3 = s0;
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s2;
    s6 = ld(e.srf(esp + 0x28u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_sub<PC>(s6, s5);
    e.swf(esp + 0x160u, st32(s5));
    s5 = ld(e.rf(ebx + 0xcu));
    e.swf(esp + 0x14u, st32(s5));
    s5 = s1;
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s0 = ext_mul<PC>(s0, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s0 = ext_sub<PC>(s5, s0);
    { Extended T = s4; s4 = s0; s0 = T; }
    eax = e.sr32(esp + 0x1b0u);
    e.swf(esp + 0x164u, st32(s4));
    eax = e.r32(eax);
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.swf(esp + 0x168u, st32(s0));
    s0 = ld(e.rf(ebx));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x160u));
    s1 = ld(e.srf(esp + 0x14u));
    s2 = s1;
    s0 = ext_add<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0xc4u, st32(s1));
    s1 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x14u, st32(s1));
    s1 = ld(e.srf(esp + 0x164u));
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s2;
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0xc8u, st32(s2));
    s2 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x14u, st32(s2));
    s2 = ld(e.srf(esp + 0x168u));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0xccu, st32(s3));
    s3 = ld(e.rf(ebp));
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0xc4u));
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0xd4u, st32(s4));
    s4 = ld(e.rf(ebp + 0x4u));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0xc8u));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0xd8u, st32(s4));
    s4 = ld(e.rf(ebp + 0x8u));
    e.swf(esp + 0x2cu, st32(s4));
    s4 = ld(e.srf(esp + 0xccu));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0xdcu, st32(s4));
    s4 = ld(e.srf(esp + 0xd4u));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0xe4u)));
    e.swf(esp + 0x7cu, st32(s4));
    s4 = ld(e.srf(esp + 0xd8u));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0xe8u)));
    e.swf(esp + 0x80u, st32(s4));
    s4 = ld(e.srf(esp + 0xdcu));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0xecu)));
    e.swf(esp + 0x84u, st32(s4));
    s4 = ld(e.rf(eax + 0x18u));
    eax = e.sr32(esp + 0x30u);
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x68u)));
    s4 = ext_div<PC>(s4, ld(e.srf(esp + 0x1b4u)));
    e.swf(esp + 0x18u, st32(s4));
    s4 = ld(e.srf(esp + 0x80u));
    s4 = ext_mul<PC>(s4, ld(e.rf(edx - 0x10u)));
    s5 = ld(e.srf(esp + 0x7cu));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax)));
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x84u));
    s5 = ext_mul<PC>(s5, ld(e.rf(edx - 0xcu)));
    edx = e.sr32(esp + 0x60u);
    s4 = ext_add<PC>(s4, s5);
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.srf(esp + 0x14u));
    s4 = ext_mul<PC>(s4, ld(e.rf(edx + 0x4u)));
    s4 = ext_add<PC>(s4, e.r64f(0xd7a270u));
    e.swf(esp + 0x28u, st32(s4));
    s4 = ld(e.srf(esp + 0x28u));
    s5 = 0.0;
    { Extended A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4f9e6;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x88u, x0.u[0]);
    goto L_c4f9ef;
L_c4f9e6:;
    e.sw32(esp + 0x88u, x1.u[0]);
L_c4f9ef:;
    s4 = ld(e.srf(esp + 0x88u));
    eax = e.sr32(esp + 0x1b0u);
    s4 = -s4;
    edx = e.r32(eax + 0xea90u);
    s5 = ld(e.rf(ebp + 0x10u));
    eax = e.sr32(esp + 0x48u);
    s5 = ext_mul<PC>(s5, ld(e.rf(edi)));
    x0 = X{{e.sr32(esp + 0x18u), 0u, 0u, 0u}};
    s6 = ld(e.rf(ebp + 0xcu));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi - 0x4u)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x4u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0x14u));
    s6 = ld(e.rf(edi - 0xcu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x24u)));
    s7 = ld(e.rf(edi - 0x10u));
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_add<PC>(s3, s6);
    s6 = ld(e.rf(edi - 0x8u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x2cu)));
    s3 = ext_add<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0x14u));
    s3 = ext_add<PC>(s3, s5);
    s5 = ld(e.rf(edi + 0x8u));
    s0 = ext_mul<PC>(s0, s5);
    s5 = ld(e.rf(edi + 0xcu));
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s4);
    s4 = ld(e.rf(edi + 0x10u));
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0x14u, st32(s2));
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0x14u)));
    s2 = ld(e.rf(ebx + 0x10u));
    s2 = ext_mul<PC>(s2, ld(e.rf(edi + 0x18u)));
    s3 = ld(e.rf(ebx + 0xcu));
    s3 = ext_mul<PC>(s3, ld(e.rf(edi + 0x14u)));
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(ebx + 0x14u));
    s3 = ext_mul<PC>(s3, ld(e.rf(edi + 0x1cu)));
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0x14u, st32(s2));
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0x14u)));
    s0 = ext_sub<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.wf(eax + edx, st32(s0));
    edx = e.sr32(esp + 0x1b0u);
    edx = e.r32(edx + 0xea94u);
    e.w32(eax + edx, x0.u[0]);
    s0 = ld(e.rf(ecx - 0x10u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi - 0xcu)));
    edx = e.sr32(esp + 0xb0u);
    s1 = ld(e.rf(edi - 0x10u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx - 0x14u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ecx - 0xcu));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi - 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.rf(edi - 0x4u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx - 0x8u)));
    s2 = ld(e.rf(edi));
    s2 = ext_mul<PC>(s2, ld(e.rf(edx + edi)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(edi + 0x4u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ecx)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = ld(e.rf(ecx + 0x8u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0xcu)));
    s2 = ld(e.rf(edi + 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ecx + 0x4u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0xcu));
    s2 = ext_mul<PC>(s2, ld(e.rf(edi + 0x10u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = ld(e.rf(ecx + 0x14u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x18u)));
    s2 = ld(e.rf(edi + 0x14u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ecx + 0x10u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x18u));
    ecx = e.sr32(esp + 0x1b0u);
    s2 = ext_mul<PC>(s2, ld(e.rf(edi + 0x1cu)));
    edx = e.r32(ecx + 0xea8cu);
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(eax + edx, st32(s0));
    ecx = e.r32(ecx + 0xeabcu);
    edx = e.sr32(esp + 0x30u);
    e.w32(eax + ecx, x1.u[0]);
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x14u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x18u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4fb66u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4fb66u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    eax = e.sr32(esp + 0x34u);
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(eax - 0x10u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x28u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4fb82u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4fb82u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x28u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4fba8;
    x0 = X{{e.sr32(esp + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0x2cu, x0.u[0]);
    e.sw32(esp + 0x24u, 0x1u);
L_c4fba8:;
    s0 = ld(e.srf(esp + 0x2cu));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    ecx = e.sr32(esp + 0x38u);
    e.sw64f(esp + 0x1cu, s0);
    s0 = ld(e.rf(ecx - 0xcu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4fbc0u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4fbc0u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s1 = e.sr64f(esp + 0x18u);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4fbd4;
    e.sw32(esp + 0x24u, 0x2u);
L_c4fbd4:;
    ecx = e.sr32(esp + 0x24u);
    edx = e.sr32(esp + 0x30u);
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    eax = 0x1u;
    { u32 A = eax; eax = A << (ecx & 31); }
    ecx = e.r32(edx);
    e.sw32(esp + 0x4cu, ecx);
    ecx = e.r32(edx + 0x4u);
    edx = e.r32(edx + 0x8u);
    e.sw32(esp + 0x54u, edx);
    e.sw32(esp + 0x50u, ecx);
    eax = (u32)(eax & 0x3u);
    ecx = e.sr32(esp + eax * 4 + 0x4cu);
    edx = esp + eax * 4 + 0x4cu;
    e.sw32(esp + 0x18u, eax);
    eax = e.sr32(esp + 0x24u);
    e.sw32(esp + eax * 4 + 0x4cu, (u32)(e.sr32(esp + eax * 4 + 0x4cu) ^ ecx));
    ecx = e.sr32(esp + eax * 4 + 0x4cu);
    e.w32(edx, (u32)(e.r32(edx) ^ ecx));
    edx = e.r32(edx);
    e.sw32(esp + eax * 4 + 0x4cu, (u32)(e.sr32(esp + eax * 4 + 0x4cu) ^ edx));
    ecx = e.sr32(esp + 0x18u);
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + eax * 4 + 0x4cu)));
    eax = esp + eax * 4 + 0x4cu;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    e.w32(eax, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx & 0x3u);
    e.sw32(esp + edx * 4 + 0x50u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x54u));
    s1 = ld(e.srf(esp + 0x50u));
    s2 = ld(e.srf(esp + 0x58u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x1cu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4fc74u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4fc74u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x18u, st32(s0));
    eax = e.sr32(esp + 0x34u);
    s0 = ld(e.srf(esp + 0x4cu));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.srf(esp + 0x50u));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s0 = ext_div<PC>(ld(e.srf(esp + 0x54u)), s0);
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.rf(eax - 0xcu));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax - 0x10u));
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x50u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x18u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x54u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x28u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_sub<PC>(s5, s4);
    e.swf(esp + 0xb4u, st32(s4));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    s6 = ld(e.srf(esp + 0x4cu));
    s7 = s6;
    s2 = ext_mul<PC>(s2, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s2; s2 = T; }
    e.swf(esp + 0xb8u, st32(s5));
    s5 = s4;
    s1 = ext_mul<PC>(s1, s5);
    s5 = s0;
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_sub<PC>(s4, s2);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0xbcu, st32(s3));
    s3 = ld(e.srf(esp + 0xb8u));
    s4 = ld(e.srf(esp + 0x80u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0xb4u));
    s6 = ld(e.srf(esp + 0x7cu));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0xbcu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x84u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.srf(esp + 0xb4u));
    s6 = ld(e.srf(esp + 0x18u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0xfcu, st32(s6));
    s6 = ld(e.srf(esp + 0xb8u));
    s6 = ext_mul<PC>(s6, s5);
    e.swf(esp + 0x100u, st32(s6));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0xbcu)));
    e.swf(esp + 0x104u, st32(s5));
    s4 = ext_mul<PC>(s4, s0);
    s5 = s1;
    s3 = ext_mul<PC>(s3, s5);
    s3 = ext_add<PC>(s3, s4);
    s4 = s2;
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x84u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x18u));
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x114u, st32(s3));
    s3 = s1;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x118u, st32(s2));
    s0 = ext_mul<PC>(s0, s1);
    e.swf(esp + 0x11cu, st32(s0));
    s0 = ld(e.srf(esp + 0x114u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xfcu)));
    e.swf(esp + 0x3cu, st32(s0));
    s0 = ld(e.srf(esp + 0x100u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x118u)));
    e.swf(esp + 0x40u, st32(s0));
    s0 = ld(e.srf(esp + 0x104u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x11cu)));
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = ld(e.srf(esp + 0x44u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(0xd7a288u));
    s1 = ld(e.srf(esp + 0x18u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c4fe4f;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4fe25u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4fe25u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = ext_div<PC>(ld(e.srf(esp + 0x44u)), s0);
    e.swf(esp + 0x44u, st32(s0));
    goto L_c4fe69;
L_c4fe4f:;
    eax = e.sr32(esp + 0x4cu);
    ecx = e.sr32(esp + 0x50u);
    edx = e.sr32(esp + 0x54u);
    e.sw32(esp + 0x3cu, eax);
    e.sw32(esp + 0x40u, ecx);
    e.sw32(esp + 0x44u, edx);
L_c4fe69:;
    s0 = ld(e.srf(esp + 0x74u));
    x3 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s1 = s0;
    x0 = x3;
    s2 = ld(e.srf(esp + 0x44u));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x3cu)));
    s3 = s2;
    e.sw32(esp + 0x12cu, x0.u[0]);
    s1 = ext_mul<PC>(s1, s3);
    eax = e.sr32(esp + 0x12cu);
    s3 = ld(e.srf(esp + 0x78u));
    x0 = x3;
    s4 = s3;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x40u)));
    s5 = ld(e.srf(esp + 0x40u));
    e.sw32(esp + 0x130u, x0.u[0]);
    s6 = s5;
    ecx = e.sr32(esp + 0x130u);
    s4 = ext_mul<PC>(s4, s6);
    x0 = x3;
    { Extended T = s5; s5 = s1; s1 = T; }
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x44u)));
    e.sw32(esp + 0x134u, x0.u[0]);
    s4 = ext_sub<PC>(s5, s4);
    edx = e.sr32(esp + 0x134u);
    e.w32(esi - 0x1cu, eax);
    x0 = x3;
    e.swf(esp + 0x13cu, st32(s4));
    e.w32(esi - 0x18u, ecx);
    s4 = ld(e.srf(esp + 0x3cu));
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x13cu)));
    s5 = s4;
    e.sw32(esp + 0x154u, x0.u[0]);
    s3 = ext_mul<PC>(s3, s5);
    eax = e.sr32(esp + 0x154u);
    s5 = ld(e.srf(esp + 0x70u));
    e.w32(esi - 0x14u, edx);
    s6 = s5;
    e.w32(esi - 0x10u, eax);
    s6 = ext_mul<PC>(s6, s2);
    eax = e.sr32(esp + 0x3cu);
    e.w32(esi - 0x4u, eax);
    s3 = ext_sub<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.swf(esp + 0x140u, st32(s5));
    s5 = s1;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s4;
    s0 = ext_mul<PC>(s0, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s0 = ext_sub<PC>(s4, s0);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x144u, st32(s3));
    s3 = ld(e.srf(esp + 0x140u));
    s3 = -s3;
    e.swf(esp + 0x158u, st32(s3));
    ecx = e.sr32(esp + 0x158u);
    s3 = ld(e.srf(esp + 0x144u));
    e.w32(esi - 0xcu, ecx);
    s3 = -s3;
    ecx = e.sr32(esp + 0x40u);
    e.swf(esp + 0x15cu, st32(s3));
    edx = e.sr32(esp + 0x15cu);
    s3 = ld(e.srf(esp + 0x9cu));
    e.w32(esi - 0x8u, edx);
    s4 = s3;
    edx = e.sr32(esp + 0x44u);
    s4 = ext_mul<PC>(s4, s2);
    e.w32(esi, ecx);
    s5 = ld(e.srf(esp + 0xa0u));
    e.w32(esi + 0x4u, edx);
    s6 = s5;
    s6 = ext_mul<PC>(s6, s1);
    s4 = ext_sub<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x16cu, st32(s5));
    s4 = ext_mul<PC>(s4, s0);
    s5 = ld(e.srf(esp + 0x98u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_sub<PC>(s5, s2);
    eax = e.sr32(esp + 0x16cu);
    e.w32(esi + 0x8u, eax);
    { Extended T = s4; s4 = s2; s2 = T; }
    eax = e.sr32(esp + 0xacu);
    e.swf(esp + 0x170u, st32(s4));
    ecx = e.sr32(esp + 0x170u);
    e.w32(esi + 0xcu, ecx);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_mul<PC>(s1, s3);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.swf(esp + 0x174u, st32(s0));
    edx = e.sr32(esp + 0x174u);
    e.w32(esi + 0x10u, edx);
    s0 = ld(e.rf(ebp + 0x50u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(esi - 0x1cu)));
    e.swf(esp + 0x184u, st32(s1));
    ecx = e.sr32(esp + 0x184u);
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(esi - 0x18u)));
    e.swf(esp + 0x188u, st32(s1));
    edx = e.sr32(esp + 0x188u);
    s0 = ext_mul<PC>(s0, ld(e.rf(esi - 0x14u)));
    e.w32(eax - 0x28u, ecx);
    e.w32(eax - 0x24u, edx);
    edx = e.sr32(esp + 0x5cu);
    e.swf(esp + 0x18cu, st32(s0));
    ecx = e.sr32(esp + 0x18cu);
    e.w32(eax - 0x20u, ecx);
    s0 = ld(e.rf(ebp + 0x6cu));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + edx)));
    ecx = e.sr32(esp + 0x58u);
    s1 = ld(e.rf(esi - 0x10u));
    edx = e.sr32(esp + 0x38u);
    s1 = ext_mul<PC>(s1, ld(e.rf(ebp + 0x60u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebp + 0x78u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx + edx)));
    edx = e.sr32(esp + 0x5cu);
    s0 = ext_add<PC>(s0, s1);
    e.wf(eax - 0x1cu, st32(s0));
    s0 = ld(e.rf(ebp + 0x70u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + edx)));
    edx = e.sr32(esp + 0x38u);
    s1 = ld(e.rf(ebp + 0x64u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi - 0x10u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebp + 0x7cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx + edx)));
    edx = e.sr32(esp + 0x94u);
    s0 = ext_add<PC>(s0, s1);
    e.wf(edi + edx, st32(s0));
    edx = e.sr32(esp + 0x5cu);
    s0 = ld(e.rf(ebp + 0x74u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + edx)));
    edx = e.sr32(esp + 0x38u);
    s1 = ld(e.rf(ebp + 0x68u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi - 0x10u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebp + 0x80u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx + edx)));
    edx = e.sr32(esp + 0xa4u);
    s0 = ext_add<PC>(s0, s1);
    e.wf(ecx + edx, st32(s0));
    s0 = ld(e.rf(ebx + 0x50u));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(esi - 0x4u)));
    e.swf(esp + 0x19cu, st32(s1));
    edx = e.sr32(esp + 0x19cu);
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(esi)));
    e.swf(esp + 0x1a0u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(esi + 0x4u)));
    e.w32(eax - 0x10u, edx);
    e.swf(esp + 0x1a4u, st32(s0));
    edx = e.sr32(esp + 0x1a0u);
    e.w32(eax - 0xcu, edx);
    edx = e.sr32(esp + 0x1a4u);
    e.w32(eax - 0x8u, edx);
    s0 = ld(e.rf(ebx + 0x6cu));
    s0 = ext_mul<PC>(s0, ld(e.rf(esi + 0xcu)));
    edx = e.sr32(esp + 0x5cu);
    s1 = ld(e.rf(esi + 0x8u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ebx + 0x60u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebx + 0x78u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x10u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(eax - 0x4u, st32(s0));
    s0 = ld(e.rf(ebx + 0x70u));
    s0 = ext_mul<PC>(s0, ld(e.rf(esi + 0xcu)));
    s1 = ld(e.rf(ebx + 0x64u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebx + 0x7cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x10u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(eax, st32(s0));
    s0 = ld(e.rf(ebx + 0x74u));
    s0 = ext_mul<PC>(s0, ld(e.rf(esi + 0xcu)));
    s1 = ld(e.rf(ebx + 0x68u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebx + 0x80u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x10u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(eax + 0x4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x10u));
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + edx)));
    edx = e.sr32(esp + 0x38u);
    s1 = ld(e.rf(esi - 0x10u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ebp + 0xcu)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebp + 0x14u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx + edx)));
    ecx = e.sr32(esp + 0x1b0u);
    edx = e.r32(ecx + 0xeaacu);
    ecx = e.sr32(esp + 0x48u);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.rf(esi - 0x1cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(ebp)));
    s2 = ld(e.rf(esi - 0x18u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebp + 0x4u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ebp + 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(esi - 0x14u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = ld(e.rf(ebx + 0x4u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi)));
    s2 = ld(e.rf(esi - 0x4u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebx)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ebx + 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(esi + 0x4u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = ld(e.rf(ebx + 0x10u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0xcu)));
    s2 = ld(e.rf(esi + 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebx + 0xcu)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ebx + 0x14u));
    s2 = ext_mul<PC>(s2, ld(e.rf(esi + 0x10u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s0 = -s0;
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(ecx + edx, st32(s0));
    s0 = ld(e.rf(eax - 0x24u));
    s0 = ext_mul<PC>(s0, ld(e.rf(esi - 0x18u)));
    edx = e.sr32(esp + 0x5cu);
    s1 = ld(e.rf(eax - 0x28u));
    ecx = e.sr32(esp + 0x94u);
    s1 = ext_mul<PC>(s1, ld(e.rf(esi - 0x1cu)));
    x1 = X{{0u, 0u, 0u, 0u}};
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(eax - 0x20u));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi - 0x14u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.rf(edi + edx));
    edx = e.sr32(esp + 0x38u);
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + ecx)));
    ecx = e.sr32(esp + 0x58u);
    s2 = ld(e.rf(esi - 0x10u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax - 0x1cu)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + edx));
    edx = e.sr32(esp + 0xa4u);
    s2 = ext_mul<PC>(s2, ld(e.rf(ecx + edx)));
    ecx = e.sr32(esp + 0xc0u);
    edx = e.sr32(esp + 0x1b0u);
    edx = e.r32(edx + 0xeaa8u);
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = ld(e.rf(esi + ecx));
    ecx = e.sr32(esp + 0x48u);
    s1 = ext_mul<PC>(s1, ld(e.rf(esi)));
    ecx = (u32)(ecx + 0x4u);
    s2 = ld(e.rf(eax - 0x10u));
    e.sw32(esp + 0x48u, ecx);
    s2 = ext_mul<PC>(s2, ld(e.rf(esi - 0x4u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(eax - 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(esi + 0x4u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax)));
    s2 = ld(e.rf(esi + 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax - 0x4u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(eax + 0x4u));
    s2 = ext_mul<PC>(s2, ld(e.rf(esi + 0x10u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x18u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    e.wf(ecx + edx - 0x4u, st32(s0));
    ecx = 0x30u;
    e.sw32(esp + 0x58u, (u32)(e.sr32(esp + 0x58u) + ecx));
    e.sw32(esp + 0x30u, (u32)(e.sr32(esp + 0x30u) + ecx));
    e.sw32(esp + 0x34u, (u32)(e.sr32(esp + 0x34u) + ecx));
    eax = (u32)(eax + ecx);
    edi = (u32)(edi + ecx);
    esi = (u32)(esi + ecx);
    { u32 A = e.sr32(esp + 0x90u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x90u, R); (void)R; }
    e.sw32(esp + 0xacu, eax);
    if (!zf) { e.tick(); goto L_c4f360; }
    eax = e.sr32(esp + 0x1b0u);
    ecx = e.sr32(esp + 0xa8u);
L_c502e4:;
    e.sw32(esp + 0x6cu, (u32)(e.sr32(esp + 0x6cu) + 0xc0u));
    ecx = (u32)(ecx + 0x1u);
    { u32 A = ecx, B = (u32)(e.sr32(esp + 0xe0u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0xa8u, ecx);
    if ((sf!=of)) { e.tick(); goto L_c4f190; }
L_c50303:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x19cu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xc37f40 Dyn_Body_SetMass: 8 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c37f40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0, s1 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    s0 = ld(e.srf(esp + 0x4u));
    eax = e.r32(ecx + 0x4u);
    s1 = 1.0;
    s0 = xdiv<PC>(s1, s0);
    e.swf(esp + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x4u));
    e.wf(eax + 0x50u, st32(s0));
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc3ffe0 DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0: 101 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c3ffe0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = e.sr32(esp + 0x4u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0xcu);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    eax = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc3fff1u); CallRet r = e.callx(0xc37300u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc3fff1u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPProxy_FindPair_00C37300
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4012f;
    { u32 A = e.r32(edi + 0xacu), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    if (!zf) goto L_c400c2;
    { u32 V = 0x3e80u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc40011u); CallRet r = e.call(0xbf9f1au, ecx, A, 1, RET_EAX, edx); e.popchk(0xc40011u, 0); eax = r.eax; edx = r.edx; }   // _malloc
    esi = eax;
    esp = (u32)(esp + 0x4u);
    eax = esi + 0xcu;
    ecx = 0x3e7u;
    edi = edi;
L_c40020:;
    edx = eax + 0x4u;
    e.w32(eax, edx);
    eax = (u32)(eax + 0x10u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c40020; }
    e.w32(esi + 0x3e7cu, ecx);
    eax = e.r32(edi + 0xa8u);
    { u32 A = e.r32(edi + 0xa4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(edi + 0xacu, esi);
    if (!zf) goto L_c400a6;
    eax = eax + eax + 0x2u;
    e.w32(edi + 0xa8u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4005bu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4005bu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(edi + 0xa4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4008d;
    ecx = ebx;
L_c40070:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4007f;
    edx = e.r32(edi + 0xa0u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c4007f:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(edi + 0xa4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c40070; }
L_c4008d:;
    eax = e.r32(edi + 0xa0u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c400a0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4009du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4009du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c400a0:;
    e.w32(edi + 0xa0u, ebx);
L_c400a6:;
    eax = e.r32(edi + 0xa4u);
    ecx = e.r32(edi + 0xa0u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c400bb;
    e.w32(eax, esi);
L_c400bb:;
    e.w32(edi + 0xa4u, (u32)(e.r32(edi + 0xa4u) + 0x1u));
L_c400c2:;
    ebx = e.r32(edi + 0xacu);
    edx = e.r32(ebx + 0xcu);
    e.w32(edi + 0xd0u, (u32)(e.r32(edi + 0xd0u) + 0x1u));
    esi = e.sr32(esp + 0x10u);
    { u32 A = esi, B = (u32)(ebp); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.w32(edi + 0xacu, edx);
    eax = edi + 0xc0u;
    e.w32(ebx + 0xcu, eax);
    ecx = e.r32(edi + 0xc8u);
    e.w32(ebx + 0x8u, ecx);
    edx = e.r32(edi + 0xc8u);
    e.w32(edx + 0xcu, ebx);
    e.w32(edi + 0xc8u, ebx);
    if (!cf) goto L_c4011a;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.w32(ebx, esi);
    e.w32(ebx + 0x4u, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4010cu); CallRet r = e.callx(0xc37290u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4010cu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPProxy_AppendPair_00C37290
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esi = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc40114u); CallRet r = e.callx(0xc37290u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc40114u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPProxy_AppendPair_00C37290
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_c4011a:;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.w32(ebx + 0x4u, esi);
    e.w32(ebx, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc40125u); CallRet r = e.callx(0xc37290u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc40125u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPProxy_AppendPair_00C37290
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    esi = ebp;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4012du); CallRet r = e.callx(0xc37290u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4012du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_SAPProxy_AppendPair_00C37290
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_c4012f:;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xc4de40 Dyn_LCPSolver_BuildConstraintRows: 1263 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c4de40(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{}, x1{}, x2{}, x3{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x17cu);
    eax = e.r32(esi + 0xea68u);
    e.w32(esi + 0x4u, 0x1u);
    eax = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = 0u;
    ecx = 0u;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    edi = eax * 4;
    e.sw32(esp + 0x24u, edx);
    e.sw32(esp + 0x88u, edi);
    e.sw32(esp + 0x84u, ecx);
    if ((zf||sf!=of)) goto L_c4f027;
    x1 = X{{0u, 0u, 0u, 0u}};
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
L_c4de90:;
    edx = e.r32(esi + 0xea68u);
    eax = e.r32(edx);
    edx = e.r32(eax + ecx * 4);
    { u32 A = e.r32(edx + 0xc8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x50u, edx);
    if (zf) goto L_c4efe4;
    eax = e.r32(edx + 0xccu);
    { u8 A = e.r8(eax + 0x50u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    ebx = e.r32(esi);
    ecx = e.r32(edx + 0xd0u);
    ebx = e.r32(ebx + 0x2cu);
    edi = e.r32(eax + 0x4u);
    ebp = e.r32(ecx + 0x4u);
    e.sw32(esp + 0xa4u, eax);
    e.sw32(esp + 0x88u, ecx);
    e.sw32(esp + 0x48u, ebx);
    if (zf) goto L_c4dee7;
    e.w32(eax + 0x5cu, 0x0u);
    e.w32(esi + 0x8u, eax);
    goto L_c4df04;
L_c4dee7:;
    { u32 A = e.r32(eax + 0x58u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4df04;
    e.w32(eax + 0x58u, ebx);
    ebx = e.r32(esi + 0x4u);
    e.w32(eax + 0x5cu, ebx);
    ebx = e.r32(esi + 0x4u);
    e.w32(esi + ebx * 4 + 0x8u, eax);
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
    ebx = e.sr32(esp + 0x48u);
L_c4df04:;
    { u8 A = e.r8(ecx + 0x50u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4df16;
    e.w32(ecx + 0x5cu, 0x0u);
    e.w32(esi + 0x8u, ecx);
    goto L_c4df2f;
L_c4df16:;
    { u32 A = e.r32(ecx + 0x58u), B = (u32)(ebx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4df2f;
    e.w32(ecx + 0x58u, ebx);
    ebx = e.r32(esi + 0x4u);
    e.w32(ecx + 0x5cu, ebx);
    ebx = e.r32(esi + 0x4u);
    e.w32(esi + ebx * 4 + 0x8u, ecx);
    e.w32(esi + 0x4u, (u32)(e.r32(esi + 0x4u) + 0x1u));
L_c4df2f:;
    { u32 A = e.r32(edx + 0xc8u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    ebx = e.r32(eax + 0x5cu);
    e.sw32(esp + 0xa0u, ebx);
    ebx = e.r32(ecx + 0x5cu);
    e.sw32(esp + 0x80u, ebx);
    ebx = edx + 0x8u;
    e.sw32(esp + 0x20u, ebx);
    e.sw32(esp + 0x48u, 0x0u);
    if ((zf||sf!=of)) goto L_c4efe4;
    ebx = e.sr32(esp + 0x2cu);
    edx = ebx + ebx * 2;
    { u32 A = edx; u32 R = A << 4; edx = R; }
    e.sw32(esp + 0x58u, edx);
    edx = e.sr32(esp + 0x90u);
    ebx = (u32)(ebx + edx);
    edx = ebx * 4;
    e.sw32(esp + 0x4cu, edx);
    edx = e.sr32(esp + 0x20u);
    ebx = ebx + ebx * 2;
    { u32 A = ebx; u32 R = A << 4; ebx = R; }
    edx = (u32)(edx + 0x14u);
    e.sw32(esp + 0x28u, edx);
    goto L_c4dfa6;
L_c4df94:;
    edx = e.sr32(esp + 0x28u);
    ecx = e.sr32(esp + 0x88u);
    eax = e.sr32(esp + 0xa4u);
L_c4dfa6:;
    s0 = ld(e.rf(edx - 0x4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edx - 0x8u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(edx));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x14u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.rf(eax + 0x8u));
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x20u));
    s4 = ld(e.srf(esp + 0x18u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0x170u, st32(s3));
    s3 = s0;
    s3 = ext_mul<PC>(s3, ld(e.rf(eax + 0xcu)));
    s4 = ld(e.rf(eax + 0x18u));
    s4 = ext_mul<PC>(s4, s1);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x24u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_add<PC>(s3, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0x174u, st32(s3));
    s3 = ld(e.rf(eax + 0x1cu));
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.rf(eax + 0x10u));
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x28u)));
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_add<PC>(s0, ld(e.rf(eax + 0x34u)));
    e.swf(esp + 0x178u, st32(s0));
    s0 = ld(e.rf(edx + 0x8u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(edx + 0x4u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(edx + 0xcu));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ecx + 0x8u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.rf(ecx + 0x14u));
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.srf(esp + 0x18u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(ecx + 0x20u)));
    s2 = ext_add<PC>(s2, s4);
    s4 = ld(e.rf(ecx + 0x2cu));
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0xd0u, st32(s3));
    s3 = ld(e.rf(ecx + 0xcu));
    s3 = ext_mul<PC>(s3, s1);
    s4 = s0;
    s4 = ext_mul<PC>(s4, ld(e.rf(ecx + 0x18u)));
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(ecx + 0x24u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    s3 = ext_add<PC>(s3, ld(e.rf(ecx + 0x30u)));
    e.swf(esp + 0xd4u, st32(s3));
    s3 = ld(e.rf(ecx + 0x10u));
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.rf(ecx + 0x1cu));
    eax = e.r32(esi);
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx + 0x28u)));
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_add<PC>(s0, ld(e.rf(ecx + 0x34u)));
    ecx = e.sr32(esp + 0x2cu);
    e.swf(esp + 0xd8u, st32(s0));
    s0 = ld(e.rf(eax + 0x20u));
    eax = e.r32(esi + 0xea8cu);
    s0 = ext_mul<PC>(s0, ld(e.rf(edx + 0x10u)));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(eax + ecx * 4, st32(s0));
    eax = e.r32(esi + 0xea94u);
    s0 = ld(e.rf(edx + 0x14u));
    e.wf(eax + ecx * 4, st32(s0));
    x0 = X{{e.r32(edx + 0x18u), 0u, 0u, 0u}};
    { float A = fbits(x1.u[0]), B = fbits(x0.u[0]); bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    edx = e.r32(esi);
    x3 = X{{e.r32(edx + 0x28u), 0u, 0u, 0u}};
    e.sw32(esp + 0xc0u, x0.u[0]);
    e.sw32(esp + 0xe8u, x3.u[0]);
    if ((cf||zf)) goto L_c4e0fd;
    e.sw32(esp + 0x54u, x1.u[0]);
    goto L_c4e11f;
L_c4e0fd:;
    s0 = ld(e.srf(esp + 0xe8u));
    s1 = ld(e.srf(esp + 0xc0u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4e119;
    e.sw32(esp + 0x54u, x3.u[0]);
    goto L_c4e11f;
L_c4e119:;
    e.sw32(esp + 0x54u, x0.u[0]);
L_c4e11f:;
    eax = e.r32(esi + 0xea84u);
    s0 = ld(e.srf(esp + 0x170u));
    edx = (u32)e.sr16(esp + 0xa0u);
    e.w16(eax + ecx * 4, (u16)edx);
    eax = e.r32(esi + 0xea84u);
    edx = (u32)e.sr16(esp + 0x80u);
    e.w16(eax + ecx * 4 + 0x2u, (u16)edx);
    eax = e.sr32(esp + 0xa4u);
    ecx = e.sr32(esp + 0x58u);
    x0 = x2;
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.srf(esp + 0x174u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0x60u, st32(s0));
    s0 = ld(e.srf(esp + 0x178u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x34u)));
    eax = e.sr32(esp + 0x88u);
    e.swf(esp + 0x64u, st32(s0));
    s0 = ld(e.srf(esp + 0xd0u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.srf(esp + 0xd4u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x30u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0xd8u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x34u)));
    eax = e.sr32(esp + 0x20u);
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax)));
    eax = e.sr32(esp + 0x28u);
    e.swf(esp + 0x7cu, st32(s0));
    e.sw32(esp + 0x128u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x60u));
    edx = e.sr32(esp + 0x128u);
    s1 = s0;
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax - 0x10u)));
    s1 = -s1;
    e.swf(esp + 0xacu, st32(s1));
    e.sw32(esp + 0x12cu, x0.u[0]);
    s1 = ld(e.srf(esp + 0x64u));
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.r32(eax - 0xcu)));
    s2 = s1;
    eax = e.r32(esi + 0xea7cu);
    s2 = -s2;
    e.w32(eax + ecx, edx);
    e.swf(esp + 0xb0u, st32(s2));
    edx = e.sr32(esp + 0x12cu);
    s2 = ld(e.srf(esp + 0xacu));
    e.w32(eax + ecx + 0x4u, edx);
    s3 = s2;
    eax = (u32)(eax + ecx);
    e.sw32(esp + 0x130u, x0.u[0]);
    edx = e.sr32(esp + 0x130u);
    e.w32(eax + 0x8u, edx);
    eax = e.r32(esi + 0xea7cu);
    edx = ecx + eax + 0xcu;
    eax = e.sr32(esp + 0x28u);
    s3 = ext_mul<PC>(s3, ld(e.rf(eax - 0xcu)));
    e.sw32(esp + 0x18u, edx);
    s4 = ld(e.srf(esp + 0xb0u));
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x5cu)));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.rf(eax - 0x10u)));
    e.sw32(esp + 0xa8u, x0.u[0]);
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.wf(edx, st32(s4));
    edx = e.sr32(esp + 0x20u);
    s3 = ext_mul<PC>(s3, ld(e.rf(edx)));
    edx = e.sr32(esp + 0x18u);
    s4 = ld(e.rf(eax - 0xcu));
    s5 = ld(e.srf(esp + 0xa8u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s4 = ext_sub<PC>(s5, s4);
    e.wf(edx + 0x4u, st32(s4));
    s3 = ext_mul<PC>(s3, ld(e.rf(eax - 0x10u)));
    edx = e.sr32(esp + 0x20u);
    s4 = ld(e.rf(edx));
    eax = e.sr32(esp + 0x18u);
    s2 = ext_mul<PC>(s2, s4);
    s2 = ext_sub<PC>(s3, s2);
    e.wf(eax + 0x8u, st32(s2));
    edx = e.r32(edx);
    eax = e.r32(esi + 0xea7cu);
    s2 = ld(e.srf(esp + 0x78u));
    e.w32(ecx + eax + 0x18u, edx);
    s3 = s2;
    edx = e.sr32(esp + 0x20u);
    edx = e.r32(edx + 0x4u);
    e.w32(ecx + eax + 0x1cu, edx);
    edx = e.sr32(esp + 0x20u);
    edx = e.r32(edx + 0x8u);
    e.w32(ecx + eax + 0x20u, edx);
    eax = ecx + eax + 0x18u;
    eax = e.r32(esi + 0xea7cu);
    edx = ecx + eax + 0x24u;
    eax = e.sr32(esp + 0x28u);
    s3 = ext_mul<PC>(s3, ld(e.rf(eax - 0xcu)));
    e.sw32(esp + 0xcu, edx);
    s4 = ld(e.srf(esp + 0x7cu));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.rf(eax - 0x10u)));
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.wf(edx, st32(s4));
    edx = e.sr32(esp + 0x20u);
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(edx)));
    edx = e.sr32(esp + 0xcu);
    s5 = ld(e.rf(eax - 0xcu));
    s6 = ld(e.srf(esp + 0x74u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_sub<PC>(s6, s5);
    e.wf(edx + 0x4u, st32(s5));
    s5 = ld(e.rf(eax - 0x10u));
    eax = e.sr32(esp + 0x20u);
    s5 = ext_mul<PC>(s5, s4);
    s6 = s2;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax)));
    s5 = ext_sub<PC>(s5, s6);
    e.wf(edx + 0x8u, st32(s5));
    eax = e.r32(esi + 0xea7cu);
    s5 = ld(e.rf(edi + 0x50u));
    eax = (u32)(eax + ecx);
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.rf(eax));
    s6 = ld(e.srf(esp + 0xcu));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x158u, st32(s6));
    edx = e.sr32(esp + 0x158u);
    s6 = ld(e.rf(eax + 0x4u));
    s6 = ext_mul<PC>(s6, s5);
    e.swf(esp + 0x15cu, st32(s6));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax + 0x8u)));
    eax = e.r32(esi + 0xea80u);
    e.w32(eax + ecx, edx);
    edx = e.sr32(esp + 0x15cu);
    e.w32(eax + ecx + 0x4u, edx);
    e.swf(esp + 0x160u, st32(s5));
    edx = e.sr32(esp + 0x160u);
    eax = (u32)(eax + ecx);
    e.w32(eax + 0x8u, edx);
    s5 = ld(e.rf(edi + 0x6cu));
    eax = e.r32(esi + 0xea7cu);
    s5 = ext_mul<PC>(s5, ld(e.rf(ecx + eax + 0x10u)));
    edx = e.r32(esi + 0xea80u);
    s6 = ld(e.rf(ecx + eax + 0xcu));
    eax = ecx + eax + 0xcu;
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x60u)));
    edx = edx + ecx + 0xcu;
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(edi + 0x78u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(edx, st32(s5));
    s5 = ld(e.rf(edi + 0x70u));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax + 0x4u)));
    s6 = ld(e.rf(edi + 0x64u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(edi + 0x7cu));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(edx + 0x4u, st32(s5));
    s5 = ld(e.rf(edi + 0x74u));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax + 0x4u)));
    s6 = ld(e.rf(edi + 0x68u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(edi + 0x80u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(edx + 0x8u, st32(s5));
    eax = e.r32(esi + 0xea7cu);
    s5 = ld(e.rf(ebp + 0x50u));
    edx = e.r32(esi + 0xea80u);
    e.swf(esp + 0xcu, st32(s5));
    eax = ecx + eax + 0x18u;
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.rf(eax)));
    e.swf(esp + 0xf8u, st32(s6));
    s6 = ld(e.rf(eax + 0x4u));
    s6 = ext_mul<PC>(s6, s5);
    e.swf(esp + 0xfcu, st32(s6));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax + 0x8u)));
    eax = edx + ecx + 0x18u;
    edx = e.sr32(esp + 0xf8u);
    e.w32(eax, edx);
    e.swf(esp + 0x100u, st32(s5));
    edx = e.sr32(esp + 0xfcu);
    e.w32(eax + 0x4u, edx);
    edx = e.sr32(esp + 0x100u);
    e.w32(eax + 0x8u, edx);
    s5 = ld(e.rf(ebp + 0x6cu));
    eax = e.r32(esi + 0xea7cu);
    s5 = ext_mul<PC>(s5, ld(e.rf(ecx + eax + 0x28u)));
    edx = e.r32(esi + 0xea80u);
    s6 = ld(e.rf(ecx + eax + 0x24u));
    eax = ecx + eax + 0x24u;
    s6 = ext_mul<PC>(s6, ld(e.rf(ebp + 0x60u)));
    edx = edx + ecx + 0x24u;
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x78u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(edx, st32(s5));
    s5 = ld(e.rf(ebp + 0x70u));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax + 0x4u)));
    s6 = ld(e.rf(ebp + 0x64u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x7cu));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(edx + 0x4u, st32(s5));
    s5 = ld(e.rf(ebp + 0x74u));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax + 0x4u)));
    s6 = ld(e.rf(ebp + 0x68u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebp + 0x80u));
    s6 = ext_mul<PC>(s6, ld(e.rf(eax + 0x8u)));
    s5 = ext_add<PC>(s5, s6);
    e.wf(edx + 0x8u, st32(s5));
    s5 = ld(e.rf(edi + 0x10u));
    e.swf(esp + 0x1cu, st32(s5));
    s5 = ld(e.rf(edi + 0x14u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = s1;
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x1cu)));
    s6 = s0;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_sub<PC>(s5, s6);
    e.swf(esp + 0xc4u, st32(s5));
    s5 = ld(e.rf(edi + 0xcu));
    e.swf(esp + 0x24u, st32(s5));
    s5 = ld(e.srf(esp + 0x5cu));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s7 = ld(e.srf(esp + 0x24u));
    s1 = ext_mul<PC>(s1, s7);
    s1 = ext_sub<PC>(s6, s1);
    { Extended T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0xc8u, st32(s5));
    s5 = ld(e.srf(esp + 0x24u));
    s0 = ext_mul<PC>(s0, s5);
    s5 = ld(e.srf(esp + 0x1cu));
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s1 = ext_sub<PC>(s4, s1);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0xccu, st32(s3));
    s3 = ld(e.rf(ebp + 0x10u));
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.rf(ebp + 0x14u));
    e.swf(esp + 0x1cu, st32(s3));
    s3 = s1;
    s4 = ld(e.srf(esp + 0xcu));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s2;
    s6 = ld(e.srf(esp + 0x1cu));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_sub<PC>(s6, s5);
    e.swf(esp + 0x140u, st32(s5));
    s5 = ld(e.rf(ebp + 0xcu));
    e.swf(esp + 0xcu, st32(s5));
    s5 = s0;
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s1 = ext_mul<PC>(s1, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    s1 = ext_sub<PC>(s5, s1);
    { Extended T = s4; s4 = s1; s1 = T; }
    e.swf(esp + 0x144u, st32(s4));
    s2 = ext_mul<PC>(s2, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    s1 = ext_mul<PC>(s1, s2);
    s0 = ext_sub<PC>(s0, s1);
    e.swf(esp + 0x148u, st32(s0));
    s0 = ld(e.rf(ebp));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x140u));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = s1;
    s0 = ext_add<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x110u, st32(s1));
    s1 = ld(e.rf(ebp + 0x4u));
    e.swf(esp + 0xcu, st32(s1));
    s1 = ld(e.srf(esp + 0x144u));
    s2 = ld(e.srf(esp + 0xcu));
    s3 = s2;
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x114u, st32(s2));
    s2 = ld(e.rf(ebp + 0x8u));
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0x148u));
    s3 = ld(e.srf(esp + 0xcu));
    s4 = s3;
    s2 = ext_add<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x118u, st32(s3));
    s3 = ld(e.rf(edi));
    e.swf(esp + 0xcu, st32(s3));
    s3 = ld(e.srf(esp + 0x110u));
    s4 = ld(e.srf(esp + 0xcu));
    s5 = s4;
    s3 = ext_sub<PC>(s3, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0xb4u, st32(s4));
    eax = e.r32(esi);
    s4 = ld(e.rf(edi + 0x4u));
    edx = e.sr32(esp + 0x20u);
    e.swf(esp + 0x18u, st32(s4));
    s4 = ld(e.srf(esp + 0x114u));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0xb8u, st32(s4));
    s4 = ld(e.rf(edi + 0x8u));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x118u));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0xbcu, st32(s4));
    s4 = ld(e.srf(esp + 0xb4u));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0xc4u)));
    e.swf(esp + 0x68u, st32(s4));
    s4 = ld(e.srf(esp + 0xb8u));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0xc8u)));
    e.swf(esp + 0x6cu, st32(s4));
    s4 = ld(e.srf(esp + 0xbcu));
    s4 = ext_sub<PC>(s4, ld(e.srf(esp + 0xccu)));
    e.swf(esp + 0x70u, st32(s4));
    s4 = ld(e.rf(eax + 0x18u));
    eax = e.sr32(esp + 0x28u);
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x54u)));
    s4 = ext_div<PC>(s4, ld(e.srf(esp + 0x18cu)));
    e.swf(esp + 0x10u, st32(s4));
    s4 = ld(e.srf(esp + 0x68u));
    s4 = ext_mul<PC>(s4, ld(e.rf(edx)));
    s5 = ld(e.srf(esp + 0x6cu));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax - 0x10u)));
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x70u));
    s5 = ext_mul<PC>(s5, ld(e.rf(eax - 0xcu)));
    eax = e.sr32(esp + 0x50u);
    s4 = ext_add<PC>(s4, s5);
    e.swf(esp + 0xcu, st32(s4));
    s4 = ld(e.srf(esp + 0xcu));
    s4 = ext_mul<PC>(s4, ld(e.rf(eax + 0x4u)));
    s4 = ext_add<PC>(s4, e.r64f(0xd7a270u));
    e.swf(esp + 0x1cu, st32(s4));
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = 0.0;
    { Extended A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4e6a3;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x84u, x0.u[0]);
    goto L_c4e6ac;
L_c4e6a3:;
    e.sw32(esp + 0x84u, x1.u[0]);
L_c4e6ac:;
    edx = e.r32(esi + 0xea7cu);
    s4 = ld(e.srf(esp + 0x84u));
    s4 = -s4;
    eax = ecx + edx;
    s5 = ld(e.rf(eax + 0x10u));
    edx = e.r32(esi + 0xea88u);
    s5 = ext_mul<PC>(s5, ld(e.rf(edi + 0x10u)));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    s6 = ld(e.rf(eax + 0xcu));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0xcu)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(eax + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.rf(edi + 0x14u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.srf(esp + 0xcu));
    s6 = ld(e.rf(eax + 0x4u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s7 = ld(e.rf(eax));
    s3 = ext_mul<PC>(s3, s7);
    s3 = ext_add<PC>(s3, s6);
    s6 = ld(e.rf(eax + 0x8u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x24u)));
    s3 = ext_add<PC>(s3, s6);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.srf(esp + 0xcu));
    s3 = ext_add<PC>(s3, s5);
    s5 = ld(e.rf(eax + 0x1cu));
    s1 = ext_mul<PC>(s1, s5);
    s5 = ld(e.rf(eax + 0x18u));
    s0 = ext_mul<PC>(s0, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s4);
    s4 = ld(e.rf(eax + 0x20u));
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    s0 = ext_add<PC>(s0, s2);
    s2 = ld(e.rf(eax + 0x28u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebp + 0x10u)));
    s3 = ld(e.rf(eax + 0x24u));
    s3 = ext_mul<PC>(s3, ld(e.rf(ebp + 0xcu)));
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x2cu));
    eax = e.sr32(esp + 0x2cu);
    s3 = ext_mul<PC>(s3, ld(e.rf(ebp + 0x14u)));
    s2 = ext_add<PC>(s2, s3);
    e.swf(esp + 0xcu, st32(s2));
    s2 = ld(e.srf(esp + 0xcu));
    s0 = ext_add<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    e.wf(edx + eax * 4, st32(s0));
    edx = e.r32(esi + 0xea90u);
    e.w32(edx + eax * 4, x0.u[0]);
    eax = e.r32(esi + 0xea80u);
    edx = e.r32(esi + 0xea7cu);
    s0 = ld(e.rf(ecx + edx + 0x10u));
    eax = (u32)(eax + ecx);
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + 0x10u)));
    ecx = (u32)(ecx + edx);
    s1 = ld(e.rf(ecx + 0xcu));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0xcu)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ecx + 0x14u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x14u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(ecx + 0x4u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x4u)));
    s2 = ld(e.rf(eax));
    s2 = ext_mul<PC>(s2, ld(e.rf(ecx)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x8u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = ld(e.rf(ecx + 0x1cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x1cu)));
    s2 = ld(e.rf(ecx + 0x18u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x18u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x20u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x20u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = ld(e.rf(ecx + 0x28u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x28u)));
    s2 = ld(e.rf(ecx + 0x24u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x24u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x2cu));
    ecx = e.sr32(esp + 0x2cu);
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x2cu)));
    eax = e.r32(esi + 0xea98u);
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(eax + ecx * 4, st32(s0));
    edx = e.r32(esi + 0xea8cu);
    eax = e.sr32(esp + 0x4cu);
    ecx = e.sr32(esp + 0x20u);
    e.w32(eax + edx, x1.u[0]);
    s0 = ld(e.rf(ecx));
    e.swf(esp + 0xcu, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4e82du); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4e82du, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    edx = e.sr32(esp + 0x28u);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(edx - 0x10u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    e.sw32(esp + 0x28u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4e849u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4e849u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x18u));
    s1 = ld(e.srf(esp + 0x1cu));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4e86f;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    e.sw32(esp + 0x24u, 0x1u);
L_c4e86f:;
    s0 = ld(e.srf(esp + 0x18u));
    eax = e.sr32(esp + 0x28u);
    e.sw64f(esp + 0x10u, s0);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax - 0xcu));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4e887u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4e887u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s1 = e.sr64f(esp + 0x10u);
    { Extended T = s1; s1 = s0; s0 = T; }
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c4e89b;
    e.sw32(esp + 0x24u, 0x2u);
L_c4e89b:;
    ecx = e.sr32(esp + 0x24u);
    edx = e.sr32(esp + 0x20u);
    x0 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    eax = 0x1u;
    { u32 A = eax; eax = A << (ecx & 31); }
    ecx = e.r32(edx);
    e.sw32(esp + 0x3cu, ecx);
    ecx = e.r32(edx + 0x4u);
    edx = e.r32(edx + 0x8u);
    e.sw32(esp + 0x44u, edx);
    e.sw32(esp + 0x40u, ecx);
    eax = (u32)(eax & 0x3u);
    ecx = e.sr32(esp + eax * 4 + 0x3cu);
    edx = esp + eax * 4 + 0x3cu;
    e.sw32(esp + 0x10u, eax);
    eax = e.sr32(esp + 0x24u);
    e.sw32(esp + eax * 4 + 0x3cu, (u32)(e.sr32(esp + eax * 4 + 0x3cu) ^ ecx));
    ecx = e.sr32(esp + eax * 4 + 0x3cu);
    e.w32(edx, (u32)(e.r32(edx) ^ ecx));
    edx = e.r32(edx);
    e.sw32(esp + eax * 4 + 0x3cu, (u32)(e.sr32(esp + eax * 4 + 0x3cu) ^ edx));
    ecx = e.sr32(esp + 0x10u);
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + eax * 4 + 0x3cu)));
    eax = esp + eax * 4 + 0x3cu;
    edx = 0x1u;
    { u32 A = edx; edx = A << (ecx & 31); }
    e.w32(eax, x0.u[0]);
    x0 = X{{0u, 0u, 0u, 0u}};
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx & 0x3u);
    e.sw32(esp + edx * 4 + 0x40u, x0.u[0]);
    s0 = ld(e.srf(esp + 0x44u));
    s1 = ld(e.srf(esp + 0x40u));
    s2 = ld(e.srf(esp + 0x48u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4e93bu); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4e93bu, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x10u, st32(s0));
    eax = e.sr32(esp + 0x28u);
    s0 = ld(e.srf(esp + 0x3cu));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.srf(esp + 0x40u));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s0 = ext_div<PC>(ld(e.srf(esp + 0x44u)), s0);
    e.swf(esp + 0x44u, st32(s0));
    s0 = ld(e.rf(eax - 0xcu));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(eax - 0x10u));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.srf(esp + 0x40u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x44u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_sub<PC>(s5, s4);
    e.swf(esp + 0x94u, st32(s4));
    s4 = s3;
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    s6 = ld(e.srf(esp + 0x3cu));
    s7 = s6;
    s2 = ext_mul<PC>(s2, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s2 = ext_sub<PC>(s6, s2);
    { Extended T = s5; s5 = s2; s2 = T; }
    e.swf(esp + 0x98u, st32(s5));
    s5 = s4;
    s1 = ext_mul<PC>(s1, s5);
    s5 = s0;
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    s2 = ext_sub<PC>(s4, s2);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x9cu, st32(s3));
    s3 = ld(e.srf(esp + 0x98u));
    s4 = ld(e.srf(esp + 0x6cu));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0x94u));
    s6 = ld(e.srf(esp + 0x68u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x9cu));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x70u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.srf(esp + 0x94u));
    s6 = ld(e.srf(esp + 0x10u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0xecu, st32(s6));
    s6 = ld(e.srf(esp + 0x98u));
    s6 = ext_mul<PC>(s6, s5);
    e.swf(esp + 0xf0u, st32(s6));
    s5 = ext_mul<PC>(s5, ld(e.srf(esp + 0x9cu)));
    e.swf(esp + 0xf4u, st32(s5));
    s4 = ext_mul<PC>(s4, s0);
    s5 = s1;
    s3 = ext_mul<PC>(s3, s5);
    s3 = ext_add<PC>(s3, s4);
    s4 = s2;
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x70u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0xdcu, st32(s3));
    s3 = s1;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0xe0u, st32(s2));
    s0 = ext_mul<PC>(s0, s1);
    e.swf(esp + 0xe4u, st32(s0));
    s0 = ld(e.srf(esp + 0xdcu));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xecu)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + 0xe0u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xf0u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.srf(esp + 0xe4u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0xf4u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x34u));
    s2 = ld(e.srf(esp + 0x38u));
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.rf(0xd7a288u));
    s1 = ld(e.srf(esp + 0x10u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s1;
    if ((cf||zf)) goto L_c4eb0d;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4eae3u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc4eae3u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x30u));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s0 = ext_div<PC>(s0, s2);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.srf(esp + 0x34u));
    s1 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s0 = ext_div<PC>(ld(e.srf(esp + 0x38u)), s0);
    e.swf(esp + 0x38u, st32(s0));
    goto L_c4eb27;
L_c4eb0d:;
    eax = e.sr32(esp + 0x3cu);
    ecx = e.sr32(esp + 0x40u);
    edx = e.sr32(esp + 0x44u);
    e.sw32(esp + 0x30u, eax);
    e.sw32(esp + 0x34u, ecx);
    e.sw32(esp + 0x38u, edx);
L_c4eb27:;
    s0 = ld(e.srf(esp + 0x60u));
    eax = e.r32(esi + 0xea84u);
    s1 = s0;
    ecx = (u32)e.sr16(esp + 0xa0u);
    s2 = ld(e.srf(esp + 0x38u));
    edx = e.sr32(esp + 0x4cu);
    s3 = s2;
    x2 = X{{e.r32(0xd7a208u), 0u, 0u, 0u}};
    s1 = ext_mul<PC>(s1, s3);
    e.w16(edx + eax, (u16)ecx);
    s3 = ld(e.srf(esp + 0x64u));
    eax = e.r32(esi + 0xea84u);
    s4 = s3;
    ecx = (u32)e.sr16(esp + 0x80u);
    s5 = ld(e.srf(esp + 0x34u));
    s6 = s5;
    e.w16(edx + eax + 0x2u, (u16)ecx);
    s4 = ext_mul<PC>(s4, s6);
    eax = e.r32(esi + 0xea7cu);
    { Extended T = s5; s5 = s1; s1 = T; }
    eax = (u32)(eax + ebx);
    x0 = x2;
    s4 = ext_sub<PC>(s5, s4);
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x30u)));
    e.sw32(esp + 0x104u, x0.u[0]);
    ecx = e.sr32(esp + 0x104u);
    e.swf(esp + 0x11cu, st32(s4));
    e.w32(eax, ecx);
    s4 = ld(e.srf(esp + 0x30u));
    x0 = x2;
    s5 = s4;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x34u)));
    s3 = ext_mul<PC>(s3, s5);
    e.sw32(esp + 0x108u, x0.u[0]);
    s5 = ld(e.srf(esp + 0x5cu));
    ecx = e.sr32(esp + 0x108u);
    s6 = s5;
    e.w32(eax + 0x4u, ecx);
    s6 = ext_mul<PC>(s6, s2);
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x38u)));
    e.sw32(esp + 0x10cu, x0.u[0]);
    s3 = ext_sub<PC>(s3, s6);
    ecx = e.sr32(esp + 0x10cu);
    { Extended T = s5; s5 = s3; s3 = T; }
    e.w32(eax + 0x8u, ecx);
    eax = e.r32(esi + 0xea7cu);
    e.swf(esp + 0x120u, st32(s5));
    eax = eax + ebx + 0xcu;
    s5 = s1;
    x0 = x2;
    x0.u[0] = bitsf(fbits(x0.u[0]) - fbits(e.sr32(esp + 0x11cu)));
    s3 = ext_mul<PC>(s3, s5);
    e.sw32(esp + 0x134u, x0.u[0]);
    ecx = e.sr32(esp + 0x134u);
    s5 = s4;
    e.w32(eax, ecx);
    s0 = ext_mul<PC>(s0, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s0 = ext_sub<PC>(s4, s0);
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x124u, st32(s3));
    s3 = ld(e.srf(esp + 0x120u));
    s3 = -s3;
    e.swf(esp + 0x138u, st32(s3));
    ecx = e.sr32(esp + 0x138u);
    s3 = ld(e.srf(esp + 0x124u));
    e.w32(eax + 0x4u, ecx);
    s3 = -s3;
    e.swf(esp + 0x13cu, st32(s3));
    ecx = e.sr32(esp + 0x13cu);
    s3 = ld(e.srf(esp + 0x78u));
    e.w32(eax + 0x8u, ecx);
    eax = e.r32(esi + 0xea7cu);
    ecx = e.sr32(esp + 0x30u);
    eax = eax + ebx + 0x18u;
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x34u);
    e.w32(eax + 0x4u, ecx);
    ecx = e.sr32(esp + 0x38u);
    e.w32(eax + 0x8u, ecx);
    s4 = s3;
    eax = e.r32(esi + 0xea7cu);
    s4 = ext_mul<PC>(s4, s2);
    eax = eax + ebx + 0x24u;
    s5 = ld(e.srf(esp + 0x7cu));
    s6 = s5;
    s6 = ext_mul<PC>(s6, s1);
    s4 = ext_sub<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x14cu, st32(s5));
    ecx = e.sr32(esp + 0x14cu);
    e.w32(eax, ecx);
    s4 = ext_mul<PC>(s4, s0);
    s5 = ld(e.srf(esp + 0x74u));
    s6 = s5;
    s2 = ext_mul<PC>(s2, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    s2 = ext_sub<PC>(s5, s2);
    { Extended T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x150u, st32(s4));
    ecx = e.sr32(esp + 0x150u);
    e.w32(eax + 0x4u, ecx);
    { Extended T = s3; s3 = s2; s2 = T; }
    s1 = ext_mul<PC>(s1, s3);
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_sub<PC>(s1, s0);
    e.swf(esp + 0x154u, st32(s0));
    ecx = e.sr32(esp + 0x154u);
    e.w32(eax + 0x8u, ecx);
    s0 = ld(e.rf(edi + 0x50u));
    eax = e.r32(esi + 0xea7cu);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    eax = (u32)(eax + ebx);
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(eax)));
    e.swf(esp + 0x164u, st32(s1));
    ecx = e.sr32(esp + 0x164u);
    s1 = ld(e.rf(eax + 0x4u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x168u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + 0x8u)));
    eax = e.r32(esi + 0xea80u);
    e.w32(eax + ebx, ecx);
    ecx = e.sr32(esp + 0x168u);
    e.swf(esp + 0x16cu, st32(s0));
    e.w32(eax + ebx + 0x4u, ecx);
    ecx = e.sr32(esp + 0x16cu);
    e.w32(eax + ebx + 0x8u, ecx);
    s0 = ld(e.rf(edi + 0x6cu));
    ecx = e.r32(esi + 0xea80u);
    eax = (u32)(eax + ebx);
    eax = e.r32(esi + 0xea7cu);
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + ebx + 0x10u)));
    eax = eax + ebx + 0xcu;
    s1 = ld(e.rf(eax));
    ecx = ecx + ebx + 0xcu;
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x60u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(edi + 0x78u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(ecx, st32(s0));
    s0 = ld(e.rf(edi + 0x70u));
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + 0x4u)));
    s1 = ld(e.rf(edi + 0x64u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(edi + 0x7cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.rf(edi + 0x74u));
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + 0x4u)));
    s1 = ld(e.rf(edi + 0x68u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(edi + 0x80u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(ecx + 0x8u, st32(s0));
    s0 = ld(e.rf(ebp + 0x50u));
    eax = e.r32(esi + 0xea7cu);
    e.swf(esp + 0x10u, st32(s0));
    ecx = e.r32(esi + 0xea80u);
    s0 = ld(e.srf(esp + 0x10u));
    eax = eax + ebx + 0x18u;
    s1 = s0;
    s1 = ext_mul<PC>(s1, ld(e.rf(eax)));
    e.swf(esp + 0x17cu, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = ext_mul<PC>(s1, s0);
    e.swf(esp + 0x180u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + 0x8u)));
    eax = ecx + ebx + 0x18u;
    ecx = e.sr32(esp + 0x17cu);
    e.w32(eax, ecx);
    e.swf(esp + 0x184u, st32(s0));
    ecx = e.sr32(esp + 0x180u);
    e.w32(eax + 0x4u, ecx);
    ecx = e.sr32(esp + 0x184u);
    e.w32(eax + 0x8u, ecx);
    s0 = ld(e.rf(ebp + 0x6cu));
    eax = e.r32(esi + 0xea7cu);
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + ebx + 0x28u)));
    ecx = e.r32(esi + 0xea80u);
    s1 = ld(e.rf(eax + ebx + 0x24u));
    eax = eax + ebx + 0x24u;
    s1 = ext_mul<PC>(s1, ld(e.rf(ebp + 0x60u)));
    ecx = ecx + ebx + 0x24u;
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebp + 0x78u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(ecx, st32(s0));
    s0 = ld(e.rf(ebp + 0x64u));
    s0 = ext_mul<PC>(s0, ld(e.rf(eax)));
    s1 = ld(e.rf(ebp + 0x70u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x4u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebp + 0x7cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(ecx + 0x4u, st32(s0));
    s0 = ld(e.rf(ebp + 0x68u));
    s0 = ext_mul<PC>(s0, ld(e.rf(eax)));
    s1 = ld(e.rf(ebp + 0x74u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x4u)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ebp + 0x80u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(ecx + 0x8u, st32(s0));
    eax = e.r32(esi + 0xea7cu);
    s0 = ld(e.rf(eax + ebx + 0x10u));
    eax = (u32)(eax + ebx);
    s0 = ext_mul<PC>(s0, ld(e.rf(edi + 0x10u)));
    s1 = ld(e.rf(eax + 0xcu));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0xcu)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(eax + 0x14u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x14u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = ext_mul<PC>(s1, ld(e.rf(edi + 0x4u)));
    s2 = ld(e.rf(eax));
    s2 = ext_mul<PC>(s2, ld(e.rf(edi)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(eax + 0x8u));
    s2 = ext_mul<PC>(s2, ld(e.rf(edi + 0x8u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = ld(e.rf(eax + 0x1cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(ebp + 0x4u)));
    s2 = ld(e.rf(eax + 0x18u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebp)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(eax + 0x20u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebp + 0x8u)));
    s1 = ext_add<PC>(s1, s2);
    ecx = e.r32(esi + 0xea88u);
    e.sw32(esp + 0x20u, (u32)(e.sr32(esp + 0x20u) + 0x30u));
    e.sw32(esp + 0x28u, (u32)(e.sr32(esp + 0x28u) + 0x30u));
    e.swf(esp + 0x10u, st32(s1));
    e.sw32(esp + 0x58u, (u32)(e.sr32(esp + 0x58u) + 0x30u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = ld(e.rf(eax + 0x28u));
    s1 = ext_mul<PC>(s1, ld(e.rf(ebp + 0x10u)));
    s2 = ld(e.rf(eax + 0x24u));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebp + 0xcu)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(eax + 0x2cu));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebp + 0x14u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s0 = -s0;
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edx + ecx, st32(s0));
    ecx = e.r32(esi + 0xea7cu);
    eax = e.r32(esi + 0xea80u);
    s0 = ld(e.rf(ecx + ebx + 0x4u));
    s0 = ext_mul<PC>(s0, ld(e.rf(eax + ebx + 0x4u)));
    eax = (u32)(eax + ebx);
    s1 = ld(e.rf(ecx + ebx));
    ecx = (u32)(ecx + ebx);
    s1 = ext_mul<PC>(s1, ld(e.rf(eax)));
    s0 = ext_add<PC>(s0, s1);
    s1 = ld(e.rf(ecx + 0x8u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x8u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s1 = ld(e.rf(ecx + 0x10u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x10u)));
    s2 = ld(e.rf(ecx + 0xcu));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0xcu)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x14u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x14u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = ld(e.rf(ecx + 0x1cu));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x1cu)));
    s2 = ld(e.rf(ecx + 0x18u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x18u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x20u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x20u)));
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = ld(e.rf(ecx + 0x28u));
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x28u)));
    s2 = ld(e.rf(ecx + 0x24u));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x24u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x2cu));
    s2 = ext_mul<PC>(s2, ld(e.rf(eax + 0x2cu)));
    eax = e.r32(esi + 0xea98u);
    s1 = ext_add<PC>(s1, s2);
    e.swf(esp + 0x10u, st32(s1));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.wf(edx + eax, st32(s0));
    eax = e.sr32(esp + 0x50u);
    s0 = ld(e.rf(eax));
    eax = e.sr32(esp + 0x2cu);
    ecx = e.r32(esi + 0xea9cu);
    e.sw32(esp + 0x2cu, (u32)(e.sr32(esp + 0x2cu) + 0x1u));
    e.wf(ecx + eax * 4, st32(s0));
    eax = e.sr32(esp + 0x48u);
    eax = (u32)(eax + 0x1u);
    e.sw32(esp + 0x48u, eax);
    ebx = (u32)(ebx + 0x30u);
    ecx = e.sr32(esp + 0x50u);
    x1 = X{{0u, 0u, 0u, 0u}};
    edx = (u32)(edx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(ecx + 0xc8u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x4cu, edx);
    if ((sf!=of)) { e.tick(); goto L_c4df94; }
L_c4efe4:;
    ecx = e.sr32(esp + 0x8cu);
    edx = e.r32(esi + 0xea68u);
    ecx = (u32)(ecx + 0x1u);
    { u32 A = ecx, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x8cu, ecx);
    if ((sf!=of)) { e.tick(); goto L_c4de90; }
    eax = e.sr32(esp + 0x2cu);
    ecx = e.sr32(esp + 0x90u);
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.w32(esi + 0xeaa4u, eax);
    e.w32(esi + 0xeaa8u, ecx);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x17cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_c4f027:;
    e.w32(esi + 0xeaa8u, edi);
    e.w32(esi + 0xeaa4u, edx);
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x17cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc50dd0 Dyn_BoxRayIntersection_vslot0: 579 lenh exe, ret 0x10
template <int PC, class E> CallRet l_c50dd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    esp = (u32)(esp - 0x70u);
    ecx = e.sr32(ebp + 0xcu);
    eax = e.r32(ecx + 0x4u);
    s0 = ld(e.rf(ecx + 0x38u));
    e.swf(esp + 0x14u, st32(s0));
    eax = (u32)(eax + 0x8u);
    s0 = ld(e.rf(eax + 0xcu));
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xcu, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(ecx + 0x34u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(eax));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.rf(ecx + 0x3cu));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x18u));
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.srf(esp + 0x14u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0xcu));
    s6 = s5;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x48u, st32(s5));
    s5 = ld(e.rf(eax + 0x10u));
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.rf(eax + 0x1cu));
    e.swf(esp + 0x8u, st32(s5));
    s5 = ld(e.srf(esp + 0x14u));
    s6 = s5;
    s2 = xmul<PC>(s2, s6);
    s6 = ld(e.srf(esp + 0x10u));
    s7 = s6;
    s1 = xmul<PC>(s1, s7);
    { double T = s6; s6 = s2; s2 = T; }
    s1 = xadd<PC>(s1, s6);
    s6 = ld(e.srf(esp + 0x8u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s1 = xadd<PC>(s1, s6);
    { double T = s5; s5 = s1; s1 = T; }
    e.swf(esp + 0x4cu, st32(s5));
    s5 = ld(e.rf(eax + 0x14u));
    e.swf(esp + 0x10u, st32(s5));
    s5 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0xcu, st32(s5));
    s5 = ld(e.rf(eax + 0x20u));
    e.swf(esp + 0x14u, st32(s5));
    s5 = ld(e.srf(esp + 0xcu));
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x20u)));
    s6 = ld(e.srf(esp + 0x10u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x1cu)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x14u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x50u, st32(s5));
    s5 = ld(e.rf(ecx + 0x44u));
    e.swf(esp + 0x1cu, st32(s5));
    s5 = ld(e.rf(ecx + 0x40u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.rf(ecx + 0x48u));
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s5 = xmul<PC>(s5, s0);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = xmul<PC>(s6, s3);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x20u));
    s6 = xmul<PC>(s6, s4);
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x54u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s5 = xmul<PC>(s5, s1);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = xmul<PC>(s6, s2);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x20u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x8u)));
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x58u, st32(s5));
    s5 = ld(e.srf(esp + 0x18u));
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0xcu)));
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x20u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x14u)));
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x5cu, st32(s5));
    s5 = ld(e.rf(ecx + 0x50u));
    e.swf(esp + 0x1cu, st32(s5));
    s5 = ld(e.rf(ecx + 0x4cu));
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.rf(ecx + 0x54u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.srf(esp + 0x20u));
    s5 = xmul<PC>(s5, s0);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = xmul<PC>(s6, s3);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s6 = xmul<PC>(s6, s4);
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x60u, st32(s5));
    s5 = ld(e.srf(esp + 0x20u));
    s5 = xmul<PC>(s5, s1);
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = xmul<PC>(s6, s2);
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x8u)));
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x64u, st32(s5));
    s5 = ld(e.srf(esp + 0x20u));
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0xcu)));
    s6 = ld(e.srf(esp + 0x1cu));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x10u)));
    s5 = xadd<PC>(s5, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x14u)));
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x68u, st32(s5));
    s5 = ld(e.rf(ecx + 0x5cu));
    e.swf(esp + 0x1cu, st32(s5));
    s5 = ld(e.rf(ecx + 0x58u));
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.rf(ecx + 0x60u));
    e.swf(esp + 0x18u, st32(s5));
    s5 = ld(e.srf(esp + 0x20u));
    s6 = s5;
    s0 = xmul<PC>(s0, s6);
    s6 = ld(e.srf(esp + 0x1cu));
    s7 = s6;
    s3 = xmul<PC>(s3, s7);
    { double T = s6; s6 = s0; s0 = T; }
    s3 = xadd<PC>(s3, s6);
    s6 = ld(e.srf(esp + 0x18u));
    s7 = s6;
    s4 = xmul<PC>(s4, s7);
    { double T = s6; s6 = s3; s3 = T; }
    s4 = xadd<PC>(s4, s6);
    s6 = ld(e.rf(eax + 0x24u));
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x6cu, st32(s5));
    s5 = s4;
    s1 = xmul<PC>(s1, s5);
    s5 = s0;
    s2 = xmul<PC>(s2, s5);
    { double T = s4; s4 = s1; s1 = T; }
    s2 = xadd<PC>(s2, s4);
    s4 = s3;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x8u)));
    s2 = xadd<PC>(s2, s4);
    s4 = ld(e.rf(eax + 0x28u));
    s2 = xadd<PC>(s2, s4);
    { double T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x70u, st32(s3));
    s3 = ld(e.srf(esp + 0xcu));
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x10u));
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x14u)));
    s0 = xadd<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.rf(eax + 0x2cu)));
    eax = e.sr32(ebp + 0x10u);
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.rf(eax));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x34u, st32(s0));
    s0 = ld(e.rf(eax + 0x8u));
    eax = e.sr32(ebp + 0x14u);
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0x38u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x4cu));
    s3 = s2;
    s1 = xmul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x30u));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x48u));
    s6 = s5;
    s4 = xmul<PC>(s4, s6);
    { double T = s5; s5 = s1; s1 = T; }
    s4 = xadd<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x38u));
    s6 = s5;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x50u)));
    s4 = xadd<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x30u, st32(s5));
    s5 = s3;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x54u)));
    s6 = s0;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x58u)));
    s5 = xadd<PC>(s5, s6);
    s6 = s4;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x5cu)));
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x34u, st32(s5));
    s5 = ld(e.srf(esp + 0x60u));
    s3 = xmul<PC>(s3, s5);
    s5 = ld(e.srf(esp + 0x64u));
    s0 = xmul<PC>(s0, s5);
    { double T = s4; s4 = s3; s3 = T; }
    s0 = xadd<PC>(s0, s4);
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x68u)));
    s0 = xadd<PC>(s0, s3);
    { double T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.rf(eax));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x6cu)));
    e.swf(esp + 0x24u, st32(s2));
    s2 = ld(e.rf(eax + 0x4u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x70u)));
    e.swf(esp + 0x28u, st32(s2));
    s2 = ld(e.rf(eax + 0x8u));
    s2 = xsub<PC>(s2, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0x2cu, st32(s2));
    s2 = ld(e.srf(esp + 0x28u));
    s3 = s2;
    s3 = xmul<PC>(s3, s0);
    s4 = ld(e.srf(esp + 0x24u));
    s5 = s4;
    s5 = xmul<PC>(s5, s1);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    x0 = X{{e.r32(0xd7a24cu), 0u, 0u, 0u}};
    s3 = xadd<PC>(s3, s5);
    edx = ecx + 0x210u;
    s5 = ld(e.srf(esp + 0x2cu));
    edi = 0u;
    s6 = s5;
    e.sw32(esp + 0x14u, x0.u[0]);
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x50u)));
    ecx = 0u;
    s3 = xadd<PC>(s3, s6);
    { double T = s5; s5 = s3; s3 = T; }
    e.swf(esp + 0x24u, st32(s5));
    s5 = s4;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x54u)));
    s6 = s2;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x58u)));
    s5 = xadd<PC>(s5, s6);
    s6 = s3;
    s6 = xmul<PC>(s6, ld(e.srf(esp + 0x5cu)));
    s5 = xadd<PC>(s5, s6);
    e.swf(esp + 0x28u, st32(s5));
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x60u)));
    s5 = ld(e.srf(esp + 0x64u));
    s2 = xmul<PC>(s2, s5);
    s2 = xadd<PC>(s2, s4);
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x68u)));
    s2 = xadd<PC>(s2, s3);
    e.swf(esp + 0x2cu, st32(s2));
    s2 = ld(e.srf(esp + 0x18u));
L_c51126:;
    s3 = ld(e.srf(esp + ecx * 4 + 0x24u));
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + ecx * 4 + 0x30u));
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x20u));
    s6 = s5;
    s4 = xsub<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x10u, st32(s5));
    { double T = s4; s4 = s3; s3 = T; }
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s5 = ld(e.rf(edx));
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.srf(esp + 0x20u));
    if ((cf||zf)) goto L_c511b0;
    { double T = s5; s5 = s3; s3 = T; }
    { double A = s5, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c51434;
    s6 = s3;
    s6 = -s6;
    e.swf(esp + 0x20u, st32(s6));
    s6 = ld(e.srf(esp + 0x20u));
    { double A = s6, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s4 = s6;
    if (!(cf||zf)) goto L_c51434;
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s6 = ld(e.srf(esp + 0x10u));
    if ((cf||zf)) goto L_c5118e;
    s7 = s4;
    s5 = xsub<PC>(s5, s7);
    s7 = s6;
    s5 = xdiv<PC>(s5, s7);
    goto L_c51194;
L_c5118e:;
    s5 = s6;
    s6 = 0.0;
    { double T = s6; s6 = s5; s5 = T; }
L_c51194:;
    { double T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x20u, st32(s6));
    s6 = ld(e.srf(esp + 0x1cu));
    { double A = s6, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c511aa;
    { double T = s5; s5 = s3; s3 = T; }
    s4 = xsub<PC>(s5, s4);
    s3 = xdiv<PC>(s4, s3);
    goto L_c51208;
L_c511aa:;
    s4 = s5;
    s3 = s4;
    goto L_c51204;
L_c511b0:;
    { double T = s5; s5 = s4; s4 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c5144a;
    s5 = s4;
    s5 = -s5;
    e.swf(esp + 0x20u, st32(s5));
    s5 = ld(e.srf(esp + 0x20u));
    { double A = s5, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c5145e;
    { double T = s5; s5 = s3; s3 = T; }
    { double A = s5, B = s4; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s6 = ld(e.srf(esp + 0x10u));
    if ((cf||zf)) goto L_c511e2;
    s7 = s5;
    s4 = xsub<PC>(s4, s7);
    s7 = s6;
    s4 = xdiv<PC>(s4, s7);
    goto L_c511e8;
L_c511e2:;
    s4 = s6;
    s6 = 0.0;
    { double T = s6; s6 = s4; s4 = T; }
L_c511e8:;
    { double T = s6; s6 = s4; s4 = T; }
    e.swf(esp + 0x20u, st32(s6));
    s6 = ld(e.srf(esp + 0x1cu));
    { double T = s6; s6 = s3; s3 = T; }
    { double A = s6, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s3 = s6;
    if ((cf||zf)) goto L_c51200;
    s3 = xsub<PC>(s3, s5);
    s3 = xdiv<PC>(s3, s4);
    goto L_c51208;
L_c51200:;
L_c51204:;
    s3 = 1.0;
L_c51208:;
    e.swf(esp + 0x1cu, st32(s3));
    s3 = ld(e.srf(esp + 0x20u));
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c51228;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    e.sw32(esp + 0x18u, x0.u[0]);
    s2 = ld(e.srf(esp + 0x18u));
    edi = ecx;
L_c51228:;
    s3 = ld(e.srf(esp + 0x1cu));
    s4 = ld(e.srf(esp + 0x14u));
    { double A = s4, B = s3; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c51242;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    e.sw32(esp + 0x14u, x0.u[0]);
L_c51242:;
    s3 = ld(e.srf(esp + 0x14u));
    { double T = s3; s3 = s2; s2 = T; }
    { double A = s3, B = s2; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s2 = s3;
    if (!(cf||zf)) goto L_c5143a;
    ecx = (u32)(ecx + 0x1u);
    edx = (u32)(edx + 0x4u);
    { u32 A = ecx, B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c51126; }
    s3 = ld(e.srf(esp + 0x24u));
    esi = e.sr32(ebp + 0x8u);
    s4 = ld(e.srf(esp + 0x30u));
    s5 = s4;
    s3 = xsub<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x3cu, st32(s4));
    s4 = ld(e.srf(esp + 0x28u));
    s5 = ld(e.srf(esp + 0x34u));
    s6 = s5;
    s4 = xsub<PC>(s4, s6);
    { double T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x40u, st32(s5));
    s5 = ld(e.srf(esp + 0x2cu));
    s6 = ld(e.srf(esp + 0x38u));
    s7 = s6;
    s5 = xsub<PC>(s5, s7);
    { double T = s6; s6 = s5; s5 = T; }
    e.swf(esp + 0x44u, st32(s6));
    s6 = ld(e.srf(esp + 0x3cu));
    s6 = xmul<PC>(s6, s2);
    e.swf(esp + 0x24u, st32(s6));
    s6 = ld(e.srf(esp + 0x40u));
    s6 = xmul<PC>(s6, s2);
    e.swf(esp + 0x28u, st32(s6));
    s6 = ld(e.srf(esp + 0x44u));
    s2 = xmul<PC>(s2, s6);
    { double T = s5; s5 = s2; s2 = T; }
    e.swf(esp + 0x2cu, st32(s5));
    s5 = ld(e.srf(esp + 0x24u));
    s3 = xadd<PC>(s3, s5);
    { double T = s4; s4 = s3; s3 = T; }
    e.swf(esp + 0x30u, st32(s4));
    s3 = xadd<PC>(s3, ld(e.srf(esp + 0x28u)));
    e.swf(esp + 0x34u, st32(s3));
    s2 = xadd<PC>(s2, ld(e.srf(esp + 0x2cu)));
    e.swf(esp + 0x38u, st32(s2));
    s2 = ld(e.srf(esp + 0x34u));
    s3 = s2;
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x54u)));
    s4 = ld(e.srf(esp + 0x30u));
    s5 = s4;
    s1 = xmul<PC>(s1, s5);
    { double T = s4; s4 = s3; s3 = T; }
    s1 = xadd<PC>(s1, s4);
    s4 = ld(e.srf(esp + 0x38u));
    s5 = s4;
    s5 = xmul<PC>(s5, ld(e.srf(esp + 0x60u)));
    s1 = xadd<PC>(s1, s5);
    s5 = ld(e.srf(esp + 0x6cu));
    s1 = xadd<PC>(s1, s5);
    { double T = s4; s4 = s1; s1 = T; }
    e.swf(esp + 0x3cu, st32(s4));
    eax = e.sr32(esp + 0x3cu);
    e.w32(esi, eax);
    s4 = s3;
    s0 = xmul<PC>(s0, s4);
    s4 = s2;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x58u)));
    s0 = xadd<PC>(s0, s4);
    s4 = s1;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x64u)));
    s0 = xadd<PC>(s0, s4);
    s4 = ld(e.srf(esp + 0x70u));
    s0 = xadd<PC>(s0, s4);
    { double T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x40u, st32(s3));
    ecx = e.sr32(esp + 0x40u);
    s3 = ld(e.srf(esp + 0x50u));
    e.w32(esi + 0x4u, ecx);
    s0 = xmul<PC>(s0, s3);
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x5cu)));
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x68u)));
    s0 = xadd<PC>(s0, s1);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x74u)));
    e.swf(esp + 0x44u, st32(s0));
    edx = e.sr32(esp + 0x44u);
    s0 = 0.0;
    e.w32(esi + 0x8u, edx);
    e.swf(esp + 0x24u, st32(s0));
    e.swf(esp + 0x28u, st32(s0));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0x30u, st32(s0));
    s0 = ld(e.srf(esp + edi * 4 + 0x34u));
    e.swf(esp + edi * 4 + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x2cu));
    s1 = ld(e.srf(esp + 0x28u));
    s2 = ld(e.srf(esp + 0x30u));
    s3 = s1;
    s1 = xmul<PC>(s1, s3);
    s3 = s0;
    s0 = xmul<PC>(s0, s3);
    { double T = s2; s2 = s1; s1 = T; }
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, s1);
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc51395u); CallRet r = e.call(0x4011d0u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc51395u, 1); eax = r.eax; edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_SqrtFloat
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = ld(e.srf(esp + 0x20u));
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
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x54u)));
    s2 = ld(e.srf(esp + 0x24u));
    s3 = s2;
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x48u)));
    s1 = xadd<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = s3;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x60u)));
    s1 = xadd<PC>(s1, s4);
    { double T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x3cu, st32(s3));
    eax = e.sr32(esp + 0x3cu);
    e.w32(esi + 0xcu, eax);
    s3 = s2;
    eax = (eax & 0xFFFFFF00u) | (u8)(0x1u);
    s3 = xmul<PC>(s3, ld(e.srf(esp + 0x4cu)));
    s4 = s0;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x58u)));
    s3 = xadd<PC>(s3, s4);
    s4 = s1;
    s4 = xmul<PC>(s4, ld(e.srf(esp + 0x64u)));
    s3 = xadd<PC>(s3, s4);
    e.swf(esp + 0x40u, st32(s3));
    ecx = e.sr32(esp + 0x40u);
    e.w32(esi + 0x10u, ecx);
    s2 = xmul<PC>(s2, ld(e.srf(esp + 0x50u)));
    s3 = ld(e.srf(esp + 0x5cu));
    s0 = xmul<PC>(s0, s3);
    s0 = xadd<PC>(s0, s2);
    s1 = xmul<PC>(s1, ld(e.srf(esp + 0x68u)));
    s0 = xadd<PC>(s0, s1);
    e.swf(esp + 0x44u, st32(s0));
    edx = e.sr32(esp + 0x44u);
    e.w32(esi + 0x14u, edx);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_c51434:;
L_c5143a:;
    s0 = s2;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_c5144a:;
    s3 = s4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    s0 = s2;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
L_c5145e:;
    s3 = s5;
    edi = e.sr32(esp); esp += 4;
    eax = (eax & 0xFFFFFF00u) | (u8)(0u);
    s0 = s3;
    esi = e.sr32(esp); esp += 4;
    s1 = s2;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 20u); return CallRet{eax, 0.0, edx};
}

// 0xc42ed0 Dyn_LCPSolver2_SolveFrictionRows: 218 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c42ed0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x54u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = 0u;
    edi = 0u;
    { u32 A = e.r32(ebx + 0xeac4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, edi);
    if ((zf||sf!=of)) goto L_c431bd;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x18u, esi);
    e.sw32(esp + 0x1cu, esi);
    goto L_c42f04;
L_c42f00:;
    esi = e.sr32(esp + 0x18u);
L_c42f04:;
    eax = e.r32(ebx + 0xea98u);
    ecx = (u32)(i32)(int16_t)e.r16(eax + edi * 4);
    edx = (u32)(i32)(int16_t)e.r16(eax + edi * 4 + 0x2u);
    ebp = e.r32(ebx + 0xeaa0u);
    eax = eax + edi * 4;
    eax = e.r32(ebx + 0xeaa4u);
    eax = e.r32(eax + edi * 4);
    e.sw32(esp + 0xcu, eax);
    eax = e.r32(ebx + 0xea9cu);
    eax = (u32)(eax + esi);
    ebp = (u32)(ebp + esi);
    { u32 A = e.sr32(esp + 0xcu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    esi = e.r32(ebx + 0xea6cu);
    if ((zf||sf!=of)) goto L_c4319c;
    ecx = ecx + ecx * 2;
    edx = edx + edx * 2;
    { u32 A = ecx; u32 R = A << 4; ecx = R; }
    { u32 A = edx; u32 R = A << 4; edx = R; }
    ecx = (u32)(ecx + esi);
    edx = (u32)(edx + esi);
    esi = e.sr32(esp + 0x1cu);
    e.sw32(esp + 0x10u, esi);
    esi = ebp + 0x1cu;
    ebp = (u32)(ebp - eax);
    edi = eax + 0x14u;
    eax = e.sr32(esp + 0xcu);
    e.sw32(esp + 0x28u, eax);
    eax = e.sr32(esp + 0x10u);
    e.sw32(esp + 0x2cu, ebp);
    goto L_c42f80;
L_c42f80:;
    ebp = e.r32(ebx + 0xeaacu);
    s0 = ld(e.rf(eax + ebp));
    ebp = e.r32(ebx + 0xeaa8u);
    s1 = ld(e.rf(edi - 0x10u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x4u)));
    s2 = ld(e.rf(edi - 0x14u));
    s2 = xmul<PC>(s2, ld(e.rf(ecx)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(edi - 0xcu));
    s2 = xmul<PC>(s2, ld(e.rf(ecx + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    s1 = ld(e.rf(edi - 0x4u));
    s1 = xmul<PC>(s1, ld(e.rf(ecx + 0x10u)));
    s2 = ld(e.rf(edi - 0x8u));
    s2 = xmul<PC>(s2, ld(e.rf(ecx + 0xcu)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(ecx + 0x14u));
    s2 = xmul<PC>(s2, ld(e.rf(edi)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    s1 = ld(e.rf(edi + 0x8u));
    s1 = xmul<PC>(s1, ld(e.rf(edx + 0x4u)));
    s2 = ld(e.rf(edi + 0x4u));
    s2 = xmul<PC>(s2, ld(e.rf(edx)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(edi + 0xcu));
    s2 = xmul<PC>(s2, ld(e.rf(edx + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    s1 = ld(e.rf(edi + 0x14u));
    s1 = xmul<PC>(s1, ld(e.rf(edx + 0x10u)));
    s2 = ld(e.rf(edi + 0x10u));
    s2 = xmul<PC>(s2, ld(e.rf(edx + 0xcu)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(edi + 0x18u));
    s2 = xmul<PC>(s2, ld(e.rf(edx + 0x14u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x24u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x24u)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xmul<PC>(s0, ld(e.rf(eax + ebp)));
    ebp = e.r32(ebx + 0xeabcu);
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + ebp)));
    ebp = e.r32(ebx + 0xeab4u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = ld(e.rf(eax + ebp));
    eax = e.r32(ebx + 0xeab0u);
    ebp = e.sr32(esp + 0x14u);
    s0 = xmul<PC>(s0, ld(e.rf(eax + ebp * 4)));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s1 = s0;
    s1 = -s1;
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0xcu));
    s2 = ld(e.srf(esp + 0x20u));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c43062;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
    s0 = s1;
    goto L_c4306e;
L_c43062:;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c43074;
    x0 = X{{e.sr32(esp + 0x24u), 0u, 0u, 0u}};
L_c4306e:;
    e.sw32(esp + 0xcu, x0.u[0]);
L_c43074:;
    ebp = e.r32(ebx + 0xeabcu);
    s0 = ld(e.srf(esp + 0xcu));
    eax = e.sr32(esp + 0x10u);
    s0 = xsub<PC>(s0, ld(e.rf(ebp + eax)));
    ebp = (u32)(ebp + eax);
    x0 = X{{e.sr32(esp + 0xcu), 0u, 0u, 0u}};
    e.w32(ebp, x0.u[0]);
    e.swf(esp + 0x24u, st32(s0));
    ebp = e.sr32(esp + 0x2cu);
    s0 = ld(e.rf(esi - 0x1cu));
    s1 = ld(e.srf(esp + 0x24u));
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi - 0x18u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.rf(esi - 0x14u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x38u, st32(s1));
    s1 = ld(e.srf(esp + 0x30u));
    s1 = xadd<PC>(s1, ld(e.rf(ecx)));
    e.wf(ecx, st32(s1));
    s1 = ld(e.rf(ecx + 0x4u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x34u)));
    e.wf(ecx + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x38u));
    s1 = xadd<PC>(s1, ld(e.rf(ecx + 0x8u)));
    e.wf(ecx + 0x8u, st32(s1));
    s1 = ld(e.rf(esi - 0x10u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.rf(esi - 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(edi + ebp));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.rf(ecx + 0xcu));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x3cu)));
    e.wf(ecx + 0xcu, st32(s1));
    s1 = ld(e.rf(ecx + 0x10u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.wf(ecx + 0x10u, st32(s1));
    s1 = ld(e.rf(ecx + 0x14u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.wf(ecx + 0x14u, st32(s1));
    s1 = ld(e.rf(esi - 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(esi));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.rf(esi + 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s1 = ld(e.srf(esp + 0x48u));
    s1 = xadd<PC>(s1, ld(e.rf(edx)));
    e.wf(edx, st32(s1));
    s1 = ld(e.rf(edx + 0x4u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x4cu)));
    e.wf(edx + 0x4u, st32(s1));
    s1 = ld(e.srf(esp + 0x50u));
    s1 = xadd<PC>(s1, ld(e.rf(edx + 0x8u)));
    e.wf(edx + 0x8u, st32(s1));
    s1 = ld(e.rf(esi + 0x8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.rf(esi + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x58u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(esi + 0x10u)));
    e.swf(esp + 0x5cu, st32(s0));
    s0 = ld(e.rf(edx + 0xcu));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x54u)));
    e.wf(edx + 0xcu, st32(s0));
    s0 = ld(e.rf(edx + 0x10u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x58u)));
    e.wf(edx + 0x10u, st32(s0));
    s0 = ld(e.rf(edx + 0x14u));
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x5cu)));
    eax = (u32)(eax + 0x4u);
    edi = (u32)(edi + 0x30u);
    esi = (u32)(esi + 0x30u);
    { u32 A = e.sr32(esp + 0x28u), B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; e.sw32(esp + 0x28u, R); (void)R; }
    e.wf(edx + 0x14u, st32(s0));
    e.sw32(esp + 0x10u, eax);
    if (!zf) { e.tick(); goto L_c42f80; }
    edi = e.sr32(esp + 0x14u);
L_c4319c:;
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + 0xc0u));
    e.sw32(esp + 0x1cu, (u32)(e.sr32(esp + 0x1cu) + 0x10u));
    edi = (u32)(edi + 0x1u);
    { u32 A = edi, B = (u32)(e.r32(ebx + 0xeac4u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x14u, edi);
    if ((sf!=of)) { e.tick(); goto L_c42f00; }
    ebp = e.sr32(esp); esp += 4;
L_c431bd:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x54u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc41ad0 Dyn_World_Construct: 421 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c41ad0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0;
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = 0xcc81a1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    eax = e.sr32(esp + 0x14u);
    s0 = ld(e.rf(eax));
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x1cu);
    e.wf(esi, st32(s0));
    ecx = e.r32(eax + 0x4u);
    e.w32(esi + 0x4u, ecx);
    edx = e.r32(eax + 0x8u);
    e.w32(esi + 0x8u, edx);
    ecx = e.r32(eax + 0xcu);
    e.w32(esi + 0xcu, ecx);
    edx = e.r32(eax + 0x20u);
    e.w32(esi + 0x10u, edx);
    s0 = ld(e.rf(eax + 0x28u));
    e.wf(esi + 0x14u, st32(s0));
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s0 = ld(e.rf(eax + 0x2cu));
    e.wf(esi + 0x18u, st32(s0));
    s0 = ld(e.rf(eax + 0x30u));
    e.wf(esi + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x34u));
    e.wf(esi + 0x20u, st32(s0));
    s0 = ld(e.rf(eax + 0x3cu));
    e.wf(esi + 0x28u, st32(s0));
    ecx = e.r32(eax + 0x10u);
    e.w32(esi + 0x34u, ecx);
    edx = e.r32(eax + 0x24u);
    e.w32(esi + 0x38u, edx);
    s0 = ld(e.rf(eax + 0x14u));
    e.wf(esi + 0x3cu, st32(s0));
    ecx = esi + 0x4cu;
    s0 = ld(e.rf(eax + 0x18u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.wf(esi + 0x40u, st32(s0));
    eax = e.r32(eax + 0x1cu);
    e.w32(esi + 0x44u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41b52u); CallRet r = e.call(0x409170u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41b52u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_BodyPool_Construct_00409170
    edx = esi + 0x170u;
    ebp = 0u;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x1cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41b64u); CallRet r = e.call(0x409170u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41b64u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_BodyPool_Construct_00409170
    eax = esi + 0x294u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1cu, 0x1u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41b75u); CallRet r = e.call(0x409450u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41b75u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_MotionPool_Construct_00409450
    e.w32(esi + 0x438u, ebp);
    e.w32(esi + 0x43cu, ebp);
    e.w32(esi + 0x440u, ebp);
    e.w32(esi + 0x44cu, ebp);
    e.w32(esi + 0x450u, ebp);
    e.w32(esi + 0x454u, ebp);
    e.w32(esi + 0x448u, esi);
    e.w32(esi + 0x45cu, ebp);
    e.w32(esi + 0x460u, ebp);
    e.w32(esi + 0x464u, ebp);
    e.w32(esi + 0x468u, ebp);
    e.w32(esi + 0x46cu, ebp);
    e.w32(esi + 0x470u, ebp);
    e.w32(esi + 0x474u, ebp);
    e.w32(esi + 0x478u, ebp);
    e.w32(esi + 0x47cu, ebp);
    e.w32(esi + 0x480u, ebp);
    e.w32(esi + 0x484u, ebp);
    e.w32(esi + 0x488u, ebp);
    ebx = (ebx & 0xFFFFFF00u) | (u8)(0x8u);
    { u32 V = 0xe8u; esp -= 4; e.sw32(esp, V); }
    e.sw8(esp + 0x1cu, (u8)ebx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41bf7u); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41bf7u, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x24u, eax);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x18u, 0x9u);
    if (zf) goto L_c41c10;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc41c0eu); CallRet r = e.call(0xc38070u, ecx, A, 2, RET_EAX, edx); e.popchk(0xc41c0eu, 2); eax = r.eax; edx = r.edx; esp += 8; }   // DYN_CollisionSystem_Construct_00C38070
    goto L_c41c12;
L_c41c10:;
    eax = 0u;
L_c41c12:;
    e.sw8(esp + 0x18u, (u8)ebx);
    x0 = X{{0u, 0u, 0u, 0u}};
    e.w32(esi + 0x444u, eax);
    eax = e.r32(0x109e9fcu);
    e.w32(esi + 0x48u, x0.u[0]);
    e.w32(esi + 0x2cu, ebp);
    e.w32(esi + 0x24u, ebp);
    ecx = e.r32(eax + 0x10u);
    edi = e.r32(ecx + 0x4u);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x460u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41d18;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x464u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41ce8;
    edx = edi + edi * 2;
    edx = (u32)(edx + edx);
    edx = (u32)(edx + edx);
    edx = (u32)(edx + edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x464u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41c62u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41c62u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esp = (u32)(esp + 0x4u);
    ebx = eax;
    edx = 0u;
    { u32 A = e.r32(esi + 0x460u), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.sw32(esp + 0x24u, ebx);
    if ((cf||zf)) goto L_c41ccd;
    ebp = 0xfffffff8u;
    eax = ebx + 0x8u;
    ebp = (u32)(ebp - ebx);
L_c41c80:;
    ecx = eax - 0x8u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c41cbf;
    ecx = eax + ebp;
    ecx = (u32)(ecx + e.r32(esi + 0x45cu));
    e.w32(eax - 0x8u, 0xd7a080u);
    ebx = e.r32(ecx + 0x4u);
    e.w32(eax - 0x4u, ebx);
    e.w32(eax - 0x8u, 0xd7a088u);
    ebx = e.r32(ecx + 0x8u);
    e.w32(eax, ebx);
    ebx = e.r32(ecx + 0xcu);
    e.w32(eax + 0x4u, ebx);
    ebx = e.r32(ecx + 0x10u);
    e.w32(eax + 0x8u, ebx);
    s0 = ld(e.rf(ecx + 0x14u));
    ebx = e.sr32(esp + 0x24u);
    e.wf(eax + 0xcu, st32(s0));
L_c41cbf:;
    edx = (u32)(edx + 0x1u);
    eax = (u32)(eax + 0x18u);
    { u32 A = edx, B = (u32)(e.r32(esi + 0x460u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c41c80; }
L_c41ccd:;
    eax = e.r32(esi + 0x45cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c41ce0;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41cddu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41cddu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c41ce0:;
    e.w32(esi + 0x45cu, ebx);
    ebp = 0u;
L_c41ce8:;
    ecx = e.r32(esi + 0x460u);
    { u32 A = ecx, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c41d18;
    eax = ecx + ecx * 2;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    edx = edi;
    eax = (u32)(eax + eax);
    edx = (u32)(edx - ecx);
L_c41d00:;
    ecx = e.r32(esi + 0x45cu);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A + B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_c41d10;
    e.w32(ecx, 0xd7a088u);
L_c41d10:;
    eax = (u32)(eax + 0x18u);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c41d00; }
L_c41d18:;
    e.w32(esi + 0x460u, edi);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x46cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41db6;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x470u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41d8c;
    edx = edi * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x470u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41d45u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41d45u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = e.r32(esi + 0x46cu), B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41d73;
    ecx = ebx;
L_c41d56:;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c41d65;
    edx = e.r32(esi + 0x468u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c41d65:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x46cu)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c41d56; }
L_c41d73:;
    eax = e.r32(esi + 0x468u);
    { u32 A = eax, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c41d86;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41d83u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41d83u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c41d86:;
    e.w32(esi + 0x468u, ebx);
L_c41d8c:;
    eax = e.r32(esi + 0x46cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c41db6;
    goto L_c41da0;
L_c41da0:;
    ecx = e.r32(esi + 0x468u);
    ecx = ecx + eax * 4;
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c41daf;
    e.w32(ecx, ebp);
L_c41daf:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c41da0; }
L_c41db6:;
    edx = e.r32(0x109e9fcu);
    e.w32(esi + 0x46cu, edi);
    eax = e.r32(edx + 0x10u);
    ebp = e.r32(eax + 0x4u);
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x478u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41ea8;
    { u32 A = ebp, B = (u32)(e.r32(esi + 0x47cu)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41e79;
    ecx = ebp + ebp * 2;
    ecx = (u32)(ecx + ecx);
    ecx = (u32)(ecx + ecx);
    ecx = (u32)(ecx + ecx);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x47cu, ebp);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41df6u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41df6u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edx = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x478u), B = (u32)(edx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    e.sw32(esp + 0x24u, ebx);
    if ((cf||zf)) goto L_c41e60;
    edi = 0xfffffff8u;
    eax = ebx + 0x8u;
    edi = (u32)(edi - ebx);
L_c41e13:;
    ecx = eax - 0x8u;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c41e52;
    ecx = edi + eax;
    ecx = (u32)(ecx + e.r32(esi + 0x474u));
    e.w32(eax - 0x8u, 0xd7a080u);
    ebx = e.r32(ecx + 0x4u);
    e.w32(eax - 0x4u, ebx);
    e.w32(eax - 0x8u, 0xd7a090u);
    ebx = e.r32(ecx + 0x8u);
    e.w32(eax, ebx);
    ebx = e.r32(ecx + 0xcu);
    e.w32(eax + 0x4u, ebx);
    ebx = e.r32(ecx + 0x10u);
    e.w32(eax + 0x8u, ebx);
    s0 = ld(e.rf(ecx + 0x14u));
    ebx = e.sr32(esp + 0x24u);
    e.wf(eax + 0xcu, st32(s0));
L_c41e52:;
    edx = (u32)(edx + 0x1u);
    eax = (u32)(eax + 0x18u);
    { u32 A = edx, B = (u32)(e.r32(esi + 0x478u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c41e13; }
L_c41e60:;
    eax = e.r32(esi + 0x474u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c41e73;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41e70u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41e70u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c41e73:;
    e.w32(esi + 0x474u, ebx);
L_c41e79:;
    ecx = e.r32(esi + 0x478u);
    { u32 A = ecx, B = (u32)(ebp); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c41ea8;
    eax = ecx + ecx * 2;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    edx = ebp;
    eax = (u32)(eax + eax);
    edx = (u32)(edx - ecx);
L_c41e90:;
    ecx = e.r32(esi + 0x474u);
    { u32 A = ecx, B = (u32)(eax); u32 R = (u32)(A + B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_c41ea0;
    e.w32(ecx, 0xd7a090u);
L_c41ea0:;
    eax = (u32)(eax + 0x18u);
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c41e90; }
L_c41ea8:;
    edi = ebp;
    e.w32(esi + 0x478u, ebp);
    { u32 A = edi, B = (u32)(e.r32(esi + 0x484u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41f4a;
    { u32 A = edi, B = (u32)(e.r32(esi + 0x488u)); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41f1e;
    edx = edi * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x488u, edi);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41ed7u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41ed7u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x484u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41f05;
    ecx = ebx;
L_c41ee8:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c41ef7;
    edx = e.r32(esi + 0x480u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c41ef7:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x484u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c41ee8; }
L_c41f05:;
    eax = e.r32(esi + 0x480u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c41f18;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41f15u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41f15u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c41f18:;
    e.w32(esi + 0x480u, ebx);
L_c41f1e:;
    eax = e.r32(esi + 0x484u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c41f4a;
    goto L_c41f30;
L_c41f30:;
    ecx = e.r32(esi + 0x480u);
    ecx = ecx + eax * 4;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c41f43;
    e.w32(ecx, 0x0u);
L_c41f43:;
    eax = (u32)(eax + 0x1u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c41f30; }
L_c41f4a:;
    ecx = 0u;
    e.w32(esi + 0x484u, edi);
    { u32 A = e.r32(esi + 0x460u), B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c41fa4;
    eax = 0u;
L_c41f60:;
    edx = e.r32(esi + 0x45cu);
    e.w32(edx + eax + 0x8u, esi);
    edx = e.r32(esi + 0x45cu);
    edi = e.r32(esi + 0x468u);
    edx = (u32)(edx + eax);
    e.w32(edi + ecx * 4, edx);
    edx = e.r32(esi + 0x474u);
    e.w32(edx + eax + 0x8u, esi);
    edx = e.r32(esi + 0x474u);
    edi = e.r32(esi + 0x480u);
    edx = (u32)(edx + eax);
    e.w32(edi + ecx * 4, edx);
    ecx = (u32)(ecx + 0x1u);
    eax = (u32)(eax + 0x18u);
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x460u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c41f60; }
L_c41fa4:;
    { u32 A = e.r32(esi + 0x2a0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c42072;
    { u32 V = 0x30d40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc41fbbu); CallRet r = e.call(0xbf9f1au, ecx, A, 1, RET_EAX, edx); e.popchk(0xc41fbbu, 0); eax = r.eax; edx = r.edx; }   // _malloc
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    eax = ebx + 0xc4u;
    ecx = 0x3e7u;
    goto L_c41fd0;
L_c41fd0:;
    edx = eax + 0x4u;
    e.w32(eax, edx);
    eax = (u32)(eax + 0xc8u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c41fd0; }
    e.w32(ebx + 0x30d3cu, ecx);
    eax = e.r32(esi + 0x29cu);
    { u32 A = e.r32(esi + 0x298u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x2a0u, ebx);
    if (!zf) goto L_c42056;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x29cu, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4200du); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4200du, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x298u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4203d;
    ecx = edi;
    edi = edi;
L_c42020:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4202f;
    edx = e.r32(esi + 0x294u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c4202f:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x298u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c42020; }
L_c4203d:;
    eax = e.r32(esi + 0x294u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c42050;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4204du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4204du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c42050:;
    e.w32(esi + 0x294u, edi);
L_c42056:;
    eax = e.r32(esi + 0x298u);
    ecx = e.r32(esi + 0x294u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4206b;
    e.w32(eax, ebx);
L_c4206b:;
    e.w32(esi + 0x298u, (u32)(e.r32(esi + 0x298u) + 0x1u));
L_c42072:;
    eax = e.r32(esi + 0x2a0u);
    edx = e.r32(eax + 0xc4u);
    e.w32(esi + 0x434u, (u32)(e.r32(esi + 0x434u) + 0x1u));
    e.w32(esi + 0x2a0u, edx);
    ecx = esi + 0x36cu;
    e.w32(eax + 0xc4u, ecx);
    edx = e.r32(esi + 0x42cu);
    e.w32(eax + 0xc0u, edx);
    ecx = e.r32(esi + 0x42cu);
    { u32 V = 0xc0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    e.w32(ecx + 0xc4u, eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x42cu, eax);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc420c2u); CallRet r = e.call(0xbf79f0u, ecx, A, 3, RET_EAX, edx); e.popchk(0xc420c2u, 0); eax = r.eax; edx = r.edx; }   // _memset
    ecx = e.sr32(esp + 0x1cu);
    esp = (u32)(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xc41230 BSP_DynRing_TestPrevious_00C41230: 74 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c41230(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    edx = e.r32(ecx + 0x34u);
    eax = e.r32(ecx + 0x8u);
    eax = e.r32(eax);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(ecx + 0xcu);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ebp + edx * 4);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.r32(eax + esi * 8 + 0x4u);
    esi = e.r32(eax + esi * 8);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + edx * 8 + 0x4u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + edx * 8);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0x18u);
    esi = e.r32(esi + edx * 4);
    edi = e.r32(eax + esi * 8 + 0x4u);
    eax = e.r32(eax + esi * 8);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xc41268u); CallRet r = e.call(0xc377f0u, ecx, A, 6, RET_EAX, edx); e.popchk(0xc41268u, 6); edx = r.edx; eax = r.eax; esp += 24; }   // BSP_DynMath_Ccw_00C377F0
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c41270;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c41270:;
    edi = e.r32(ecx + 0x18u);
    edx = e.r32(edi + edx * 4);
    eax = e.r32(ecx + 0x8u);
    eax = e.r32(eax);
    esi = e.r32(ecx + 0x30u);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    ebx = e.r32(eax + edx * 8 + 0x4u);
    edx = e.r32(eax + edx * 8);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(eax + esi * 8 + 0x4u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(eax + esi * 8);
    esi = e.r32(edi + esi * 4);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = e.r32(eax + esi * 8 + 0x4u);
    eax = e.r32(eax + esi * 8);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12), e.sr32(esp + 16), e.sr32(esp + 20)}; e.retslot(esp - 4, 0xc412a2u); CallRet r = e.call(0xc377f0u, ecx, A, 6, RET_EAX, edx); e.popchk(0xc412a2u, 6); edx = r.edx; eax = r.eax; esp += 24; }   // BSP_DynMath_Ccw_00C377F0
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c412ab;
    ebx = e.sr32(esp); esp += 4;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c412ab:;
    eax = e.r32(ecx + 0x34u);
    ebx = e.r32(ecx + 0x30u);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    edx = edi;
    edx = e.r32(edx + eax * 4);
    eax = e.r32(ebp + ebx * 4);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8), e.sr32(esp + 12)}; e.retslot(esp - 4, 0xc412c3u); CallRet r = e.callx(0xc410e0u, ecx, A, 4, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc412c3u, 4); eax = r.eax; edx = r.edx; esp += 16; }   // BSP_DynRing_TriangleWalkClear_00C410E0
    ebx = e.sr32(esp); esp += 4;
    { u32 A = eax; u32 R = (u32)(0u - A); cf = A != 0; eax = R; }
    edi = e.sr32(esp); esp += 4;
    eax = (u32)(cf ? 0xFFFFFFFFu : 0u);
    esi = e.sr32(esp); esp += 4;
    { u32 A = eax; u32 R = (u32)(0u - A); eax = R; }
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc43c00 DYN_Body_ReleasePooledStorage_00C43C00: 38 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c43c00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = 0u;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc81ddu; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.sr32(esp + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x14u, 0x0u);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc43c29u); CallRet r = e.call(0xc43aa0u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc43c29u, 1); eax = r.eax; edx = r.edx; esp += 4; }   // DYN_Body_ClearManifolds_00C43AA0
    { u8 A = e.r8(esi + 0x50u), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) goto L_c43c70;
    ecx = e.r32(esi + 0x4u);
    edx = e.r32(ecx + 0xc4u);
    eax = e.r32(esi);
    edi = e.r32(ecx + 0xc0u);
    e.w32(edx + 0xc0u, edi);
    edx = e.r32(ecx + 0xc0u);
    edi = e.r32(ecx + 0xc4u);
    eax = (u32)(eax + 0x294u);
    e.w32(edx + 0xc4u, edi);
    edx = e.r32(eax + 0xcu);
    e.w32(ecx + 0xc4u, edx);
    e.w32(eax + 0x1a0u, (u32)(e.r32(eax + 0x1a0u) + 0xffffffffu));
    e.w32(eax + 0xcu, ecx);
L_c43c70:;
    esi = e.r32(esi + 0x74u);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c43c80;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc43c7du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc43c7du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c43c80:;
    ecx = e.sr32(esp + 0x8u);
    edi = e.sr32(esp); esp += 4;
    ;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0xcu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc55d30 Dyn_SAPRadixBroadPhaseManager_CreateObject_00C55D30: 39 lenh exe, ret 0xc
template <int PC, class E> CallRet l_c55d30(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x24u; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc55d3bu); CallRet r = e.call(0xbf681bu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc55d3bu, 0); eax = r.eax; edx = r.edx; }   // operator_new_00bf681b
    esp = (u32)(esp + 0x4u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c55d85;
    ecx = e.sr32(esp + 0xcu);
    edx = (edx & 0xFFFFFF00u) | (u8)(e.sr8(esp + 0x14u));
    e.w32(eax, ecx);
    ecx = e.sr32(esp + 0x10u);
    e.w8(eax + 0x1cu, (u8)edx);
    edx = e.r32(ecx);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(ecx + 0x4u);
    e.w32(eax + 0x8u, edx);
    edx = e.r32(ecx + 0x8u);
    e.w32(eax + 0xcu, edx);
    edx = e.r32(ecx + 0xcu);
    e.w32(eax + 0x10u, edx);
    edx = e.r32(ecx + 0x10u);
    e.w32(eax + 0x14u, edx);
    ecx = e.r32(ecx + 0x14u);
    edi = eax;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(eax + 0x18u, ecx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc55d7eu); CallRet r = e.callx(0xc37180u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc55d7eu, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DynRadixEntries_AppendObject_00C37180
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
L_c55d85:;
    edi = 0u;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc55d8du); CallRet r = e.callx(0xc37180u, ecx, A, 1, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc55d8du, 1); eax = r.eax; edx = r.edx; esp += 4; }   // BSP_DynRadixEntries_AppendObject_00C37180
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 16u); return CallRet{eax, 0.0, edx};
}

// 0xc48fd0 BSP_DynGeneralConvexIntersect_ConstructGlobal: 122 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c48fd0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    bool sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x2710u; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0x109ecc0u; esp -= 4; e.sw32(esp, V); }
    e.w32(0x109ea48u, 0xd7a1a8u);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xc48ff2u); CallRet r = e.call(e.r32(0xce2154u), ecx, A, 2, RET_EAX, edx); e.popchk(0xc48ff2u, 2); eax = r.eax; edx = r.edx; esp += 8; }   // 
    s0 = 0.0;
    e.w64f(0x109ea50u, s0);
    s1 = 1.0;
    e.w64f(0x109ea58u, s1);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.w64f(0x109ea60u, s1);
    e.w64f(0x109ea68u, s1);
    s2 = e.r64f(0xd7a250u);
    e.w64f(0x109ea70u, s2);
    e.w64f(0x109eab8u, s2);
    e.w64f(0x109ead0u, s2);
    e.w64f(0x109ead8u, s2);
    e.w64f(0x109eaf0u, s2);
    e.w64f(0x109eb08u, s2);
    e.w64f(0x109eb78u, s2);
    e.w64f(0x109eb90u, s2);
    e.w64f(0x109eba8u, s2);
    e.w64f(0x109ebb0u, s2);
    e.w64f(0x109ebc8u, s2);
    e.w64f(0x109ebe0u, s2);
    e.w64f(0x109ebe8u, s2);
    e.w64f(0x109ec00u, s2);
    e.w64f(0x109ec18u, s2);
    e.w64f(0x109ec30u, s2);
    e.w64f(0x109ec48u, s2);
    e.w64f(0x109ec50u, s2);
    e.w64f(0x109ec60u, s2);
    e.w64f(0x109ec68u, s2);
    e.w64f(0x109ec78u, s2);
    e.w64f(0x109ec80u, s2);
    e.w64f(0x109ec88u, s2);
    e.w64f(0x109ec90u, s2);
    e.w64f(0x109eca0u, s2);
    e.w64f(0x109eca8u, s2);
    e.w64f(0x109ecb8u, s2);
    e.w64f(0x109ea78u, s1);
    e.w64f(0x109ea80u, s1);
    e.w64f(0x109ea98u, s1);
    e.w64f(0x109eaa0u, s1);
    e.w64f(0x109eab0u, s1);
    e.w64f(0x109eac8u, s1);
    e.w64f(0x109eae0u, s1);
    e.w64f(0x109eae8u, s1);
    e.w64f(0x109eaf8u, s1);
    e.w64f(0x109eb18u, s1);
    e.w64f(0x109eb20u, s1);
    e.w64f(0x109eb38u, s1);
    e.w64f(0x109eb60u, s1);
    e.w64f(0x109eb98u, s1);
    e.w64f(0x109ebc0u, s1);
    e.w64f(0x109ebf0u, s1);
    e.w64f(0x109ebf8u, s1);
    e.w64f(0x109ec10u, s1);
    e.w64f(0x109ec38u, s1);
    e.w64f(0x109ec70u, s1);
    e.w64f(0x109ec98u, s1);
    e.w64f(0x109ea88u, s0);
    e.w64f(0x109ea90u, s0);
    e.w64f(0x109eaa8u, s0);
    e.w64f(0x109eac0u, s0);
    e.w64f(0x109eb00u, s0);
    e.w64f(0x109eb10u, s0);
    e.w64f(0x109eb28u, s0);
    e.w64f(0x109eb30u, s0);
    e.w64f(0x109eb40u, s0);
    e.w64f(0x109eb48u, s0);
    e.w64f(0x109eb50u, s0);
    e.w64f(0x109eb58u, s0);
    e.w64f(0x109eb68u, s0);
    e.w64f(0x109eb70u, s0);
    e.w64f(0x109eb80u, s0);
    e.w64f(0x109eb88u, s0);
    e.w64f(0x109eba0u, s0);
    e.w64f(0x109ebb8u, s0);
    e.w64f(0x109ebd0u, s0);
    e.w64f(0x109ebd8u, s0);
    e.w64f(0x109ec08u, s0);
    esi = 0x109ea60u;
    e.w64f(0x109ec20u, s0);
    e.w64f(0x109ec28u, s0);
    e.w64f(0x109ec40u, s0);
    e.w64f(0x109ec58u, s0);
    e.w64f(0x109ecb0u, s0);
L_c491d7:;
    s0 = e.r64f(esi - 0x8u);
    s1 = e.r64f(esi - 0x10u);
    s2 = e.r64f(esi);
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_crt_sqrt<PC>(s0);
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    esi = (u32)(esi + 0x18u);
    { u32 A = esi, B = (u32)(0x109ecd0u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(esi - 0x28u));
    e.w64f(esi - 0x28u, s1);
    s1 = e.r64f(esi - 0x20u);
    s1 = ext_mul<PC>(s1, s0);
    e.w64f(esi - 0x20u, s1);
    s0 = ext_mul<PC>(s0, e.r64f(esi - 0x18u));
    e.w64f(esi - 0x18u, s0);
    if ((sf!=of)) { e.tick(); goto L_c491d7; }
    eax = 0x109ea48u;
    esi = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc3f650 Dyn_Manifold_MatchContactPoint: 89 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c3f650(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x24u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(eax + 0xc8u);
    edx = 0u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = false; (void)R; }
    if ((zf||sf!=of)) goto L_c3f73f;
    x0 = X{{e.r32(edi), 0u, 0u, 0u}};
    s0 = ld(e.rf(0xd7a2d8u));
    e.sw32(esp + 0x4u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x4u), 0u, 0u, 0u}};
    s1 = ld(e.srf(esp + 0x4u));
    e.sw32(esp + 0x8u, x0.u[0]);
    x0 = X{{e.r32(edi + 0x8u), 0u, 0u, 0u}};
    s2 = ld(e.srf(esp + 0x8u));
    e.sw32(esp + 0xcu, x0.u[0]);
    s3 = ld(e.srf(esp + 0xcu));
    ecx = eax + 0x1cu;
L_c3f699:;
    s4 = ld(e.rf(ecx - 0x8u));
    s4 = xsub<PC>(s4, s1);
    e.swf(esp + 0x10u, st32(s4));
    s4 = ld(e.rf(ecx - 0x4u));
    s4 = xsub<PC>(s4, s2);
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.rf(ecx));
    s4 = xsub<PC>(s4, s3);
    e.swf(esp + 0x18u, st32(s4));
    s4 = ld(e.srf(esp + 0x14u));
    s5 = ld(e.srf(esp + 0x10u));
    s6 = ld(e.srf(esp + 0x18u));
    s7 = s5;
    s5 = xmul<PC>(s5, s7);
    s7 = s4;
    s4 = xmul<PC>(s4, s7);
    { double T = s6; s6 = s5; s5 = T; }
    s4 = xadd<PC>(s4, s6);
    s5 = xmul<PC>(s5, s5);
    s4 = xadd<PC>(s4, s5);
    e.swf(esp + 0xcu, st32(s4));
    s4 = ld(e.srf(esp + 0xcu));
    { double T = s4; s4 = s0; s0 = T; }
    { double A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3f746;
    s4 = ld(e.rf(ecx + 0x4u));
    s4 = xsub<PC>(s4, ld(e.rf(edi + 0xcu)));
    e.swf(esp + 0x1cu, st32(s4));
    s4 = ld(e.rf(ecx + 0x8u));
    s4 = xsub<PC>(s4, ld(e.rf(edi + 0x10u)));
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.rf(ecx + 0xcu));
    s4 = xsub<PC>(s4, ld(e.rf(edi + 0x14u)));
    e.swf(esp + 0x24u, st32(s4));
    s4 = ld(e.srf(esp + 0x20u));
    s5 = ld(e.srf(esp + 0x1cu));
    s6 = ld(e.srf(esp + 0x24u));
    s7 = s5;
    s5 = xmul<PC>(s5, s7);
    s7 = s4;
    s4 = xmul<PC>(s4, s7);
    { double T = s6; s6 = s5; s5 = T; }
    s4 = xadd<PC>(s4, s6);
    s5 = xmul<PC>(s5, s5);
    s4 = xadd<PC>(s4, s5);
    e.swf(esp + 0xcu, st32(s4));
    s4 = ld(e.srf(esp + 0xcu));
    { double T = s4; s4 = s0; s0 = T; }
    { double A = s4, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    s0 = s4;
    if (!(cf||zf)) goto L_c3f746;
    edx = (u32)(edx + 0x1u);
    ecx = (u32)(ecx + 0x30u);
    { u32 A = edx, B = (u32)(esi); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c3f699; }
    s0 = s3;
    s1 = s2;
L_c3f73f:;
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
L_c3f746:;
    s0 = s3;
    eax = edx;
    s1 = s2;
    esi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc42230 Dyn_LCPSolver_SolveFrictionRows: 223 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c42230(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    double s0 = 0.0, s1 = 0.0, s2 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x48u);
    edx = e.r32(ecx + 0xea80u);
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.r32(ecx + 0xeaa8u);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = e.r32(ecx + 0xea7cu);
    eax = ebp + ebp * 2;
    { u32 A = eax; u32 R = A << 4; eax = R; }
    esi = (u32)(esi + eax);
    edx = (u32)(edx + eax);
    eax = ebp;
    eax = (u32)(eax + e.r32(ecx + 0xeaa4u));
    e.sw32(esp + 0xcu, esi);
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x10u, edx);
    e.sw32(esp + 0x1cu, ebp);
    if ((sf==of)) goto L_c42520;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    edx = (u32)(edx + 0x14u);
    esi = (u32)(esi + 0x14u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    goto L_c42280;
L_c42280:;
    eax = e.r32(ecx + 0xea84u);
    ebx = (u32)(i32)(int16_t)e.r16(eax + ebp * 4 + 0x2u);
    edi = (u32)(i32)(int16_t)e.r16(eax + ebp * 4);
    eax = eax + ebp * 4;
    eax = e.r32(ecx + 0xea6cu);
    ebx = ebx + ebx * 2;
    { u32 A = ebx; u32 R = A << 4; ebx = R; }
    e.sw32(esp + 0x1cu, ebx);
    ebx = e.r32(ecx + 0xea88u);
    edi = edi + edi * 2;
    { u32 A = edi; u32 R = A << 4; edi = R; }
    s0 = ld(e.rf(ebx + ebp * 4));
    ebx = e.sr32(esp + 0x14u);
    s1 = ld(e.rf(esi - 0x10u));
    s1 = xmul<PC>(s1, ld(e.rf(eax + edi + 0x4u)));
    s2 = ld(e.rf(eax + edi));
    s2 = xmul<PC>(s2, ld(e.rf(ebx)));
    ebx = e.sr32(esp + 0x1cu);
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(esi - 0xcu));
    s2 = xmul<PC>(s2, ld(e.rf(eax + edi + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.rf(esi - 0x4u));
    s1 = xmul<PC>(s1, ld(e.rf(eax + edi + 0x10u)));
    s2 = ld(e.rf(esi - 0x8u));
    s2 = xmul<PC>(s2, ld(e.rf(eax + edi + 0xcu)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(eax + edi + 0x14u));
    s2 = xmul<PC>(s2, ld(e.rf(esi)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.rf(esi + 0x8u));
    s1 = xmul<PC>(s1, ld(e.rf(ebx + eax + 0x4u)));
    s2 = ld(e.rf(esi + 0x4u));
    s2 = xmul<PC>(s2, ld(e.rf(ebx + eax)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(esi + 0xcu));
    s2 = xmul<PC>(s2, ld(e.rf(ebx + eax + 0x8u)));
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = ld(e.rf(esi + 0x14u));
    s1 = xmul<PC>(s1, ld(e.rf(ebx + eax + 0x10u)));
    s2 = ld(e.rf(esi + 0x10u));
    s2 = xmul<PC>(s2, ld(e.rf(ebx + eax + 0xcu)));
    s1 = xadd<PC>(s1, s2);
    s2 = ld(e.rf(esi + 0x18u));
    s2 = xmul<PC>(s2, ld(e.rf(ebx + eax + 0x14u)));
    eax = e.r32(ecx + 0xea98u);
    s1 = xadd<PC>(s1, s2);
    e.swf(esp + 0x20u, st32(s1));
    s0 = xsub<PC>(s0, ld(e.srf(esp + 0x20u)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xmul<PC>(s0, ld(e.rf(eax + ebp * 4)));
    eax = e.r32(ecx + 0xea8cu);
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s0 = xadd<PC>(s0, ld(e.rf(eax + ebp * 4)));
    ebp = (u32)(ebp - e.r32(ecx + 0xeaa8u));
    eax = e.r32(ecx + 0xea9cu);
    ebp = (u32)(ebp + ebp);
    e.swf(esp + 0x10u, st32(s0));
    ebp = (u32)(ebp + ebp);
    s0 = ld(e.rf(eax + ebp));
    eax = e.r32(ecx + 0xea8cu);
    s0 = xmul<PC>(s0, ld(e.rf(eax + ebp)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = s0;
    s1 = -s1;
    e.swf(esp + 0x1cu, st32(s1));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = ld(e.srf(esp + 0x1cu));
    { double A = s2, B = s1; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c423bb;
    x0 = X{{e.sr32(esp + 0x1cu), 0u, 0u, 0u}};
    s0 = s1;
    goto L_c423c7;
L_c423bb:;
    { double A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if ((cf||zf)) goto L_c423cd;
    x0 = X{{e.sr32(esp + 0x20u), 0u, 0u, 0u}};
L_c423c7:;
    e.sw32(esp + 0x10u, x0.u[0]);
L_c423cd:;
    ebp = e.sr32(esp + 0x24u);
    s0 = ld(e.srf(esp + 0x10u));
    s0 = xsub<PC>(s0, ld(e.rf(eax + ebp * 4)));
    x0 = X{{e.sr32(esp + 0x10u), 0u, 0u, 0u}};
    e.w32(eax + ebp * 4, x0.u[0]);
    eax = eax + ebp * 4;
    e.swf(esp + 0x24u, st32(s0));
    eax = e.sr32(esp + 0x18u);
    s0 = ld(e.rf(eax));
    eax = e.r32(ecx + 0xea6cu);
    s1 = ld(e.srf(esp + 0x24u));
    eax = (u32)(eax + edi);
    s2 = s1;
    s0 = xmul<PC>(s0, s2);
    { double T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x28u, st32(s1));
    s1 = ld(e.rf(edx - 0x10u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x2cu, st32(s1));
    s1 = ld(e.rf(edx - 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(eax));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x28u)));
    e.wf(eax, st32(s1));
    s1 = ld(e.srf(esp + 0x2cu));
    s1 = xadd<PC>(s1, ld(e.rf(eax + 0x4u)));
    e.wf(eax + 0x4u, st32(s1));
    s1 = ld(e.rf(eax + 0x8u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x30u)));
    e.wf(eax + 0x8u, st32(s1));
    eax = e.r32(ecx + 0xea6cu);
    s1 = ld(e.rf(edx - 0x8u));
    edi = eax + edi + 0xcu;
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.rf(edx - 0x4u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x38u, st32(s1));
    s1 = s0;
    s1 = xmul<PC>(s1, ld(e.rf(edx)));
    e.swf(esp + 0x3cu, st32(s1));
    s1 = ld(e.rf(edi));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x34u)));
    e.wf(edi, st32(s1));
    s1 = ld(e.rf(edi + 0x4u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x38u)));
    e.wf(edi + 0x4u, st32(s1));
    s1 = ld(e.rf(edi + 0x8u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x3cu)));
    e.wf(edi + 0x8u, st32(s1));
    eax = e.r32(ecx + 0xea6cu);
    s1 = ld(e.rf(edx + 0x4u));
    eax = (u32)(eax + ebx);
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x40u, st32(s1));
    s1 = ld(e.rf(edx + 0x8u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.rf(edx + 0xcu));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x48u, st32(s1));
    s1 = ld(e.rf(eax));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x40u)));
    e.wf(eax, st32(s1));
    s1 = ld(e.rf(eax + 0x4u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x44u)));
    e.wf(eax + 0x4u, st32(s1));
    s1 = ld(e.rf(eax + 0x8u));
    s1 = xadd<PC>(s1, ld(e.srf(esp + 0x48u)));
    e.wf(eax + 0x8u, st32(s1));
    eax = e.r32(ecx + 0xea6cu);
    s1 = ld(e.rf(edx + 0x10u));
    ebx = eax + ebx + 0xcu;
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x4cu, st32(s1));
    s1 = ld(e.rf(edx + 0x14u));
    s1 = xmul<PC>(s1, s0);
    e.swf(esp + 0x50u, st32(s1));
    s0 = xmul<PC>(s0, ld(e.rf(edx + 0x18u)));
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.rf(ebx));
    eax = 0x30u;
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x4cu)));
    e.sw32(esp + 0x14u, (u32)(e.sr32(esp + 0x14u) + eax));
    e.sw32(esp + 0x18u, (u32)(e.sr32(esp + 0x18u) + eax));
    esi = (u32)(esi + eax);
    e.wf(ebx, st32(s0));
    edx = (u32)(edx + eax);
    s0 = ld(e.rf(ebx + 0x4u));
    ebp = (u32)(ebp + 0x1u);
    s0 = xadd<PC>(s0, ld(e.srf(esp + 0x50u)));
    e.sw32(esp + 0x24u, ebp);
    e.wf(ebx + 0x4u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s0 = xadd<PC>(s0, ld(e.rf(ebx + 0x8u)));
    e.wf(ebx + 0x8u, st32(s0));
    eax = e.r32(ecx + 0xeaa8u);
    eax = (u32)(eax + e.r32(ecx + 0xeaa4u));
    { u32 A = ebp, B = (u32)(eax); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf!=of)) { e.tick(); goto L_c42280; }
    edi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
L_c42520:;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x48u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

// 0xc48be0 DYN_GeneralConvex_ProjectContact_00C48BE0: 174 lenh exe, ret 0x0
template <int PC, class E> CallRet l_c48be0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x28u);
    eax = e.r32(esi + 0x78u);
    s0 = e.r64f(0xd7a2f8u);
    e.w32(eax, 0x1u);
    e.w64f(esi + 0x70u, s0);
    s0 = e.r64f(esi + 0x88u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    s1 = e.r64f(esi + 0x80u);
    edi = e.r32(esi + 0x78u);
    s2 = e.r64f(esi + 0x90u);
    edi = (u32)(edi + 0x4u);
    s3 = s1;
    s1 = ext_mul<PC>(s1, s3);
    s3 = s0;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, s1);
    s0 = ext_add<PC>(s0, s1);
    s0 = ext_crt_sqrt<PC>(s0);
    s1 = 1.0;
    s0 = ext_div<PC>(s1, s0);
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0x80u));
    e.w64f(esi + 0x80u, s1);
    s1 = s0;
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0x88u));
    e.w64f(esi + 0x88u, s1);
    s0 = ext_mul<PC>(s0, e.r64f(esi + 0x90u));
    e.w64f(esi + 0x90u, s0);
    s0 = e.r64f(esi + 0x1c0u);
    s0 = ext_sub<PC>(s0, e.r64f(esi + 0x1d8u));
    s1 = e.r64f(esi + 0x1c8u);
    s1 = ext_sub<PC>(s1, e.r64f(esi + 0x1e0u));
    s2 = e.r64f(esi + 0x1d0u);
    s2 = ext_sub<PC>(s2, e.r64f(esi + 0x1e8u));
    s3 = e.r64f(esi + 0x88u);
    s1 = ext_mul<PC>(s1, s3);
    s3 = e.r64f(esi + 0x80u);
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, e.r64f(esi + 0x90u));
    s0 = ext_add<PC>(s0, s1);
    s1 = e.r64f(esi + 0x80u);
    s1 = ext_mul<PC>(s1, s0);
    s2 = e.r64f(esi + 0x88u);
    s2 = ext_mul<PC>(s2, s0);
    s3 = e.r64f(esi + 0x90u);
    s0 = ext_mul<PC>(s0, s3);
    s3 = e.r64f(esi + 0x1d8u);
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_add<PC>(s2, e.r64f(esi + 0x1e0u));
    s3 = e.r64f(esi + 0x1e8u);
    s0 = ext_add<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.w64f(esi + 0x1c0u, s2);
    e.w64f(esi + 0x1c8u, s1);
    e.w64f(esi + 0x1d0u, s0);
    ecx = e.r32(esi);
    s0 = e.r64f(esi + 0x1c0u);
    eax = e.r32(ecx + 0x4u);
    e.swf(esp + 0x8u, st32(s0));
    eax = (u32)(eax + 0x8u);
    s0 = e.r64f(esi + 0x1c8u);
    e.swf(esp + 0xcu, st32(s0));
    s0 = e.r64f(esi + 0x1d0u);
    e.swf(esp + 0x10u, st32(s0));
    s0 = e.r64f(esi + 0x1d8u);
    e.swf(esp + 0x20u, st32(s0));
    s0 = e.r64f(esi + 0x1e0u);
    e.swf(esp + 0x24u, st32(s0));
    s0 = e.r64f(esi + 0x1e8u);
    e.swf(esp + 0x28u, st32(s0));
    s0 = ld(e.srf(esp + 0x8u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x24u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xcu));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.rf(eax));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x8u));
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s4);
    e.wf(edi, st32(s3));
    s3 = ld(e.rf(eax + 0x10u));
    s3 = ext_mul<PC>(s3, s1);
    s4 = ld(e.rf(eax + 0xcu));
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x14u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    e.wf(edi + 0x4u, st32(s3));
    s3 = ld(e.rf(eax + 0x1cu));
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.rf(eax + 0x18u));
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x20u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(edi + 0x8u, st32(s0));
    edx = e.r32(esi + 0x4u);
    eax = e.r32(edx + 0x4u);
    s0 = ld(e.srf(esp + 0x20u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x2cu)));
    eax = (u32)(eax + 0x8u);
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0x24u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x28u)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.srf(esp + 0x28u));
    s0 = ext_sub<PC>(s0, ld(e.rf(eax + 0x2cu)));
    e.swf(esp + 0x1cu, st32(s0));
    s0 = ld(e.rf(eax + 0x4u));
    s1 = ld(e.srf(esp + 0x18u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.rf(eax));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s0; s0 = T; }
    s2 = ext_add<PC>(s2, s3);
    s3 = ld(e.rf(eax + 0x8u));
    s4 = ld(e.srf(esp + 0x1cu));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s3 = ext_add<PC>(s3, s4);
    e.wf(edi + 0xcu, st32(s3));
    s3 = ld(e.rf(eax + 0x10u));
    s3 = ext_mul<PC>(s3, s1);
    s4 = ld(e.rf(eax + 0xcu));
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(eax + 0x14u));
    s4 = ext_mul<PC>(s4, s2);
    s3 = ext_add<PC>(s3, s4);
    e.wf(edi + 0x10u, st32(s3));
    s3 = ld(e.rf(eax + 0x1cu));
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.rf(eax + 0x18u));
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.rf(eax + 0x20u)));
    s0 = ext_add<PC>(s0, s1);
    e.wf(edi + 0x14u, st32(s0));
    s0 = e.r64f(esi + 0x80u);
    e.wf(edi + 0x18u, st32(s0));
    s0 = e.r64f(esi + 0x88u);
    e.wf(edi + 0x1cu, st32(s0));
    s0 = e.r64f(esi + 0x90u);
    e.wf(edi + 0x20u, st32(s0));
    edi = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x28u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx, ecx};
}

// 0xc49230 DYN_BoxBox_BuildFaceContacts_00C49230: 596 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c49230(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    X x0{};
    Extended s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0, s5 = 0.0, s6 = 0.0, s7 = 0.0;
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    esp = (u32)(esp - 0x11cu);
    eax = e.r32(esi + 0x17cu);
    ecx = eax + eax * 2 + 0x30u;
    edx = esi + ecx * 4;
    ecx = 0x11u;
    ecx = (u32)(ecx - eax);
    ecx = ecx + ecx * 2;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x50u, edx);
    edx = esi + ecx * 4;
    ebx = eax + eax * 2 + 0x6u;
    ecx = 0x3u;
    ecx = (u32)(ecx - eax);
    eax = ecx + ecx * 2;
    ecx = e.sr32(esp + 0x124u);
    { u32 A = ebx; u32 R = A << 4; ebx = R; }
    { u32 A = eax; u32 R = A << 4; eax = R; }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebx = (u32)(ebx + esi);
    eax = (u32)(eax + esi);
    { u32 A = ecx, B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x20u, edx);
    ebp = 0x2u;
    if (zf) goto L_c492ac;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (zf) goto L_c4929f;
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) goto L_c492bd;
    ecx = eax;
    eax = (u32)(eax + 0xcu);
    edi = 0u;
    e.sw32(esp + 0x24u, 0x1u);
    goto L_c492c9;
L_c4929f:;
    ecx = eax;
    eax = (u32)(eax + 0x18u);
    edi = 0u;
    e.sw32(esp + 0x24u, ebp);
    goto L_c492c9;
L_c492ac:;
    ecx = eax + 0xcu;
    eax = (u32)(eax + 0x18u);
    edi = 0x1u;
    e.sw32(esp + 0x24u, ebp);
    goto L_c492c9;
L_c492bd:;
    ecx = e.sr32(esp + 0x10u);
    eax = e.sr32(esp + 0x10u);
    edi = e.sr32(esp + 0x10u);
L_c492c9:;
    edx = e.r32(esi + 0xdcu);
    { u32 A = edx, B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (zf) goto L_c492f0;
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (zf) goto L_c492e8;
    { u32 A = edx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; edx = R; (void)R; }
    if (!zf) goto L_c492fb;
    e.sw32(esp + 0x28u, 0x1u);
    goto L_c492ff;
L_c492e8:;
    edx = 0u;
    e.sw32(esp + 0x28u, ebp);
    goto L_c492ff;
L_c492f0:;
    edx = 0x1u;
    e.sw32(esp + 0x28u, ebp);
    goto L_c492ff;
L_c492fb:;
    edx = e.sr32(esp + 0x10u);
L_c492ff:;
    ebp = e.r32(esi + 0xe0u);
    e.sw32(esp + 0x98u, ebp);
    ebp = e.r32(esi + 0xe4u);
    e.sw32(esp + 0x9cu, ebp);
    ebp = e.r32(esi + 0xe8u);
    e.sw32(esp + 0xa0u, ebp);
    ebp = e.sr32(esp + 0x20u);
    s0 = ld(e.rf(ebp + edi * 4));
    s1 = e.r64f(0xd7a308u);
    s0 = ext_mul<PC>(s0, s1);
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.rf(ecx));
    s2 = ld(e.srf(esp + 0x20u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(ecx + 0x4u));
    s2 = ext_mul<PC>(s2, s1);
    e.swf(esp + 0x14u, st32(s2));
    s1 = ext_mul<PC>(s1, ld(e.rf(ecx + 0x8u)));
    ecx = e.sr32(esp + 0x24u);
    e.swf(esp + 0x18u, st32(s1));
    s1 = ld(e.rf(esi + 0xe0u));
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x30u, st32(s1));
    s1 = ld(e.rf(esi + 0xe4u));
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x34u, st32(s1));
    s1 = ld(e.rf(esi + 0xe8u));
    s1 = ext_add<PC>(s1, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x38u, st32(s1));
    s0 = ext_mul<PC>(s0, ld(e.rf(ebp + ecx * 4)));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    e.swf(esp + 0x2cu, st32(s0));
    s1 = ld(e.rf(eax));
    e.swf(esp + 0x20u, st32(s1));
    s1 = ld(e.srf(esp + 0x20u));
    s2 = s1;
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.rf(eax + 0x4u));
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.srf(esp + 0x20u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, s2);
    e.swf(esp + 0x14u, st32(s4));
    s4 = ld(e.rf(eax + 0x8u));
    e.swf(esp + 0x20u, st32(s4));
    s4 = ld(e.srf(esp + 0x20u));
    s5 = s4;
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    e.swf(esp + 0x18u, st32(s4));
    s4 = ld(e.srf(esp + 0x10u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x30u)));
    e.swf(esp + 0x3cu, st32(s4));
    s4 = ld(e.srf(esp + 0x14u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x40u, st32(s4));
    s4 = ld(e.srf(esp + 0x18u));
    s4 = ext_add<PC>(s4, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x44u, st32(s4));
    { Extended T = s3; s3 = s0; s0 = T; }
    e.swf(esp + 0x20u, st32(s3));
    s3 = ld(e.srf(esp + 0x20u));
    s4 = s3;
    s1 = ext_mul<PC>(s1, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s3));
    s3 = s1;
    s0 = ext_mul<PC>(s0, s3);
    { Extended T = s2; s2 = s0; s0 = T; }
    e.swf(esp + 0x14u, st32(s2));
    s0 = ext_mul<PC>(s0, s1);
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(esi + 0xe0u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x10u)));
    e.swf(esp + 0x48u, st32(s0));
    s0 = ld(e.rf(esi + 0xe4u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x14u)));
    e.swf(esp + 0x4cu, st32(s0));
    s0 = ld(e.rf(esi + 0xe8u));
    s0 = ext_add<PC>(s0, ld(e.srf(esp + 0x18u)));
    e.swf(esp + 0x50u, st32(s0));
    s0 = ld(e.srf(esp + 0x98u));
    s0 = ext_sub<PC>(s0, ld(e.rf(ebx + 0x24u)));
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x9cu));
    s0 = ext_sub<PC>(s0, ld(e.rf(ebx + 0x28u)));
    e.swf(esp + 0x14u, st32(s0));
    s0 = ld(e.srf(esp + 0xa0u));
    s0 = ext_sub<PC>(s0, ld(e.rf(ebx + 0x2cu)));
    e.swf(esp + 0x18u, st32(s0));
    s0 = ld(e.rf(ebx + 0x4u));
    e.swf(esp + 0x20u, st32(s0));
    s0 = ld(e.rf(ebx));
    e.swf(esp + 0x2cu, st32(s0));
    s0 = ld(e.rf(ebx + 0x8u));
    e.swf(esp + 0x24u, st32(s0));
    s0 = ld(e.srf(esp + 0x20u));
    s1 = s0;
    s2 = ld(e.srf(esp + 0x14u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    s3 = ld(e.srf(esp + 0x2cu));
    s4 = s3;
    s5 = ld(e.srf(esp + 0x10u));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s1; s1 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.srf(esp + 0x24u));
    s6 = s5;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s4 = ext_add<PC>(s4, s6);
    { Extended T = s5; s5 = s4; s4 = T; }
    e.swf(esp + 0x98u, st32(s5));
    s5 = ld(e.rf(ebx + 0x10u));
    s5 = ext_mul<PC>(s5, s2);
    s6 = s1;
    s6 = ext_mul<PC>(s6, ld(e.rf(ebx + 0xcu)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebx + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0x9cu, st32(s5));
    s5 = ld(e.rf(ebx + 0x1cu));
    s2 = ext_mul<PC>(s2, s5);
    s5 = ld(e.rf(ebx + 0x18u));
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    s1 = ext_add<PC>(s1, s4);
    s4 = ld(e.rf(ebx + 0x20u));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x18u)));
    s1 = ext_add<PC>(s1, s4);
    { Extended T = s3; s3 = s1; s1 = T; }
    e.swf(esp + 0xa0u, st32(s3));
    s3 = ld(e.srf(esp + 0x30u));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x24u)));
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x34u));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x28u)));
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x38u));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x2cu)));
    e.swf(esp + 0x18u, st32(s3));
    s3 = s0;
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s1;
    s6 = ld(e.srf(esp + 0x10u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = s2;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xa4u, st32(s5));
    s5 = ld(e.rf(ebx + 0x10u));
    s5 = ext_mul<PC>(s5, s4);
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.rf(ebx + 0xcu)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebx + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xa8u, st32(s5));
    s4 = ext_mul<PC>(s4, ld(e.rf(ebx + 0x1cu)));
    s5 = ld(e.rf(ebx + 0x18u));
    s3 = ext_mul<PC>(s3, s5);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(ebx + 0x20u));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x18u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0xacu, st32(s3));
    s3 = ld(e.srf(esp + 0x3cu));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x24u)));
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x40u));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x28u)));
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x44u));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x2cu)));
    e.swf(esp + 0x18u, st32(s3));
    s3 = s0;
    s4 = ld(e.srf(esp + 0x14u));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    s5 = s1;
    s6 = ld(e.srf(esp + 0x10u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s3; s3 = T; }
    s5 = ext_add<PC>(s5, s6);
    s6 = s2;
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xb0u, st32(s5));
    s5 = ld(e.rf(ebx + 0x10u));
    s5 = ext_mul<PC>(s5, s4);
    s6 = s3;
    s6 = ext_mul<PC>(s6, ld(e.rf(ebx + 0xcu)));
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(ebx + 0x14u));
    s6 = ext_mul<PC>(s6, ld(e.srf(esp + 0x18u)));
    s5 = ext_add<PC>(s5, s6);
    e.swf(esp + 0xb4u, st32(s5));
    s4 = ext_mul<PC>(s4, ld(e.rf(ebx + 0x1cu)));
    s5 = ld(e.rf(ebx + 0x18u));
    s3 = ext_mul<PC>(s3, s5);
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(ebx + 0x20u));
    s4 = ext_mul<PC>(s4, ld(e.srf(esp + 0x18u)));
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0xb8u, st32(s3));
    s3 = ld(e.srf(esp + 0x48u));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x24u)));
    e.swf(esp + 0x10u, st32(s3));
    s3 = ld(e.srf(esp + 0x4cu));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x28u)));
    e.swf(esp + 0x14u, st32(s3));
    s3 = ld(e.srf(esp + 0x50u));
    s3 = ext_sub<PC>(s3, ld(e.rf(ebx + 0x2cu)));
    e.swf(esp + 0x18u, st32(s3));
    s3 = ld(e.srf(esp + 0x14u));
    s4 = s3;
    s0 = ext_mul<PC>(s0, s4);
    s4 = ld(e.srf(esp + 0x10u));
    s5 = s4;
    s1 = ext_mul<PC>(s1, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s1 = ext_add<PC>(s1, s4);
    s4 = ld(e.srf(esp + 0x18u));
    s5 = s4;
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s1; s1 = T; }
    eax = e.sr32(esp + 0x58u);
    s2 = ext_add<PC>(s2, s4);
    x0 = X{{e.r32(eax + edx * 4), 0u, 0u, 0u}};
    { Extended T = s3; s3 = s2; s2 = T; }
    edi = e.sr32(esp + 0x28u);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp + 0xc0u, st32(s3));
    e.sw32(esp + 0x14u, x0.u[0]);
    s3 = ld(e.rf(ebx + 0x10u));
    x0 = X{{e.r32(eax + edi * 4), 0u, 0u, 0u}};
    s3 = ext_mul<PC>(s3, s2);
    edx = esp + 0x14u;
    s4 = s0;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    s4 = ext_mul<PC>(s4, ld(e.rf(ebx + 0xcu)));
    eax = esp + 0xd0u;
    ecx = esi + 0x164u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    s3 = ext_add<PC>(s3, s4);
    edx = esp + 0xa4u;
    s4 = ld(e.rf(ebx + 0x14u));
    e.sw32(esp + 0x20u, x0.u[0]);
    s4 = ext_mul<PC>(s4, s1);
    s3 = ext_add<PC>(s3, s4);
    e.swf(esp + 0xccu, st32(s3));
    s2 = ext_mul<PC>(s2, ld(e.rf(ebx + 0x1cu)));
    s3 = ld(e.rf(ebx + 0x18u));
    s0 = ext_mul<PC>(s0, s3);
    s0 = ext_add<PC>(s0, s2);
    s1 = ext_mul<PC>(s1, ld(e.rf(ebx + 0x20u)));
    s0 = ext_add<PC>(s0, s1);
    e.swf(esp + 0xd0u, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xc496b1u); CallRet r = e.callx(0xc34ba0u, ecx, A, 3, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc496b1u, 3); eax = r.eax; edx = r.edx; esp += 12; }   // DYN_BoxBox_ClipQuadToRectangle_00C34BA0
    edx = e.r32(esi + 0xd8u);
    eax = 0u;
    e.w32(edx, eax);
    edi = e.r32(esi + 0xd8u);
    edi = (u32)(edi + 0x4u);
    { u32 A = e.r32(ecx), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x2cu, edi);
    e.sw32(esp + 0x20u, eax);
    if ((zf||sf!=of)) goto L_c49a16;
    e.sw32(esp + 0x28u, eax);
    eax = esp + 0xd0u;
    edi = (u32)(edi + 0x14u);
    e.sw32(esp + 0x24u, eax);
    ebp = esi + 0x10cu;
L_c496ec:;
    ecx = e.sr32(esp + 0x58u);
    eax = e.r32(esi + 0xdcu);
    s0 = ld(e.rf(ecx + eax * 4));
    edx = e.sr32(esp + 0x28u);
    e.sw64f(esp + 0x10u, s0);
    eax = (u32)(eax + edx);
    s0 = ld(e.srf(esp + eax * 4 + 0xc8u));
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.swf(esp, st32(s0));
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc49713u); CallRet r = e.call(0x401170u, ecx, A, 1, RET_ST0, edx); e.popchk(0xc49713u, 1); edx = r.edx; s0 = r.st0; esp += 4; }   // BSP_Math_AbsFloat
    s0 = ext_sub<PC>(e.sr64f(esp + 0x10u), s0);
    eax = e.sr32(esp + 0x24u);
    e.swf(esp + 0x54u, st32(s0));
    s0 = ld(e.srf(esp + 0x54u));
    s1 = ld(e.rf(0xd7a300u));
    { Extended A = s1, B = s0; bool U = A != A || B != B; zf = U || A == B; cf = U || A < B; (void)U; }
    if (!(cf||zf)) goto L_c499ee;
    s1 = ld(e.rf(eax - 0x4u));
    e.swf(esp + 0x24u, st32(s1));
    s1 = ld(e.rf(eax - 0x8u));
    e.swf(esp + 0x54u, st32(s1));
    s1 = ld(e.rf(eax));
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.srf(esp + 0x54u));
    s2 = s1;
    s2 = ext_mul<PC>(s2, ld(e.rf(ebx)));
    s3 = ld(e.srf(esp + 0x24u));
    s4 = s3;
    s4 = ext_mul<PC>(s4, ld(e.rf(ebx + 0xcu)));
    s2 = ext_add<PC>(s2, s4);
    s4 = ld(e.srf(esp + 0x10u));
    s5 = s4;
    s5 = ext_mul<PC>(s5, ld(e.rf(ebx + 0x18u)));
    s2 = ext_add<PC>(s2, s5);
    s5 = ld(e.rf(ebx + 0x24u));
    s2 = ext_add<PC>(s2, s5);
    { Extended T = s4; s4 = s2; s2 = T; }
    e.wf(ebp - 0x8u, st32(s4));
    s4 = ld(e.rf(ebx + 0x10u));
    s4 = ext_mul<PC>(s4, s3);
    s5 = s1;
    s5 = ext_mul<PC>(s5, ld(e.rf(ebx + 0x4u)));
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.rf(ebx + 0x1cu));
    s5 = ext_mul<PC>(s5, s2);
    s4 = ext_add<PC>(s4, s5);
    s4 = ext_add<PC>(s4, ld(e.rf(ebx + 0x28u)));
    e.wf(ebp - 0x4u, st32(s4));
    s3 = ext_mul<PC>(s3, ld(e.rf(ebx + 0x14u)));
    s4 = ld(e.rf(ebx + 0x8u));
    s1 = ext_mul<PC>(s1, s4);
    s1 = ext_add<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, ld(e.rf(ebx + 0x20u)));
    s1 = ext_add<PC>(s1, s2);
    s1 = ext_add<PC>(s1, ld(e.rf(ebx + 0x2cu)));
    e.wf(ebp, st32(s1));
    ecx = e.r32(esi + 0x16cu);
    e.w32(edi + 0x4u, ecx);
    edx = e.r32(esi + 0x170u);
    e.w32(edi + 0x8u, edx);
    ecx = e.r32(esi + 0x174u);
    e.w32(edi + 0xcu, ecx);
    s1 = ld(e.rf(esi + 0x178u));
    s2 = e.r64f(0xd7a280u);
    s1 = ext_mul<PC>(s1, s2);
    s3 = s0;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x10u, st32(s2));
    s2 = ld(e.rf(esi + 0x16cu));
    s3 = ld(e.srf(esp + 0x10u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    { Extended T = s3; s3 = s2; s2 = T; }
    e.swf(esp + 0x48u, st32(s3));
    s3 = ld(e.rf(esi + 0x170u));
    s3 = ext_mul<PC>(s3, s2);
    e.swf(esp + 0x4cu, st32(s3));
    s2 = ext_mul<PC>(s2, ld(e.rf(esi + 0x174u)));
    e.swf(esp + 0x50u, st32(s2));
    s2 = ld(e.rf(ebp - 0x8u));
    s2 = ext_sub<PC>(s2, ld(e.srf(esp + 0x48u)));
    e.swf(esp + 0x30u, st32(s2));
    s2 = ld(e.rf(ebp - 0x4u));
    s2 = ext_sub<PC>(s2, ld(e.srf(esp + 0x4cu)));
    e.swf(esp + 0x34u, st32(s2));
    s2 = ld(e.rf(ebp));
    s2 = ext_sub<PC>(s2, ld(e.srf(esp + 0x50u)));
    e.swf(esp + 0x38u, st32(s2));
    s0 = ext_mul<PC>(s0, s1);
    e.swf(esp + 0x10u, st32(s0));
    s0 = ld(e.srf(esp + 0x10u));
    e.swf(esp + 0x10u, st32(s0));
    s1 = ld(e.srf(esp + 0x10u));
    s2 = s1;
    s2 = ext_mul<PC>(s2, ld(e.rf(esi + 0x16cu)));
    e.swf(esp + 0x3cu, st32(s2));
    s2 = ld(e.rf(esi + 0x170u));
    s2 = ext_mul<PC>(s2, s1);
    ecx = e.sr32(esp + 0x2cu);
    e.swf(esp + 0x40u, st32(s2));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x174u)));
    e.swf(esp + 0x44u, st32(s1));
    s1 = ld(e.srf(esp + 0x3cu));
    s2 = ld(e.srf(esp + 0x30u));
    s3 = s2;
    s1 = ext_add<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x8cu, st32(s2));
    s2 = ld(e.srf(esp + 0x40u));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x34u)));
    e.swf(esp + 0x90u, st32(s2));
    s2 = ld(e.srf(esp + 0x44u));
    s2 = ext_add<PC>(s2, ld(e.srf(esp + 0x38u)));
    e.swf(esp + 0x94u, st32(s2));
    s2 = ld(e.srf(esp + 0x8cu));
    s2 = ext_sub<PC>(s2, ld(e.rf(esi + 0x24u)));
    e.swf(esp + 0x5cu, st32(s2));
    s2 = ld(e.srf(esp + 0x90u));
    s2 = ext_sub<PC>(s2, ld(e.rf(esi + 0x28u)));
    e.swf(esp + 0x60u, st32(s2));
    s2 = ld(e.srf(esp + 0x94u));
    s2 = ext_sub<PC>(s2, ld(e.rf(esi + 0x2cu)));
    e.swf(esp + 0x64u, st32(s2));
    s2 = ld(e.rf(esi + 0x4u));
    s3 = ld(e.srf(esp + 0x60u));
    s4 = s3;
    s2 = ext_mul<PC>(s2, s4);
    s4 = ld(e.rf(esi));
    s5 = ld(e.srf(esp + 0x5cu));
    s6 = s5;
    s4 = ext_mul<PC>(s4, s6);
    { Extended T = s5; s5 = s2; s2 = T; }
    s4 = ext_add<PC>(s4, s5);
    s5 = ld(e.rf(esi + 0x8u));
    s6 = ld(e.srf(esp + 0x64u));
    s7 = s6;
    s5 = ext_mul<PC>(s5, s7);
    { Extended T = s6; s6 = s4; s4 = T; }
    s5 = ext_add<PC>(s5, s6);
    e.wf(ecx, st32(s5));
    s5 = ld(e.rf(esi + 0x10u));
    s5 = ext_mul<PC>(s5, s3);
    s6 = ld(e.rf(esi + 0xcu));
    s6 = ext_mul<PC>(s6, s2);
    s5 = ext_add<PC>(s5, s6);
    s6 = ld(e.rf(esi + 0x14u));
    s6 = ext_mul<PC>(s6, s4);
    s5 = ext_add<PC>(s5, s6);
    e.wf(edi - 0x10u, st32(s5));
    s5 = ld(e.rf(esi + 0x1cu));
    s3 = ext_mul<PC>(s3, s5);
    s5 = ld(e.rf(esi + 0x18u));
    s2 = ext_mul<PC>(s2, s5);
    { Extended T = s4; s4 = s3; s3 = T; }
    s2 = ext_add<PC>(s2, s4);
    s3 = ext_mul<PC>(s3, ld(e.rf(esi + 0x20u)));
    s2 = ext_add<PC>(s2, s3);
    e.wf(edi - 0xcu, st32(s2));
    { Extended T = s1; s1 = s0; s0 = T; }
    e.swf(esp + 0x10u, st32(s1));
    s1 = ld(e.rf(esi + 0x16cu));
    s2 = ld(e.srf(esp + 0x10u));
    s3 = s2;
    s1 = ext_mul<PC>(s1, s3);
    { Extended T = s2; s2 = s1; s1 = T; }
    e.swf(esp + 0x80u, st32(s2));
    s2 = ld(e.rf(esi + 0x170u));
    s2 = ext_mul<PC>(s2, s1);
    e.swf(esp + 0x84u, st32(s2));
    s1 = ext_mul<PC>(s1, ld(e.rf(esi + 0x174u)));
    e.swf(esp + 0x88u, st32(s1));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x80u)));
    e.swf(esp + 0x68u, st32(s0));
    s0 = ld(e.srf(esp + 0x34u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x84u)));
    e.swf(esp + 0x6cu, st32(s0));
    s0 = ld(e.srf(esp + 0x38u));
    s0 = ext_sub<PC>(s0, ld(e.srf(esp + 0x88u)));
    e.swf(esp + 0x70u, st32(s0));
    ecx = (u32)(ecx + 0x24u);
    s0 = ld(e.srf(esp + 0x68u));
    e.sw32(esp + 0x2cu, ecx);
    s0 = ext_sub<PC>(s0, ld(e.rf(esi + 0x54u)));
    edi = (u32)(edi + 0x24u);
    e.swf(esp + 0x74u, st32(s0));
    s0 = ld(e.srf(esp + 0x6cu));
    s0 = ext_sub<PC>(s0, ld(e.rf(esi + 0x58u)));
    e.swf(esp + 0x78u, st32(s0));
    s0 = ld(e.srf(esp + 0x70u));
    s0 = ext_sub<PC>(s0, ld(e.rf(esi + 0x5cu)));
    e.swf(esp + 0x7cu, st32(s0));
    s0 = ld(e.rf(esi + 0x34u));
    s1 = ld(e.srf(esp + 0x78u));
    s2 = s1;
    s0 = ext_mul<PC>(s0, s2);
    s2 = ld(e.srf(esp + 0x74u));
    s3 = s2;
    s3 = ext_mul<PC>(s3, ld(e.rf(esi + 0x30u)));
    s0 = ext_add<PC>(s0, s3);
    s3 = ld(e.rf(esi + 0x38u));
    s4 = ld(e.srf(esp + 0x7cu));
    s5 = s4;
    s3 = ext_mul<PC>(s3, s5);
    { Extended T = s4; s4 = s0; s0 = T; }
    s3 = ext_add<PC>(s3, s4);
    e.wf(edi - 0x2cu, st32(s3));
    s3 = ld(e.rf(esi + 0x40u));
    s3 = ext_mul<PC>(s3, s1);
    s4 = s2;
    s4 = ext_mul<PC>(s4, ld(e.rf(esi + 0x3cu)));
    s3 = ext_add<PC>(s3, s4);
    s4 = ld(e.rf(esi + 0x44u));
    s4 = ext_mul<PC>(s4, s0);
    s3 = ext_add<PC>(s3, s4);
    e.wf(edi - 0x28u, st32(s3));
    s3 = ld(e.rf(esi + 0x4cu));
    s1 = ext_mul<PC>(s1, s3);
    s2 = ext_mul<PC>(s2, ld(e.rf(esi + 0x48u)));
    s1 = ext_add<PC>(s1, s2);
    s2 = ld(e.rf(esi + 0x50u));
    s0 = ext_mul<PC>(s0, s2);
    s0 = ext_add<PC>(s0, s1);
    e.wf(edi - 0x24u, st32(s0));
    ecx = e.r32(esi + 0xd8u);
    e.w32(ecx, (u32)(e.r32(ecx) + 0x1u));
    goto L_c499f0;
L_c499ee:;
L_c499f0:;
    ecx = e.sr32(esp + 0x20u);
    e.sw32(esp + 0x28u, (u32)(e.sr32(esp + 0x28u) + 0x3u));
    ecx = (u32)(ecx + 0x1u);
    eax = (u32)(eax + 0xcu);
    ebp = (u32)(ebp + 0xcu);
    { u32 A = ecx, B = (u32)(e.r32(esi + 0x164u)); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.sw32(esp + 0x20u, ecx);
    e.sw32(esp + 0x24u, eax);
    if ((sf!=of)) { e.tick(); goto L_c496ec; }
L_c49a16:;
    edi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = (u32)(esp + 0x11cu);
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xc4d5a0 BSP_DynRing_ConstructOwner_00C4D5A0: 330 lenh exe, ret 0x8
template <int PC, class E> CallRet l_c4d5a0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false, sf = false, of = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcc82dbu; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    esp = (u32)(esp - 0x18u);
    eax = e.sr32(esp + 0x2cu);
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = e.sr32(esp + 0x30u);
    e.w32(ebp + 0x8u, eax);
    eax = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.w32(ebp + 0xcu, eax);
    e.w32(ebp + 0x10u, eax);
    e.w32(ebp + 0x14u, eax);
    e.sw32(esp + 0x30u, eax);
    e.w32(ebp + 0x18u, eax);
    e.w32(ebp + 0x1cu, eax);
    e.w32(ebp + 0x20u, eax);
    edi = ebp + 0x24u;
    e.w32(edi, eax);
    e.w32(edi + 0x4u, eax);
    e.w32(edi + 0x8u, eax);
    ebx = ebp + 0x38u;
    e.w32(ebx, eax);
    e.w32(ebx + 0x4u, eax);
    e.w32(ebx + 0x8u, eax);
    e.w32(ebp + 0x44u, eax);
    e.w32(ebp + 0x48u, eax);
    e.w32(ebp + 0x4cu, eax);
    esi = ebp;
    e.sw8(esp + 0x30u, 0x4u);
    { e.retslot(esp - 4, 0xc4d60au); CallRet r = e.callx(0xc33510u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4d60au, 0); eax = r.eax; edx = r.edx; }   // BSP_DynRing_InitializeIndices_00C33510
    { u32 A = e.r32(ebp), B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    e.w32(ebp + 0x4u, 0x0u);
    if ((sf!=of)) goto L_c4d95b;
    e.sw32(esp + 0x3cu, ebx);
L_c4d620:;
    esi = ebp;
    { e.retslot(esp - 4, 0xc4d627u); CallRet r = e.callx(0xc4d370u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4d627u, 0); eax = r.eax; edx = r.edx; }   // BSP_DynRing_PrepareChain_00C4D370
    ebx = e.r32(ebp);
    ebx = (u32)(ebx - 0x3u);
L_c4d62d:;
    { u32 A = ebx, B = (u32)(ebx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x10u, ebx);
    if (zf) goto L_c4d841;
    ecx = ebp;
    { e.retslot(esp - 4, 0xc4d640u); CallRet r = e.call(0xc41230u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xc4d640u, 0); eax = r.eax; edx = r.edx; }   // BSP_DynRing_TestPrevious_00C41230
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d735;
    ecx = e.r32(ebp + 0x34u);
    edx = e.r32(ebp + 0x18u);
    eax = e.r32(edx + ecx * 4);
    e.w32(ebp + 0x34u, eax);
    ecx = e.r32(edi);
    edx = e.r32(edi + 0x4u);
    eax = e.r32(edi + 0x8u);
    esi = ecx;
    esi = (u32)(esi - ecx);
    { u32 A = esi; u32 R = (u32)((i32)A >> 2); esi = R; }
    { u32 A = edx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4d6f9;
    eax = eax + eax + 0x1u;
    ecx = eax * 4;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(edi + 0x8u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d67fu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d67fu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    eax = 0u;
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; cf = false; (void)R; }
    if ((cf||zf)) goto L_c4d6a5;
    ecx = ebx;
L_c4d690:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d69b;
    edx = e.r32(edi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c4d69b:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4d690; }
L_c4d6a5:;
    eax = ebx + esi * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d6b1;
    ecx = e.r32(ebp + 0x34u);
    e.w32(eax, ecx);
L_c4d6b1:;
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (!cf) goto L_c4d6d8;
    ecx = 0xfffffffcu;
    eax = (u32)(eax + 0x4u);
    ecx = (u32)(ecx - ebx);
L_c4d6c0:;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d6cd;
    edx = e.r32(edi);
    edx = (u32)(edx + ecx);
    edx = e.r32(edx + eax);
    e.w32(eax, edx);
L_c4d6cd:;
    esi = (u32)(esi + 0x1u);
    eax = (u32)(eax + 0x4u);
    { u32 A = esi, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4d6c0; }
L_c4d6d8:;
    eax = e.r32(edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d6e7;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d6e4u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d6e4u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c4d6e7:;
    e.w32(edi + 0x4u, (u32)(e.r32(edi + 0x4u) + 0x1u));
    e.w32(edi, ebx);
    ebx = e.sr32(esp + 0x10u);
    ebx = (u32)(ebx - 0x1u);
    e.tick(); goto L_c4d62d;
L_c4d6f9:;
    eax = ecx + edx * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d705;
    ecx = e.r32(eax - 0x4u);
    e.w32(eax, ecx);
L_c4d705:;
    eax = e.r32(edi + 0x4u);
    eax = (u32)(eax - 0x1u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4d721;
L_c4d710:;
    edx = e.r32(edi);
    ecx = edx + eax * 4;
    edx = e.r32(ecx - 0x4u);
    eax = (u32)(eax - 0x1u);
    { u32 A = eax, B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    e.w32(ecx, edx);
    if (!(cf||zf)) { e.tick(); goto L_c4d710; }
L_c4d721:;
    ecx = e.r32(ebp + 0x34u);
    eax = e.r32(edi);
    e.w32(eax + esi * 4, ecx);
    e.w32(edi + 0x4u, (u32)(e.r32(edi + 0x4u) + 0x1u));
    ebx = (u32)(ebx - 0x1u);
    e.tick(); goto L_c4d62d;
L_c4d735:;
    ecx = ebp;
    { e.retslot(esp - 4, 0xc4d73cu); CallRet r = e.call(0xc41190u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xc4d73cu, 0); eax = r.eax; edx = r.edx; }   // BSP_DynRing_TestNext_00C41190
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d7ba;
    edx = e.r32(ebp + 0x30u);
    eax = e.r32(ebp + 0xcu);
    ecx = e.r32(eax + edx * 4);
    e.w32(ebp + 0x30u, ecx);
    eax = e.r32(edi + 0x8u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4d79d;
    eax = eax + eax + 0x2u;
    edx = eax * 4;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(edi + 0x8u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d768u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d768u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4d78c;
    ecx = esi;
L_c4d776:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d781;
    edx = e.r32(edi);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c4d781:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(edi + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4d776; }
L_c4d78c:;
    eax = e.r32(edi);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d79b;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d798u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d798u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c4d79b:;
    e.w32(edi, esi);
L_c4d79d:;
    eax = e.r32(edi + 0x4u);
    ecx = e.r32(edi);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d7ae;
    edx = e.r32(ebp + 0x30u);
    e.w32(eax, edx);
L_c4d7ae:;
    e.w32(edi + 0x4u, (u32)(e.r32(edi + 0x4u) + 0x1u));
    ebx = (u32)(ebx - 0x1u);
    e.tick(); goto L_c4d62d;
L_c4d7ba:;
    eax = e.r32(ebp + 0x30u);
    ecx = e.r32(ebp + 0x34u);
    e.sw32(esp + 0x10u, eax);
    eax = e.r32(ebp + 0x4cu);
    { u32 A = e.r32(ebp + 0x48u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x20u, ecx);
    if (!zf) goto L_c4d823;
    eax = eax + eax + 0x2u;
    edx = eax * 8;
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(ebp + 0x4cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d7e4u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d7e4u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    esi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(ebp + 0x48u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c4d810;
    ecx = esi;
L_c4d7f2:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d805;
    edx = e.r32(ebp + 0x44u);
    ebx = e.r32(edx + eax * 8);
    e.w32(ecx, ebx);
    edx = e.r32(edx + eax * 8 + 0x4u);
    e.w32(ecx + 0x4u, edx);
L_c4d805:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x8u);
    { u32 A = eax, B = (u32)(e.r32(ebp + 0x48u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c4d7f2; }
L_c4d810:;
    eax = e.r32(ebp + 0x44u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d820;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d81du); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d81du, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c4d820:;
    e.w32(ebp + 0x44u, esi);
L_c4d823:;
    eax = e.r32(ebp + 0x48u);
    ecx = e.r32(ebp + 0x44u);
    eax = ecx + eax * 8;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d83d;
    edx = e.sr32(esp + 0x20u);
    ecx = e.sr32(esp + 0x10u);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, ecx);
L_c4d83d:;
    e.w32(ebp + 0x48u, (u32)(e.r32(ebp + 0x48u) + 0x1u));
L_c4d841:;
    eax = e.r32(ebp + 0xcu);
    edx = e.r32(ebp + 0x34u);
    ecx = e.r32(ebp + 0x30u);
    e.w32(eax + edx * 4, ecx);
    eax = e.r32(ebp + 0x18u);
    ecx = e.r32(ebp + 0x34u);
    edx = e.r32(ebp + 0x30u);
    e.w32(eax + edx * 4, ecx);
    ecx = e.sr32(esp + 0x3cu);
    eax = e.r32(ecx + 0x8u);
    { u32 A = e.r32(ecx + 0x4u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c4d907;
    eax = eax + eax + 0x2u;
    edx = eax + eax * 2;
    edx = (u32)(edx + edx);
    edx = (u32)(edx + edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    e.w32(ecx + 0x8u, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d87du); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d87du, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edx = e.sr32(esp + 0x40u);
    esi = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(edx + 0x4u), B = (u32)(esi); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    ebx = eax;
    e.sw32(esp + 0x14u, ebx);
    e.sw32(esp + 0x10u, esi);
    if ((cf||zf)) goto L_c4d8ee;
L_c4d895:;
    eax = esi + esi * 2;
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    ecx = eax + ebx;
    e.sw32(esp + 0x18u, eax);
    e.sw32(esp + 0x1cu, ecx);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x30u, 0x5u);
    if (zf) goto L_c4d8cb;
    ebx = e.r32(edx);
    ebx = (u32)(ebx + eax);
    esi = ecx;
    { e.retslot(esp - 4, 0xc4d8bbu); CallRet r = e.callx(0x40d7b0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4d8bbu, 0); eax = r.eax; edx = r.edx; }   // DYN_Vector4_CopyConstruct_0040D7B0
    ebx = e.sr32(esp + 0x14u);
    eax = e.sr32(esp + 0x18u);
    esi = e.sr32(esp + 0x10u);
    edx = e.sr32(esp + 0x3cu);
L_c4d8cb:;
    ecx = e.r32(edx);
    ecx = (u32)(ecx + eax);
    ecx = e.r32(ecx);
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d8e2;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d8dbu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d8dbu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x40u);
    esp = (u32)(esp + 0x4u);
L_c4d8e2:;
    esi = (u32)(esi + 0x1u);
    { u32 A = esi, B = (u32)(e.r32(edx + 0x4u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    e.sw32(esp + 0x10u, esi);
    if (cf) { e.tick(); goto L_c4d895; }
L_c4d8ee:;
    eax = e.r32(edx);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d901;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc4d8fau); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc4d8fau, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    edx = e.sr32(esp + 0x40u);
    esp = (u32)(esp + 0x4u);
L_c4d901:;
    ecx = e.sr32(esp + 0x3cu);
    e.w32(edx, ebx);
L_c4d907:;
    eax = e.r32(ecx + 0x4u);
    edx = e.r32(ecx);
    eax = eax + eax * 2;
    esi = edx + eax * 4;
    e.sw32(esp + 0x1cu, esi);
    { u32 A = esi, B = (u32)(esi); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    e.sw8(esp + 0x30u, 0x6u);
    if (zf) goto L_c4d92a;
    ebx = edi;
    { e.retslot(esp - 4, 0xc4d926u); CallRet r = e.callx(0x40d7b0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc4d926u, 0); eax = r.eax; edx = r.edx; }   // DYN_Vector4_CopyConstruct_0040D7B0
    ecx = e.sr32(esp + 0x3cu);
L_c4d92a:;
    e.sw8(esp + 0x30u, 0x4u);
    e.w32(ecx + 0x4u, (u32)(e.r32(ecx + 0x4u) + 0x1u));
    eax = 0x2u;
    eax = (u32)(eax - e.r32(ebp + 0x28u));
    e.w32(ebp, (u32)(e.r32(ebp) + eax));
    { u32 A = e.r32(edi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c4d94b;
    e.w32(edi + 0x4u, 0x0u);
L_c4d94b:;
    ecx = e.r32(ebp + 0x30u);
    e.w32(ebp + 0x4u, ecx);
    { u32 A = e.r32(ebp), B = (u32)(0x3u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; of = ((((A ^ B) & (A ^ R)) >> 31) & 1) != 0; (void)R; }
    if ((sf==of)) { e.tick(); goto L_c4d620; }
L_c4d95b:;
    ecx = e.sr32(esp + 0x28u);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    eax = ebp;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x24u);
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xc5d580 Dyn_World_CreateBody: 240 lenh exe, ret 0x4
template <int PC, class E> CallRet l_c5d580(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool cf = false, zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    ebp = esp;
    esp = (u32)(esp & 0xfffffff8u);
    eax = e.sr32(ebp + 0x8u);
    esp = (u32)(esp - 0xcu);
    { u8 A = e.r8(eax + 0x5cu), B = (u8)(0x1u); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    if (zf) goto L_c5d689;
    { u32 A = e.r32(esi + 0x58u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c5d63c;
    { u32 V = 0x21340u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d5afu); CallRet r = e.call(0xbf9f1au, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d5afu, 0); eax = r.eax; edx = r.edx; }   // _malloc
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    eax = ebx + 0x84u;
    ecx = 0x3e7u;
L_c5d5c0:;
    edx = eax + 0x4u;
    e.w32(eax, edx);
    eax = (u32)(eax + 0x88u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c5d5c0; }
    e.w32(ebx + 0x2133cu, ecx);
    eax = e.r32(esi + 0x54u);
    { u32 A = e.r32(esi + 0x50u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x58u, ebx);
    if (!zf) goto L_c5d629;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x54u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d5f1u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d5f1u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x50u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c5d616;
    ecx = edi;
L_c5d5ff:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d60b;
    edx = e.r32(esi + 0x4cu);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c5d60b:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x50u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c5d5ff; }
L_c5d616:;
    eax = e.r32(esi + 0x4cu);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d626;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d623u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d623u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c5d626:;
    e.w32(esi + 0x4cu, edi);
L_c5d629:;
    eax = e.r32(esi + 0x50u);
    ecx = e.r32(esi + 0x4cu);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d638;
    e.w32(eax, ebx);
L_c5d638:;
    e.w32(esi + 0x50u, (u32)(e.r32(esi + 0x50u) + 0x1u));
L_c5d63c:;
    eax = e.r32(esi + 0x58u);
    edx = e.r32(eax + 0x84u);
    e.w32(esi + 0x16cu, (u32)(e.r32(esi + 0x16cu) + 0x1u));
    e.w32(esi + 0x58u, edx);
    ecx = esi + 0xe4u;
    e.w32(eax + 0x84u, ecx);
    edx = e.r32(esi + 0x164u);
    e.w32(eax + 0x80u, edx);
    ecx = e.r32(esi + 0x164u);
    e.w32(ecx + 0x84u, eax);
    e.w32(esi + 0x164u, eax);
    edx = e.r32(esi + 0x368u);
    edi = eax;
    e.w32(eax + 0x4u, edx);
    goto L_c5d8b2;
L_c5d689:;
    { u32 A = e.r32(esi + 0x17cu), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c5d750;
    { u32 V = 0x21340u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d6a0u); CallRet r = e.call(0xbf9f1au, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d6a0u, 0); eax = r.eax; edx = r.edx; }   // _malloc
    ebx = eax;
    esp = (u32)(esp + 0x4u);
    eax = ebx + 0x84u;
    ecx = 0x3e7u;
L_c5d6b0:;
    edx = eax + 0x4u;
    e.w32(eax, edx);
    eax = (u32)(eax + 0x88u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c5d6b0; }
    e.w32(ebx + 0x2133cu, ecx);
    eax = e.r32(esi + 0x178u);
    { u32 A = e.r32(esi + 0x174u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x17cu, ebx);
    if (!zf) goto L_c5d734;
    eax = eax + eax + 0x2u;
    e.w32(esi + 0x178u, eax);
    eax = (u32)(eax + eax);
    eax = (u32)(eax + eax);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d6edu); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d6edu, 0); eax = r.eax; edx = r.edx; }   // operator_new
    edi = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x174u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c5d71b;
    ecx = edi;
L_c5d6fe:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d70d;
    edx = e.r32(esi + 0x170u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c5d70d:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x174u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c5d6fe; }
L_c5d71b:;
    eax = e.r32(esi + 0x170u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d72e;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d72bu); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d72bu, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c5d72e:;
    e.w32(esi + 0x170u, edi);
L_c5d734:;
    eax = e.r32(esi + 0x174u);
    ecx = e.r32(esi + 0x170u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d749;
    e.w32(eax, ebx);
L_c5d749:;
    e.w32(esi + 0x174u, (u32)(e.r32(esi + 0x174u) + 0x1u));
L_c5d750:;
    edi = e.r32(esi + 0x17cu);
    edx = e.r32(edi + 0x84u);
    e.w32(esi + 0x17cu, edx);
    ecx = 0x1u;
    e.w32(esi + 0x290u, (u32)(e.r32(esi + 0x290u) + ecx));
    eax = esi + 0x208u;
    e.w32(edi + 0x84u, eax);
    edx = e.r32(esi + 0x288u);
    e.w32(edi + 0x80u, edx);
    eax = e.r32(esi + 0x288u);
    e.w32(eax + 0x84u, edi);
    e.w32(esi + 0x288u, edi);
    { u32 A = e.r32(esi + 0x2a0u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_c5d86d;
    { u32 V = 0x30d40u; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d7aeu); CallRet r = e.call(0xbf9f1au, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d7aeu, 0); eax = r.eax; edx = r.edx; }   // _malloc
    edx = eax;
    esp = (u32)(esp + 0x4u);
    e.sw32(esp + 0x10u, edx);
    eax = edx + 0xc4u;
    ecx = 0x3e7u;
L_c5d7c2:;
    ebx = eax + 0x4u;
    e.w32(eax, ebx);
    eax = (u32)(eax + 0xc8u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); zf = R == 0; ecx = R; (void)R; }
    if (!zf) { e.tick(); goto L_c5d7c2; }
    e.w32(edx + 0x30d3cu, ecx);
    eax = e.r32(esi + 0x29cu);
    { u32 A = e.r32(esi + 0x298u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.w32(esi + 0x2a0u, edx);
    if (!zf) goto L_c5d84d;
    eax = eax + eax + 0x2u;
    ecx = eax * 4;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    e.w32(esi + 0x29cu, eax);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d802u); CallRet r = e.call(0xbf55beu, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d802u, 0); eax = r.eax; edx = r.edx; }   // operator_new
    ebx = eax;
    eax = 0u;
    esp = (u32)(esp + 0x4u);
    { u32 A = e.r32(esi + 0x298u), B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; cf = A < B; (void)R; }
    if ((cf||zf)) goto L_c5d830;
    ecx = ebx;
L_c5d813:;
    { u32 A = ecx, B = (u32)(ecx); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d822;
    edx = e.r32(esi + 0x294u);
    edx = e.r32(edx + eax * 4);
    e.w32(ecx, edx);
L_c5d822:;
    eax = (u32)(eax + 0x1u);
    ecx = (u32)(ecx + 0x4u);
    { u32 A = eax, B = (u32)(e.r32(esi + 0x298u)); u32 R = (u32)(A - B); cf = A < B; (void)R; }
    if (cf) { e.tick(); goto L_c5d813; }
L_c5d830:;
    eax = e.r32(esi + 0x294u);
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d843;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xc5d840u); CallRet r = e.call(0xbf6989u, ecx, A, 1, RET_EAX, edx); e.popchk(0xc5d840u, 0); eax = r.eax; edx = r.edx; }   // _free_00bf6989
    esp = (u32)(esp + 0x4u);
L_c5d843:;
    edx = e.sr32(esp + 0x10u);
    e.w32(esi + 0x294u, ebx);
L_c5d84d:;
    eax = e.r32(esi + 0x298u);
    ecx = e.r32(esi + 0x294u);
    eax = ecx + eax * 4;
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d862;
    e.w32(eax, edx);
L_c5d862:;
    ecx = 0x1u;
    e.w32(esi + 0x298u, (u32)(e.r32(esi + 0x298u) + ecx));
L_c5d86d:;
    eax = e.r32(esi + 0x2a0u);
    edx = e.r32(eax + 0xc4u);
    e.w32(esi + 0x434u, (u32)(e.r32(esi + 0x434u) + ecx));
    e.w32(esi + 0x2a0u, edx);
    ecx = esi + 0x36cu;
    e.w32(eax + 0xc4u, ecx);
    edx = e.r32(esi + 0x42cu);
    e.w32(eax + 0xc0u, edx);
    ecx = e.r32(esi + 0x42cu);
    e.w32(ecx + 0xc4u, eax);
    e.w32(esi + 0x42cu, eax);
    e.w32(edi + 0x4u, eax);
L_c5d8b2:;
    ebx = e.sr32(ebp + 0x8u);
    edx = ebx;
    eax = edi;
    { e.retslot(esp - 4, 0xc5d8beu); CallRet r = e.callx(0xc43ca0u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, esi, edi); e.popchk(0xc5d8beu, 0); eax = r.eax; edx = r.edx; }   // Dyn_Body_InitFromDescriptor
    e.w32(edi, esi);
    esi = e.r32(ebx + 0x78u);
    edx = e.r32(ebx + 0x7cu);
    eax = esi;
    ecx = eax + edx * 4;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_c5d8e9;
L_c5d8d0:;
    ecx = e.r32(esi);
    edx = edi;
    { e.retslot(esp - 4, 0xc5d8d9u); CallRet r = e.call(0xc5c940u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xc5d8d9u, 0); eax = r.eax; edx = r.edx; }   // Dyn_Body_AttachShapeFromDescriptor
    edx = e.r32(ebx + 0x7cu);
    eax = e.r32(ebx + 0x78u);
    esi = (u32)(esi + 0x4u);
    ecx = eax + edx * 4;
    { u32 A = esi, B = (u32)(ecx); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_c5d8d0; }
L_c5d8e9:;
    eax = edi;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    esp = ebp;
    ebp = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

}  // namespace dp
